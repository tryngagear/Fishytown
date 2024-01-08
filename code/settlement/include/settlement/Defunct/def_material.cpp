/*#include "components/rendering/material_component.h"
#include "systems/rendering/material_system.h"
#include "modules/material_module.h"
#include <direct.h>*/
using namespace settlement;


void components::RegisterMaterialComponents(flecs::world& world)
{
	world.component<components::Material>();
	world.component<components::MaterialRef>();
	//world.component<components::MaterialInstance>(); TODO: implement
}

void components::CreateMaterial(components::Material& m, components::MaterialData& data) 
{
	m.texture_info.texture = load_image(data.texture_path, &m.texture_info.width, &m.texture_info.height, &m.texture_info.channels);
	u32 vertexShader = components::CreateShader(data.vertex_shader_path, components::VERTEX);
	u32 fragmentShader = components::CreateShader(data.fragment_shader_path, components::FRAGMENT);
	m.shader_handle = systems::LinkShader(vertexShader, fragmentShader);
	glGenTextures(1, &m.texture); //probably deal with this
	glBindTexture(GL_TEXTURE_2D, m.texture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	m.texture_info.texture = load_image(data.texture_path, &m.texture_info.width, &m.texture_info.height, &m.texture_info.channels);
	if (m.texture_info.texture) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, m.texture_info.width, m.texture_info.height, 0, GL_RGB, GL_UNSIGNED_BYTE, m.texture_info.texture);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else
	{
		printf("FAILED TO LOAD IMAGE");
	}
	free_image(m.texture_info.texture);
	glUseProgram(m.shader_handle);
	glUniform1i(glGetUniformLocation(m.shader_handle, "texture1"), 0);
	glUniform3f(glGetUniformLocation(m.shader_handle, "uColor"), 1.0, 0.0, 1.0);

}
components::MaterialInstance components::CreateMaterialInstance(const components::Material* material)
{
	components::MaterialInstance materialInstance;

	return materialInstance;
}

flecs::entity components::CreateMaterialEntity(flecs::world& world, cstring entityName, components::MaterialData& data)
{
	auto material = world.entity(entityName);
	material.add<components::Material>();
	components::Material* materialComponent = material.get_mut<components::Material>();
	CreateMaterial(*materialComponent, data);
	return material;
}



u32 systems::LinkShader(u32 vertexShader, u32 fragmentShader)
{
	u32 shaderProgram = 0;

	shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	glLinkProgram(shaderProgram);
	GLint success;
	GLchar infoLog[1024];
	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
	if (!success)
	{
		glGetProgramInfoLog(shaderProgram, 1024, NULL, infoLog);
	}
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

	return shaderProgram;
}

void systems::MaterialOnAddSystem(flecs::entity e, components::Material& material)
{

}

void systems::RegisterMaterialsSystems(flecs::world& world)
{

}

void systems::RegisterMaterialsEvents(flecs::world& world)
{
	world.observer<components::Material>()
		.event(flecs::OnAdd)
		.each(systems::MaterialOnAddSystem);
}

modules::MaterialModule::MaterialModule(flecs::world& world)
{
	world.module<modules::MaterialModule>();
	// Register 
	components::RegisterMaterialComponents(world);
	systems::RegisterMaterialsSystems(world);
	systems::RegisterMaterialsEvents(world);
}



