#include "app.h"
#include <engine/exception.h>

using Engine::Exception;

namespace Game {

App::App()
{
    this->createPipelineLayout();
    this->createPipeline();
    this->createCommandBuffers();
}

App::~App()
{
    vkDestroyPipelineLayout(this->device.device(), this->pipelineLayout, nullptr);
}

void App::run()
{
    while (!this->window.shouldClose())
    {
        this->window.pollEvents();
        this->drawFrame();
    }
    
    if (vkDeviceWaitIdle(this->device.device()) != VK_SUCCESS) {
        throw Exception("Device wait failed");
    }
}

Engine::Window& App::getWindow()
{
    return this->window;
}

void App::createPipeline()
{
    auto conf = Engine::Pipeline::getDefaultConfigInfo(this->swapChain.width(), this->swapChain.height());
    conf.renderPass = this->swapChain.getRenderPass();
    conf.pipelineLayout = this->pipelineLayout;

    this->pipeline = std::make_unique<Engine::Pipeline>(this->device, conf, "simple.vert.spv", "simple.frag.spv");
}

void App::createPipelineLayout()
{
    VkPipelineLayoutCreateInfo layoutInfo {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
        .setLayoutCount = 0,
        .pSetLayouts = nullptr,
        .pushConstantRangeCount = 0,
        .pPushConstantRanges = nullptr,
    };

    auto result = vkCreatePipelineLayout(
        this->device.device(),
        &layoutInfo,
        nullptr,
        &this->pipelineLayout
    );

    if (result != VK_SUCCESS) {
        throw Exception("Failed to create pipeline layout");
    }
}

void App::createCommandBuffers()
{
    this->commandBuffers.resize(this->swapChain.imageCount());
    VkCommandBufferAllocateInfo allocInfo {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool = this->device.getCommandPool(),
        .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = static_cast<uint_32>(this->commandBuffers.size()),
    };

    auto result = vkAllocateCommandBuffers(
        this->device.device(),
        &allocInfo,
        this->commandBuffers.data()
    );

    if (result != VK_SUCCESS) {
        throw Exception("Failed to allocate command buffers");
    }

    for (int i = 0; i < this->commandBuffers.size(); i++)
    {
        VkCommandBufferBeginInfo beginInfo {
            .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        };

        if (vkBeginCommandBuffer(this->commandBuffers[i], &beginInfo) != VK_SUCCESS) {
            throw Exception("Failed to start command buffer");
        }

        VkClearValue clearValues[2] {
            {
                .color {0.1f, 0.1f, 0.1f, 1.0f},
            }, 
            {
                .depthStencil {1.0f, 0},
            }
        };

        VkRenderPassBeginInfo renderPassBeginInfo {
            .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
            .renderPass = this->swapChain.getRenderPass(),
            .framebuffer = this->swapChain.getFrameBuffer(i),
            .renderArea {
                .offset {0, 0},
                .extent = this->swapChain.getSwapChainExtent(),
            },
            .clearValueCount = 2,
            .pClearValues = clearValues
        };

        vkCmdBeginRenderPass(this->commandBuffers[i], &renderPassBeginInfo, VK_SUBPASS_CONTENTS_INLINE);
        this->pipeline->bind(this->commandBuffers[i]);
        vkCmdDraw(this->commandBuffers[i], 3, 1, 0, 0);
        vkCmdEndRenderPass(this->commandBuffers[i]);

        if (vkEndCommandBuffer(this->commandBuffers[i]) != VK_SUCCESS) {
            throw Exception ("Failed to record command buffer");
        }
    }
    
}

void App::drawFrame()
{
    uint_32 imageIndex;

    auto result = this->swapChain.acquireNextImage(&imageIndex);
    if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR) {
        throw Exception ("Could not acquire swap chain image");
    }

    if (this->swapChain.submitCommandBuffers(&this->commandBuffers[imageIndex], &imageIndex) != VK_SUCCESS) {
        throw Exception("Failed to submit command buffers");
    }
}


}