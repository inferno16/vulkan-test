#pragma once

#include <engine/types.h>

namespace Engine {

class Window {
public:
    Window(const str title, uint_16 width, uint_16 height);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    void pollEvents();
    bool shouldClose() const { return this->m_shouldClose; }
    SDL_Window* handle() const { return this->window; }
    bool showErrorMessageBox(const str &title, const str &description);
    void createWindowSurface(VkInstance instance, VkSurfaceKHR *surface);
    VkExtent2D getExtent();
private:
    SDL_Window* window = nullptr;
    bool m_shouldClose = false;
};

}