#pragma once

#include <engine/window.h>
#include <engine/pipeline.h>
#include <engine/swap_chain.h>
#include <memory>
#include <vector>

namespace Game {

class App {
public:
    static constexpr uint_16 WIDTH = 800;
    static constexpr uint_16 HEIGHT = 600;

    App();
    App(const App&) = delete;
    App& operator=(const App&) = delete;

    ~App();

    void createPipeline();
    void createPipelineLayout();
    void createCommandBuffers();
    void drawFrame();

    void run();

    Engine::Window& getWindow();

protected:
    Engine::Window window{"Vulkan Test", WIDTH, HEIGHT};
    Engine::Device device{window};
    Engine::SwapChain swapChain{this->device, this->window.getExtent()};
    std::unique_ptr<Engine::Pipeline> pipeline;
    VkPipelineLayout pipelineLayout;
    std::vector<VkCommandBuffer> commandBuffers;
};

}