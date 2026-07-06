//
// Created by Neilf on 6/30/2026.
//

#ifndef QUAKE_SWAPCHAIN_H
#define QUAKE_SWAPCHAIN_H
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_raii.hpp>
#include "../../DeviceConext/VulkanContext.hpp"

class SwapChain {
private:
    vk::raii::SwapchainKHR           swapChain      = nullptr;
    std::vector<vk::Image>           swapChainImages;
    vk::SurfaceFormatKHR             swapChainSurfaceFormat;
    vk::Extent2D                     swapChainExtent;
    std::vector<vk::raii::ImageView> swapChainImageViews;

    const VulkanContext * context;
    const Window * window;

    vk::Extent2D chooseSwapExtent(vk::SurfaceCapabilitiesKHR const &capabilities) const;
    static uint32_t chooseSwapMinImageCount(const vk::SurfaceCapabilitiesKHR & surface_capabilities);
    static vk::SurfaceFormatKHR & chooseSwapSurfaceFormat(std::vector<vk::SurfaceFormatKHR> &);
    static vk::PresentModeKHR chooseSwapPresentMode(const std::vector<vk::PresentModeKHR> &);


public:
    void cleanupSwapChain();
    void createSwapChain();
    void createImageViews();

    explicit SwapChain(const VulkanContext * newContext, const Window * newWindow) {
        context = newContext;
        window = newWindow;
        createSwapChain();
    }
};


#endif //QUAKE_SWAPCHAIN_H
