//
// Created by Neilf on 6/29/2026.
//

#ifndef QUAKE_VULKANUTILS_H
#define QUAKE_VULKANUTILS_H
#include <vulkan/vulkan.hpp>
#include "ApplicationConstants.hpp"

namespace VulkanUtils {
    inline auto createRequiredFeatureChain() {
        vk::StructureChain<
            vk::PhysicalDeviceFeatures2,
            vk::PhysicalDeviceVulkan11Features,
            vk::PhysicalDeviceVulkan13Features,
            vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT
        > chain;

        chain.get<vk::PhysicalDeviceFeatures2>().features = AppConstants::VulkanFeatures::features.core;
        chain.get<vk::PhysicalDeviceVulkan11Features>()    = AppConstants::VulkanFeatures::features.v11;
        chain.get<vk::PhysicalDeviceVulkan13Features>()    =  AppConstants::VulkanFeatures::features.v13;
        chain.get<vk::PhysicalDeviceExtendedDynamicStateFeaturesEXT>() =  AppConstants::VulkanFeatures::features.extDynamic;

        return chain;
    }

    inline vk::raii::ImageView createImageView(vk::Image const & image, vk::Format format, vk::ImageAspectFlags aspectsFlags, const VulkanContext & context) {
        vk::ImageViewCreateInfo viewInfo{
            .image = image,
            .viewType = vk::ImageViewType::e2D,
            .format = format,
            .subresourceRange = {
                .aspectMask = aspectsFlags,
                .baseMipLevel = 0,
                .levelCount = 1,
                .baseArrayLayer = 0,
                .layerCount = 1,
            }
        };

        return vk::raii::ImageView(context.GetDevice(), viewInfo);
    }
}

#endif //QUAKE_VULKANUTILS_H
