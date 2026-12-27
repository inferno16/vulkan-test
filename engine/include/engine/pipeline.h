#pragma once
#include <engine/types.h>
#include <engine/device.h>

namespace Engine {

struct PipelineConfigInfo {
    VkViewport viewport;
    VkRect2D scissor;
    VkPipelineInputAssemblyStateCreateInfo inputAssemblyInfo;
    VkPipelineRasterizationStateCreateInfo rasterizationInfo;
    VkPipelineMultisampleStateCreateInfo multisampleInfo;
    VkPipelineColorBlendAttachmentState colorBlendAttachment;
    VkPipelineColorBlendStateCreateInfo colorBlendInfo;
    VkPipelineDepthStencilStateCreateInfo depthStencilInfo;
    VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
    VkRenderPass renderPass = VK_NULL_HANDLE;
    uint_32 subpass = 0;
};

class Pipeline {
public:
    Pipeline(Device &device, const PipelineConfigInfo& conf, const str &vertFilename, const str &fragFilename);
    
    Pipeline(const Pipeline&) = delete;
    Pipeline& operator=(const Pipeline&) = delete;

    ~Pipeline();
    
    void bind(VkCommandBuffer commandBuffer);
    static PipelineConfigInfo getDefaultConfigInfo(const uint_16& width, const uint_16& height);

private:
    void createGraphicsPipeline(const PipelineConfigInfo& conf, const str &vertFilename, const str &fragFilename);
    void createShaderModule(const std::vector<byte>& code, VkShaderModule* module);

    str basePath;
    Device& device;
    VkPipeline graphicsPipeline;
    VkShaderModule vertShaderModule;
    VkShaderModule fragShaderModule;
};

}