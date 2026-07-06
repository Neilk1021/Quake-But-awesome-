//
// Created by Neilf on 6/24/2026.
//
#ifndef APP_CONSTANTS
#define APP_CONSTANTS

#include <vulkan/vulkan.hpp>
namespace AppConstants {
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 600;
    constexpr vk::ApplicationInfo appInfo{
        .pApplicationName = "Quake (Real)",
        .applicationVersion = VK_MAKE_VERSION(1,0,0),
        .pEngineName = "No Engine",
        .engineVersion = VK_MAKE_VERSION(1,0,0),
        .apiVersion = vk::ApiVersion14
    };



    #ifdef NDEBUG
    inline constexpr bool enableValidationLayers = false;
    #else
    inline constexpr bool enableValidationLayers = true;
    #endif

    namespace VulkanFeatures {
        constexpr std::array<char const *, 1> validationLayers = {
            "VK_LAYER_KHRONOS_validation"
        };

        constexpr std::array<const char *, 1> requiredDeviceExtensions = {
            vk::KHRSwapchainExtensionName
        };

        inline bool checkDeviceFeatureSupport(vk::PhysicalDevice physicalDevice) {
            auto features = physicalDevice.getFeatures2<
                vk::PhysicalDeviceFeatures2,
                vk::PhysicalDeviceVulkan11Features,
                vk::PhysicalDeviceVulkan13Features,
                vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT
            >();

            return features.get<vk::PhysicalDeviceFeatures2>().features.samplerAnisotropy &&
                   features.get<vk::PhysicalDeviceVulkan11Features>().shaderDrawParameters &&
                   features.get<vk::PhysicalDeviceVulkan13Features>().dynamicRendering &&
                   features.get<vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>().extendedDynamicState;
        }

        struct RequiredFeatures {
            vk::PhysicalDeviceFeatures               core;
            vk::PhysicalDeviceVulkan11Features       v11;
            vk::PhysicalDeviceVulkan13Features       v13;
            vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT extDynamic;
        };


        inline constexpr RequiredFeatures features = {
            .core       = { .samplerAnisotropy = VK_TRUE },
            .v11        = { .shaderDrawParameters = VK_TRUE },
            .v13        = { .dynamicRendering = VK_TRUE },
            .extDynamic = { .extendedDynamicState = VK_TRUE }
        };
    }

}

#endif
