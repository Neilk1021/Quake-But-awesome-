//
// Created by Neilf on 6/24/2026.
//

#include "VulkanContext.hpp"

#include <iostream>

#include "../../ApplicationConstants.hpp"
#include "../../VulkanUtils.hpp"

void VulkanContext::VerifyLayersPropertiesSupported(std::vector<char const *> requiredLayers) const {
    auto layerProperties    = context.enumerateInstanceLayerProperties();
    auto unsupportedLayerIt =
            std::ranges::find_if(requiredLayers,
                                 [&layerProperties](auto const &requiredLayer) {
                                     return std::ranges::none_of(layerProperties,
                                                                 [requiredLayer](auto const &layerProperty) {
                                                                     return strcmp(layerProperty.layerName,
                                                                                requiredLayer) == 0;
                                                                 }
                                     );
                                 }
            );

    if (unsupportedLayerIt != requiredLayers.end()){
        throw std::runtime_error("Required layer not supported: " + std::string(*unsupportedLayerIt));
    }
}
std::vector<const char *> VulkanContext::getRequiredInstanceExtensions(){
    uint32_t glfwExtensionCount = 0;
    auto     glfwExtensions     = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

    std::vector extensions(glfwExtensions, glfwExtensions + glfwExtensionCount);
    if (AppConstants::enableValidationLayers)
    {
        extensions.push_back(vk::EXTDebugUtilsExtensionName);
    }

    return extensions;
}
void VulkanContext::VerifyExtensionsSupported(std::vector<const char *> requiredExtensions) const {
    // Check if the required extensions are supported by the Vulkan implementation.
    auto extensionProperties = context.enumerateInstanceExtensionProperties();
    auto unsupportedPropertyIt =
            std::ranges::find_if(requiredExtensions,
                                 [&extensionProperties](auto const &requiredExtension) {
                                     return std::ranges::none_of(extensionProperties,
                                                                 [requiredExtension](auto const &extensionProperty) { return strcmp(extensionProperty.extensionName, requiredExtension) == 0; });
                                 });
    if (unsupportedPropertyIt != requiredExtensions.end())
    {
        throw std::runtime_error("Required extension not supported: " + std::string(*unsupportedPropertyIt));
    }
}

void VulkanContext::CreateInstance() {
    std::vector<char const *> requiredLayers;

    if (AppConstants::enableValidationLayers){
        requiredLayers.assign(AppConstants::VulkanFeatures::validationLayers.begin(), AppConstants::VulkanFeatures::validationLayers.end());
    }

    VerifyLayersPropertiesSupported(requiredLayers);

    auto requiredExtensions = getRequiredInstanceExtensions();
    VerifyExtensionsSupported(requiredExtensions);

    vk::InstanceCreateInfo createInfo{.pApplicationInfo        = &AppConstants::appInfo,
        .enabledLayerCount       = static_cast<uint32_t>(requiredLayers.size()),
        .ppEnabledLayerNames     = requiredLayers.data(),
        .enabledExtensionCount   = static_cast<uint32_t>(requiredExtensions.size()),
        .ppEnabledExtensionNames = requiredExtensions.data()
    };

    instance = vk::raii::Instance(context, createInfo);
}

static VKAPI_ATTR vk::Bool32 VKAPI_CALL debugCallback(vk::DebugUtilsMessageSeverityFlagBitsEXT severity, vk::DebugUtilsMessageTypeFlagsEXT type, const vk::DebugUtilsMessengerCallbackDataEXT *pCallbackData, void *)
{
    if (severity == vk::DebugUtilsMessageSeverityFlagBitsEXT::eError || severity == vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning)
    {
        std::cerr << "validation layer: type " << to_string(type) << " msg: " << pCallbackData->pMessage << std::endl;
    }

    return vk::False;
}

void VulkanContext::setUpDebugMessenger()
{
    if constexpr (!AppConstants::enableValidationLayers)
        return;

    vk::DebugUtilsMessageSeverityFlagsEXT severityFlags(vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning |
                                                        vk::DebugUtilsMessageSeverityFlagBitsEXT::eError);
    vk::DebugUtilsMessageTypeFlagsEXT     messageTypeFlags(
        vk::DebugUtilsMessageTypeFlagBitsEXT::eGeneral | vk::DebugUtilsMessageTypeFlagBitsEXT::ePerformance | vk::DebugUtilsMessageTypeFlagBitsEXT::eValidation);
    vk::DebugUtilsMessengerCreateInfoEXT debugUtilsMessengerCreateInfoEXT{.messageSeverity = severityFlags,
                                                                          .messageType     = messageTypeFlags,
                                                                          .pfnUserCallback = &debugCallback};
    _debugMessenger = vk::raii::DebugUtilsMessengerEXT(instance, debugUtilsMessengerCreateInfoEXT);
}

