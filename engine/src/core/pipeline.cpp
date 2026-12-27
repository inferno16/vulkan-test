#include <engine/pipeline.h>

#include <engine/file.h>
#include <engine/exception.h>
#include <SDL3/SDL_filesystem.h>
#include <iostream>
#include <assert.h>

namespace Engine {

Pipeline::Pipeline(Device &device, const PipelineConfigInfo& conf, const str &vertFilename, const str &fragFilename)
    : device(device)
{
    this->basePath = SDL_GetBasePath() + str("shaders/");

    this->createGraphicsPipeline(conf, vertFilename, fragFilename);
}

Pipeline::~Pipeline()
{
    vkDestroyShaderModule(this->device.device(), this->vertShaderModule, nullptr);
    vkDestroyShaderModule(this->device.device(), this->fragShaderModule, nullptr);
    vkDestroyPipeline(this->device.device(), this->graphicsPipeline, nullptr);
}

void Pipeline::createGraphicsPipeline(const PipelineConfigInfo& conf, const str &vertFilename, const str &fragFilename)
{
    assert(conf.pipelineLayout != VK_NULL_HANDLE && conf.renderPass != VK_NULL_HANDLE);

    this->createShaderModule(
        Engine::File::read(this->basePath + fragFilename, true),
        &this->fragShaderModule
    );

    this->createShaderModule(
        Engine::File::read(this->basePath + vertFilename, true),
        &this->vertShaderModule
    );

    VkPipelineShaderStageCreateInfo shaderInfo[2] {
        {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .stage = VK_SHADER_STAGE_VERTEX_BIT,
            .module = this->vertShaderModule,
            .pName = "main",
            .pSpecializationInfo = nullptr,
        },
        {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .stage = VK_SHADER_STAGE_FRAGMENT_BIT,
            .module = this->fragShaderModule,
            .pName = "main",
            .pSpecializationInfo = nullptr,
        },
    };

    VkPipelineViewportStateCreateInfo viewportInfo {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
        .viewportCount = 1,
        .pViewports = &conf.viewport,
        .scissorCount = 1,
        .pScissors = &conf.scissor,
    };

    VkPipelineVertexInputStateCreateInfo vertexInfo {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
        .vertexBindingDescriptionCount = 0,
        .pVertexBindingDescriptions = nullptr,
        .vertexAttributeDescriptionCount = 0,
        .pVertexAttributeDescriptions = nullptr,
    };

    VkGraphicsPipelineCreateInfo pipelineInfo {
        .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
        .stageCount = 2,
        .pStages = shaderInfo,
        .pVertexInputState = &vertexInfo,
        .pInputAssemblyState = &conf.inputAssemblyInfo,
        .pViewportState = &viewportInfo,
        .pRasterizationState = &conf.rasterizationInfo,
        .pMultisampleState = &conf.multisampleInfo,
        .pDepthStencilState = &conf.depthStencilInfo,
        .pColorBlendState = &conf.colorBlendInfo,
        .pDynamicState = nullptr,
        .layout = conf.pipelineLayout,
        .renderPass = conf.renderPass,
        .subpass = conf.subpass,
        .basePipelineHandle = VK_NULL_HANDLE,
        .basePipelineIndex = -1,
    };

    auto result = vkCreateGraphicsPipelines(
        this->device.device(),
        VK_NULL_HANDLE,
        1,
        &pipelineInfo,
        nullptr,
        &graphicsPipeline
    );
    if (result != VK_SUCCESS) {
        throw Exception("Graphic pipeline initialization failed");
    }
}

void Pipeline::createShaderModule(const std::vector<byte>& code, VkShaderModule* module)
{
    VkShaderModuleCreateInfo createInfo{
        .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        .codeSize = code.size(),
        .pCode = reinterpret_cast<const uint_32*>(code.data())
    };

    if (vkCreateShaderModule(device.device(), &createInfo, nullptr, module) != VK_SUCCESS) {
        throw Exception("Failed to create shader module");
    }
}

PipelineConfigInfo Pipeline::getDefaultConfigInfo(const uint_16& width, const uint_16& height)
{
    PipelineConfigInfo info {
        .viewport {
            .x = 0.0f, .y = 0.0f,
            .width = static_cast<float>(width),
            .height = static_cast<float>(height),
            .minDepth = 0.0f,
            .maxDepth = 1.0f,
        },
        .scissor {
            .offset {0, 0},
            .extent {width, height},
        },
        .inputAssemblyInfo {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
            .topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
            .primitiveRestartEnable = VK_FALSE,
        },
        .rasterizationInfo {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
            .depthClampEnable = VK_FALSE,
            .rasterizerDiscardEnable = VK_FALSE,
            .polygonMode = VK_POLYGON_MODE_FILL,
            .cullMode = VK_CULL_MODE_NONE,
            .frontFace = VK_FRONT_FACE_CLOCKWISE,
            .depthBiasEnable = VK_FALSE,
            .depthBiasConstantFactor = 0.0f,
            .depthBiasClamp = 0.0f,
            .depthBiasSlopeFactor = 0.0f,
            .lineWidth = 1.0f,
        },
        .multisampleInfo {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
            .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT,
            .sampleShadingEnable = VK_FALSE,
            .minSampleShading = 1.0f,
            .pSampleMask = nullptr,
            .alphaToCoverageEnable = VK_FALSE,
            .alphaToOneEnable = VK_FALSE,
        },
        .colorBlendAttachment {
            .blendEnable = VK_FALSE,
            .srcColorBlendFactor = VK_BLEND_FACTOR_ONE,
            .dstColorBlendFactor = VK_BLEND_FACTOR_ZERO,
            .colorBlendOp = VK_BLEND_OP_ADD,
            .srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE,
            .dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO,
            .alphaBlendOp = VK_BLEND_OP_ADD,
            .colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT,
        },
        .colorBlendInfo {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
            .logicOpEnable = VK_FALSE,
            .logicOp = VK_LOGIC_OP_COPY,
            .attachmentCount = 1,
            .pAttachments = &info.colorBlendAttachment,
            .blendConstants{0.0f, 0.0f, 0.0f, 0.0f},
        },
        .depthStencilInfo {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
            .depthTestEnable = VK_TRUE,
            .depthWriteEnable = VK_TRUE,
            .depthCompareOp = VK_COMPARE_OP_LESS,
            .depthBoundsTestEnable = VK_FALSE,
            .stencilTestEnable = VK_FALSE,
            .front = {},
            .back = {},
            .minDepthBounds = 0.0f,
            .maxDepthBounds = 1.0f,
        },
    };

    return info;
}

void Pipeline::bind(VkCommandBuffer commandBuffer)
{
    vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, this->graphicsPipeline);
}

}