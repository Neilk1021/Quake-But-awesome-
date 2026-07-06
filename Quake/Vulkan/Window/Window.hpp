//
// Created by Neilf on 6/24/2026.
//

#ifndef QUAKE_WINDOW_H
#define QUAKE_WINDOW_H
#include <GLFW/glfw3.h>


class Window {
private:
    GLFWwindow * window;
    bool frameBufferResized = false;
    static void frameBufferResizeCallback(GLFWwindow * window, int width, int height);
public:
    GLFWwindow * GetGLFWWindow() const {return window;}
    Window();
};


#endif //QUAKE_WINDOW_H