void VulkanContext::createSurface(const Window & window)
{
    VkSurfaceKHR _surface;
    if (glfwCreateWindowSurface(*instance, window.GetGLFWWindow(), nullptr, &_surface) != 0)
    {
        throw std::runtime_error("failed to create window surface!");
    }
    surface = vk::raii::SurfaceKHR(instance, _surface);
}

void VulkanContext::pickPhysicalDevice() {
    std::vector<vk::raii::PhysicalDevice> physicalDevices = instance.enumeratePhysicalDevices();

    auto const devIter = std::ranges::find_if(physicalDevices.begin(), physicalDevices.end(), [&](auto const & dev) {
        return isDeviceSuitable(dev);
    });

    if (devIter == physicalDevices.end()) {
        std::cout << "Can't find a valid physical device!";
    }

    physicalDevice = *devIter;
}

void VulkanContext::createLogicalDevice() {
    std::vector<vk::QueueFamilyProperties> queueFamilyProperties = physicalDevice.getQueueFamilyProperties();

    // get the first index into queueFamilyProperties which supports both graphics and present
    graphicsQueueFamilyIndex = ~0;
    for (uint32_t qfpIndex = 0; qfpIndex < queueFamilyProperties.size(); qfpIndex++)
    {
        if ((queueFamilyProperties[qfpIndex].queueFlags & vk::QueueFlagBits::eGraphics) &&
            physicalDevice.getSurfaceSupportKHR(qfpIndex, *surface))
        {
            // found a queue family that supports both graphics and present
            graphicsQueueFamilyIndex = qfpIndex;
            break;
        }
    }
    if (graphicsQueueFamilyIndex == ~0)
    {
        throw std::runtime_error("Could not find a queue for graphics and present -> terminating");
    }

    auto featureChain = VulkanUtils::createRequiredFeatureChain();

    float                     queuePriority = 0.5f;
    vk::DeviceQueueCreateInfo deviceQueueCreateInfo{.queueFamilyIndex = graphicsQueueFamilyIndex, .queueCount = 1, .pQueuePriorities = &queuePriority};
    vk::DeviceCreateInfo      deviceCreateInfo{.pNext                   = &featureChain.get<vk::PhysicalDeviceFeatures2>(),
                                               .queueCreateInfoCount    = 1,
                                               .pQueueCreateInfos       = &deviceQueueCreateInfo,
                                               .enabledExtensionCount   = static_cast<uint32_t>(AppConstants::VulkanFeatures::requiredDeviceExtensions.size()),
                                               .ppEnabledExtensionNames = AppConstants::VulkanFeatures::requiredDeviceExtensions.data()};

    device = vk::raii::Device(physicalDevice, deviceCreateInfo);
    queue  = vk::raii::Queue(device, graphicsQueueFamilyIndex, 0);

}

bool VulkanContext::isDeviceSuitable(const vk::raii::PhysicalDevice &device) const {
    const bool supports_vulkan1_3 = physicalDevice.getProperties().apiVersion > VK_API_VERSION_1_3;

    auto queueFamilies = device.getQueueFamilyProperties();
    bool supportsGraphics = std::ranges::any_of(queueFamilies.begin(), queueFamilies.end(),
        [](auto const & qfp) {return !!(qfp.queueFlags & vk::QueueFlagBits::eGraphics);});

    auto availableDeviceExtensions = physicalDevice.enumerateDeviceExtensionProperties();

    const auto & requiredExtensions = AppConstants::VulkanFeatures::requiredDeviceExtensions;
    const bool supportsAllRequiredExtensions = std::ranges::none_of(requiredExtensions.begin(), requiredExtensions.end(),
        [&availableDeviceExtensions](auto const & feature) {
           return std::ranges::none_of(availableDeviceExtensions, [&feature](auto const & extension) {
               return std::strcmp(extension.extensionName, feature) == 0;
           });
        });

    const bool supportsAllRequiredFeatures = AppConstants::VulkanFeatures::checkDeviceFeatureSupport(physicalDevice);
    return supports_vulkan1_3 && supportsGraphics && supportsAllRequiredExtensions && supportsAllRequiredFeatures;
}


VulkanContext::VulkanContext(const Window & window) {
    CreateInstance();
    setUpDebugMessenger();
    createSurface(window);
    
}
