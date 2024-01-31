#include "rendering/Vulkan/settlement_vk_render_pipeline.h"

void vk_create_render_pipeline(vulkan_renderer& renderer) {
	auto vert_shader_code = load_shader("blech");
	auto frag_shader_code = load_shader("blech");
	
	//glslang::TShader vert = vk_create_shader(settlement::VERTEX, vert_shader_code);
	//glslang::TShader frag = vk_create_shader(settlement::FRAGMENT, frag_shader_code);
	//glslang::TProgram program;
	//createShaderProgram(vert, frag, program);
	
	//VkShaderModule vert_shader_module = createShaderModule(renderer.device, program.);

}