//
// Created by Neilf on 6/24/2026.
//

#include "Window.hpp"

#include "../../ApplicationConstants.hpp"

void Window::frameBufferResizeCallback(GLFWwindow* window, int width, int height)
{
    auto app = reinterpret_cast<Window*>(glfwGetWindowUserPointer(window));
    app->frameBufferResized = true;
}


Window::Window() {
    glfwInit();

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    window = glfwCreateWindow(AppConstants::WIDTH, AppConstants::WIDTH, AppConstants::appInfo.pApplicationName, nullptr, nullptr);
    glfwSetWindowUserPointer(window, this);
    glfwSetFramebufferSizeCallback(window, Window::frameBufferResizeCallback);
}
