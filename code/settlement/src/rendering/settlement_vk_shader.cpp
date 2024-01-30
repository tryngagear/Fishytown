#include "rendering/Vulkan/settlement_vk_shader_compiler.h"

#define ENABLE_OPT 0// 1: enable optimization, 0: disable optimization
#include<glslang/SPIRV/GlslangToSpv.h>

void initGlslang()
{
}

glslang::TShader create_shader(settlement::ShaderType st, const char* shaderCode)
{
	const char* glslang::GetEsslVersionString();
	const char* glslang::GetGlslVersionString();
	if(!glslang::InitializeProcess())
	{
		throw std::runtime_error("failed to initialize glslang!");
	}
	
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
	glslang::TShader shader(shaderType);
	shader.setStrings(&shaderCode, 1);
	shader.setEnvInput(glslang::EShSourceGlsl, shaderType, glslang::EShClientVulkan, 100);
	shader.setEnvClient(glslang::EShClientVulkan, glslang::EShTargetVulkan_1_0);
	shader.setEnvTarget(glslang::EShTargetSpv, glslang::EShTargetSpv_1_0);
	shader.setStringsWithLengths(shader_source, &shderLen, 0);
	
	EShMessages messages = (EShMessages)(EShMsgSpvRules | EShMsgVulkanRules);

	bool shaderParsed = shader.parse(&DefaultTBuiltInResource, 100, false, EShMsgDefault);

	glslang::TProgram program;
	program.addShader(&shader);
	std::vector<u32> spirv;
	glslang::GlslangToSpv(*program.getIntermediate(shaderType), spirv);
}

void createShaderProgram(glslang::TShader& vertexShader, glslang::TShader& fragmentShader , glslang::TProgram& program)
{
	//glslang::TProgram program;
	program.addShader(&vertexShader);
	program.addShader(&fragmentShader);
	
	bool programLinked = program.link(EShMsgDefault);
	if(!programLinked)
	{
		throw std::runtime_error("failed to link shader program!");
	}
}

VkShaderModule createShaderModule(VkDevice device,cstring shaderCode) {
	VkShaderModuleCreateInfo createInfo{};
	createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
	createInfo.codeSize = strlen(shaderCode);
	createInfo.pCode = reinterpret_cast<const u32*>(shaderCode);

	VkShaderModule shaderModule;
	if (vkCreateShaderModule(device, &createInfo, nullptr, &shaderModule) != VK_SUCCESS) {
		return NULL;
	}
	return shaderModule;
}
