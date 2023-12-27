#include "components/rendering/mesh_component.h"
#include "systems/rendering/model_system.h"
#include "modules/model_module.h"

using namespace settlement;

components::Mesh components::CreateCube() {
	Mesh cube;
	for (u32 i = 0; i < 36; i+=8) {
		cube.vertices.push_back({
			{geometry::cube_vertices[i], geometry::cube_vertices[i + 1], geometry::cube_vertices[i + 2]},
			{geometry::cube_vertices[i + 3], geometry::cube_vertices[i + 4], geometry::cube_vertices[i + 5]},
			{geometry::cube_vertices[i + 6], geometry::cube_vertices[i + 7]}
			});
		cube.indices.push_back(i);
	}
	return cube;
}

components::Mesh components::CreateMesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices) {
	return { vertices, indices };
}

void components::RegisterMeshComponents(flecs::world& world) {
	world.component<components::Mesh>();
	world.component<components::StaticMesh>();
}

void components::MeshInit(Mesh& mesh) {
	glGenVertexArrays(1, &mesh.vao);
	glGenBuffers(1, &mesh.vbo);
	glGenBuffers(1, &mesh. ebo);
	
	glBindVertexArray(mesh.vao);
	glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
	glBufferData(GL_ARRAY_BUFFER, mesh.vertices.size() * sizeof(components::Vertex), &mesh.vertices[0], GL_STATIC_DRAW);
	
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.ebo);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, mesh.indices.size() * sizeof(u32), &mesh.indices[0], GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(components::Vertex), (void*)0);
	
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(components::Vertex), (void*)offsetof(components::Vertex, normal));

	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(components::Vertex), (void*)offsetof(components::Vertex, texCoords));

	//glEnableVertexAttribArray(3);
	//glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(components::Vertex), (void*)offsetof(components::Vertex, tangent));
	
	//glEnableVertexAttribArray(4);
	//glVertexAttribPointer(4, 3, GL_FLOAT, GL_FALSE, sizeof(components::Vertex), (void*)offsetof(components::Vertex, bitangent));

	glBindVertexArray(0);
}

void systems::MeshOnSetSystem(flecs::entity e, components::Mesh& mesh) {
	components::MeshInit(mesh);
}

void systems::ModelSystem(flecs::entity e, components::Mesh& mesh) {

}

void systems::RegisterModelSystem(flecs::world& world) {
	world.system<components::Mesh>()
		.kind(flecs::OnUpdate)
		.each(systems::ModelSystem);
}

void systems::RegisterModelEvents(flecs::world& world) {
	world.observer<components::Mesh>()
		.event(flecs::OnSet)
		.each(systems::MeshOnSetSystem);
}

void systems::DrawMesh(flecs::entity& e, components::Mesh& mesh) {

}

modules::ModelModule::ModelModule(flecs::world& world) {
	world.module<modules::ModelModule>();
	world.import<modules::MaterialModule>();
	components::RegisterMeshComponents(world);
	systems::RegisterModelSystem(world);
	systems::RegisterModelEvents(world);
}
