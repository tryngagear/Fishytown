#include "rendering/Vulkan/settlement_vk_render_pipeline.h"
/*
VkShaderModule vk_create_shader_module(VkDevice device, const std::vector<u32>& data)//u32* shaderLiteral, u32 shaderSize)
{
	VkShaderModuleCreateInfo createInfo{};
	createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
	createInfo.codeSize = data.size() * sizeof(u32);
	createInfo.pCode = reinterpret_cast<const u32*>(data.data());

	VkShaderModule shaderModule;
	VkResult result = vkCreateShaderModule(device, &createInfo, nullptr, &shaderModule);
	if (result != VK_SUCCESS) {
		core::LogError("ERROR: Failed to create shader module! %d", result);
	}
	return shaderModule;
}
*/