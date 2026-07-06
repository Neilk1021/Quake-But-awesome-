//
// Created by Neilf on 6/24/2026.
//

#ifndef QUAKE_GLFWAPP_H
#define QUAKE_GLFWAPP_H
#include "../Vulkan/Window/Window.hpp"
#include "../Vulkan/DeviceConext/VulkanContext.hpp"

class GlfwApp {
private:
    Window * window = nullptr;
    VulkanContext * context = nullptr;

    void initialize();
    void mainLoop();
    void cleanup();
public:
    void run();
};


#endif //QUAKE_GLFWAPP_H
