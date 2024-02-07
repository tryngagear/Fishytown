#include "rendering/Vulkan/settlement_vk_shader_compiler.h"

#include<glslang/Include/intermediate.h>

#define ENABLE_OPT 0// 1: enable optimization, 0: disable optimization
#include<glslang/SPIRV/GlslangToSpv.h>

void initGlslang()
{
}

bool vk_create_shader(glslang::TShader& shader ,settlement::ShaderType st, const char* shaderCode, std::vector<u32>& spirv)
{
	//const char* glslang::GetEsslVersionString();
	//const char* glslang::GetGlslVersionString();
	
	auto spvVersion = glslang::EShTargetSpv_1_3;
	EShLanguage shaderType;
	switch(st)
	{
		case settlement::ShaderType::VERTEX:
		{
			shaderType = EShLanguage::EShLangVertex;
			break;
		}
		case settlement::ShaderType::FRAGMENT:
		{
			shaderType = EShLanguage::EShLangFragment;
			break;
		}
		case settlement::ShaderType::COMPUTE:
		{
			shaderType = EShLanguage::EShLangCompute;
			break;
		}
	}
	
	s32 shderLen = strlen(shaderCode);
	const char *const *shader_source = &shaderCode;

	//glslang::TShader shader(shaderType);
//	shader.setEnvInput(glslang::EShSourceGlsl, shaderType, glslang::EShClientVulkan, 100);
	shader.setEnvClient(glslang::EShClient::EShClientVulkan, glslang::EShTargetVulkan_1_2);
	shader.setEnvTarget(glslang::EShTargetSpv, glslang::EShTargetSpv_1_2);
	shader.setStringsWithLengths(shader_source, &shderLen, 1);

	shader.setSourceEntryPoint("main");
	shader.setEntryPoint("main");

	shader.getIntermediate()->setSource(glslang::EShSourceGlsl);
	
	EShMessages messages = (EShMessages)(EShMsgSpvRules | EShMsgVulkanRules);

	bool shaderParsed = shader.parse(&DEFAULT_BUILT_IN_RESOURCE_NO_LIMIT, 
		450,
		ENoProfile,
		false, 
		false,
		EShMsgDefault);

	glslang::TProgram program;

	program.addShader(&shader);
	auto programLinked = program.link(messages);
	if (!programLinked) {
		core::LogError("Failed to link shader program! Error Message: %s \n %s", shader.getInfoLog(), shader.getInfoDebugLog());
		return false;
	}

	//glslang::SpvOptions spvOptions;
	//spvOptions.generateDebugInfo = false;
	//spvOptions.stripDebugInfo = true;
	//spvOptions.disableOptimizer = false;
	//auto p = &program;
	glslang::GlslangToSpv(*program.getIntermediate(shaderType), spirv);
	
	return true;
}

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

std::vector<u32> createShaderProgram(settlement::ShaderType st, const char* shaderCode)
{
	EShLanguage shaderType = (st == settlement::ShaderType::VERTEX) ? EShLanguage::EShLangVertex : EShLanguage::EShLangFragment;
	glslang::TShader shader(shaderType);
	std::vector<u32> spirv;
	if (!vk_create_shader(shader, st, shaderCode, spirv)) {
		core::LogWarn("WARNING: failed to create shader");
		return std::vector<u32>();
	}
	return spirv;
}