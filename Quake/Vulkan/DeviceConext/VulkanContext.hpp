//
// Created by Neilf on 6/24/2026.
//

#ifndef QUAKE2_VULKANCONTEXT_H
#define QUAKE2_VULKANCONTEXT_H

#if defined(__INTELLISENSE__) || !defined(USE_CPP20_MODULES)
#	include <vulkan/vulkan_raii.hpp>
#else
import vulkan_hpp;
#endif

#define GLFW_INCLUDE_VULKAN        // REQUIRED only for GLFW CreateWindowSurface.
#include <GLFW/glfw3.h>
#include "../Window/Window.hpp"

class VulkanContext {
private:
    vk::raii::Context context;
    vk::raii::Instance instance = nullptr;
    vk::raii::SurfaceKHR surface = nullptr;
	vk::raii::DebugUtilsMessengerEXT _debugMessenger = nullptr;

    vk::raii::PhysicalDevice         physicalDevice = nullptr;
    vk::raii::Device                 device         = nullptr;

    vk::raii::Queue                  queue          = nullptr;

    bool framebufferResized = false;
	uint32_t graphicsQueueFamilyIndex = ~0;

    static std::vector<const char *> getRequiredInstanceExtensions();
    void VerifyExtensionsSupported(std::vector<const char *>) const;
    void CreateInstance();
    void VerifyLayersPropertiesSupported(std::vector<char const *> requiredLayers) const;
    void setUpDebugMessenger();
    void createSurface(const Window & window);

    void pickPhysicalDevice();
    void createLogicalDevice();

    bool isDeviceSuitable(const vk::raii::PhysicalDevice & device) const;

public:
    VulkanContext(const Window & window);

    [[nodiscard]] const vk::raii::Instance& GetInstance() const { return instance; }
    vk::raii::Instance& GetInstance() { return instance; }

    [[nodiscard]] const vk::raii::SurfaceKHR& GetSurface() const {return surface;}
    vk::raii::SurfaceKHR& GetSurface() {return surface;}

    [[nodiscard]] const vk::raii::Device& GetDevice() const {return device;}
    vk::raii::Device & GetDevice() {return device;}

    [[nodiscard]] const vk::raii::PhysicalDevice& GetPhysicalDevice() const {return physicalDevice;}
    vk::raii::PhysicalDevice & GetPhysicalDevice() {return physicalDevice;}
};


#endif //QUAKE2_VULKANCONTEXT_H
