#include "ecs/g/settlement_ogl.h"

static bool oglInitialized(u32 width, u32 height, SDL_Window* window)
{
	core::WindowHandle handle = core::window_gethandle(window);
    if (!handle) {
        core::LogError("Failed to get window handle");
        return false;
    }
    auto context = SDL_GL_CreateContext(window);
    SDL_GL_MakeCurrent(window, context);
    if (!context) {
        printf("Failed to create OpenGL context: %s\n", SDL_GetError());
    }
    glViewport(0, 0, width, height);

	glewExperimental = GL_TRUE;
	GLenum glewError = glewInit();

	glEnable(GL_CULL_FACE);
	glFrontFace(GL_CW);
	glCullFace(GL_BACK);

	if (glewError != GLEW_OK)
	{
		printf("Error initializing GLEW! %s\n", glewGetErrorString(glewError));
	}

	if (SDL_GL_SetSwapInterval(1) < 0)
	{
		auto error = SDL_GetError();
		//TODO: Log error
		//return false;
	}
	glMatrixMode(GL_PROJECTION); //TODO: Render Config
	glLoadIdentity();
	if (glGetError() != GL_NO_ERROR)
	{
		//TODO: Log error
		//return false;
	}
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	if (glGetError() != GL_NO_ERROR)
	{
		//TODO:: Log error
		//return false;
	}

	//Initialize clear color
	glClearColor(0.f, 0.f, 0.f, 1.f);
	if (glGetError() != GL_NO_ERROR)
	{
		//TODO: Log error
		//return false;
	}
}

void oglMaterialInit(settlement::components::Material& m)
{
    glGenTextures(1, &m.textureData.textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    if (m.textureData.textureData) {
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, m.textureData.width, m.textureData.height, 0, GL_RGB, GL_UNSIGNED_BYTE, m.textureData.textureData);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
    else
    {
		printf("FAILED TO LOAD IMAGE");
	}
	free_image(m.textureData.textureData);
	glUseProgram(m.shaderProgram);
	glUniform1i(glGetUniformLocation(m.shaderProgram, "texture1"), 0);
	glUniform3f(glGetUniformLocation(m.shaderProgram, "uColor"), 1.0, 0.0, 1.0);
}



void oglMeshInit(settlement::components::Mesh& m)
{
	glGenVertexArrays(1, &m.vao);
	glGenBuffers(1, &m.vbo);
	glGenBuffers(1, &m.ebo);

	glBindVertexArray(m.vao);

	glBindBuffer(GL_ARRAY_BUFFER, m.vbo);
	glBufferData(GL_ARRAY_BUFFER, m.vertices.size() * sizeof(settlement::components::Vertex), &m.vertices[0], GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.ebo);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, m.indices.size() * sizeof(u32), &m.indices[0], GL_STATIC_DRAW);

	// vertex positions
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(settlement::components::Vertex), (void*)0);

	// vertex normals
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(settlement::components::Vertex), (void*)offsetof(settlement::components::Vertex, normal));

	// vertex texture coords
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(settlement::components::Vertex), (void*)offsetof(settlement::components::Vertex, texCoords));

	glBindVertexArray(0);
}


void ogl_draw_mesh(flecs::entity e)
{
	auto mesh = e.get<settlement::components::Mesh>();
	auto shader = e.target<settlement::components::MaterialRef>().get<settlement::components::Material>()->shaderProgram;
	auto t = e.target<settlement::components::MaterialRef>().get<settlement::components::Material>()->textureData;
	
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, t.textureID);

	glUseProgram(shader);

	mat4 ModelMat = GLM_MAT4_IDENTITY_INIT;
	vec3 boot = { 0.0f, 0.0f, 0.0f };
	mat4 ProjMat;
	mat4 ViewMat;
	mat4 mvp;

	//glm_rotate_x(ModelMat, 0, ModelMat);
	//glm_rotate_y(ModelMat, 0, ModelMat);
	//glm_rotate_z(ModelMat, 0, ModelMat);
	//glm_translate(ModelMat, vec3{ 0, 0, 0 });
	glm_perspective(settlement::math::toRadians(45.0f), 800.0f / 600.0f, -1.0f, 20.0f, ProjMat);
	
	glUniformMatrix4fv(glGetUniformLocation(shader, "model"), 1, GL_FALSE, ModelMat[0]);
	glUniformMatrix4fv(glGetUniformLocation(shader, "view"), 1, GL_FALSE, ViewMat[0]);
	glUniformMatrix4fv(glGetUniformLocation(shader, "projection"), 1, GL_FALSE, ProjMat[0]);
	
	glBindVertexArray(mesh->vao);
	glDrawElements(GL_TRIANGLES, mesh->indices.size(), GL_UNSIGNED_INT, 0);
	//glDrawArrays(GL_TRIANGLES, 0, 36);
	glBindVertexArray(0);
}