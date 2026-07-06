//
// Created by Neilf on 6/24/2026.
//

#include "GlfwApp.hpp"

#include <stdexcept>

void GlfwApp::initialize() {
    if (window) {
        throw std::runtime_error("tried to run application already running");
    }

    window = new Window();
    context = new VulkanContext(*window);
}

void GlfwApp::mainLoop() {
    while (!glfwWindowShouldClose(window->GetGLFWWindow()))
    {
        glfwPollEvents();
        //drawFrame();
    }

    context->GetDevice().waitIdle();
}

void GlfwApp::cleanup() {
    glfwDestroyWindow(window->GetGLFWWindow());
    glfwTerminate();
}

void GlfwApp::run() {
    initialize();
    mainLoop();
    cleanup();
}
