#include <engine/window.h>
#include <engine/exception.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>
#include <vulkan/vulkan_core.h>

namespace Engine {

Window::Window(const str title, uint_16 width, uint_16 height) {
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO))
        throw Exception(SDL_GetError());

    this->window = SDL_CreateWindow(title.c_str(), width, height, SDL_WINDOW_VULKAN);
    if (!this->window) {
        Exception error(SDL_GetError());
        SDL_QuitSubSystem(SDL_INIT_VIDEO);
        throw error;
    }
}

Window::~Window() {
    SDL_DestroyWindow(this->window);
    SDL_QuitSubSystem(SDL_INIT_VIDEO);
}

void Window::pollEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) this->m_shouldClose = true;
    }
}

bool Window::showErrorMessageBox(const str & title, const str& message)
{    
    return SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, title.c_str(), message.c_str(), this->window);
}

void Window::createWindowSurface(VkInstance instance, VkSurfaceKHR *surface)
{
    if (!SDL_Vulkan_CreateSurface(this->window, instance, nullptr, surface)) {
        throw Exception(str("Failed to create window surface ") + SDL_GetError());
    }
}

VkExtent2D Window::getExtent()
{
    int width = 0, height = 0;
    if (!SDL_GetWindowSizeInPixels(this->window, &width, &height)) {
        throw Exception(SDL_GetError());
    }

    return {
        static_cast<uint_32>(width),
        static_cast<uint_32>(height)
    };
}

}