#include "pch.h"
#include "Mesh.h"
#include "glad.h"
#include <cassert>
#include "glm/ext.hpp"
#include <Windows.h>
#include "assimp/scene.h"
#include "assimp/cimport.h"
#include "Shader.h"
#include <fstream>
#include <sstream>
#include <vector>

GraphicsEngine::Mesh::Mesh() {
	m_triCount = 0;
	m_vao = 0;
	m_vbo = 0;
	m_ibo = 0;

	m_transform = glm::identity<glm::mat4>();
}

GraphicsEngine::Mesh::~Mesh() {
	glDeleteVertexArrays(1, &m_vao);
	glDeleteBuffers(1, &m_vbo);
	glDeleteBuffers(1, &m_ibo);
}

void GraphicsEngine::Mesh::InitializeQuad() {
	assert(m_vao == 0);

	glGenBuffers(1, &m_vbo);
	glGenVertexArrays(1, &m_vao);

	glBindVertexArray(m_vao);

	glBindBuffer(GL_ARRAY_BUFFER, m_vbo);


	Vertex vertices[6];
	vertices[0].position = { -0.5f, 0, 0.5f, 1 };
	vertices[1].position = { 0.5f, 0, 0.5f, 1 };
	vertices[2].position = { -0.5f, 0, -0.5f, 1 };
	
	vertices[3].position = { -0.5f, 0, -0.5f, 1 };
	vertices[4].position = { 0.5f, 0, 0.5f, 1 };
	vertices[5].position = { 0.5f, 0, -0.5f, 1 };


	glBufferData(GL_ARRAY_BUFFER, 6 * sizeof(Vertex), vertices, GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), 0);

	glBindVertexArray(0);

	glBindBuffer(GL_ARRAY_BUFFER, 0);

	m_triCount = 2;
}

void GraphicsEngine::Mesh::Initialize(unsigned int vertexCount, const Vertex* vertices, unsigned int indexCount, unsigned int* indices) {
	assert(m_vao == 0);

	//allocate buffers
	glGenBuffers(1, &m_vbo);
	//allocate vertex array
	glGenVertexArrays(1, &m_vao);
	glBindVertexArray(m_vao);

	//assign data to vertex buffer
	glBindBuffer(GL_ARRAY_BUFFER, m_vbo);

	//assign data to vertex array
	glBufferData(GL_ARRAY_BUFFER, vertexCount * sizeof(Vertex), vertices, GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), 0);

	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 4, GL_FLOAT, GL_TRUE, sizeof(Vertex),(void*)16);


	if (indexCount != 0) {
		//allocate index buffers
		glGenBuffers(1, &m_ibo);

		//assign data to index buffers
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ibo);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexCount * sizeof(unsigned int), indices, GL_STATIC_DRAW);

		m_triCount = indexCount / 3;

	}
	else {
		m_triCount = vertexCount / 3;
	}

	//deallocate buffers
	glBindVertexArray(0);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);

}

void GraphicsEngine::Mesh::InitializeFromFile(const char* filename) {
	const aiScene* scene = aiImportFile(filename, 0);

	//if (scene == nullptr) {
	//	return;
	//}

	aiMesh* mesh = scene->mMeshes[0];

	int numFaces = mesh->mNumFaces;
	std::vector<unsigned int> indices;

	for (int i = 0; i < numFaces; i++) {
		indices.push_back(mesh->mFaces[i].mIndices[0]);
		indices.push_back(mesh->mFaces[i].mIndices[2]);
		indices.push_back(mesh->mFaces[i].mIndices[1]);

		if (mesh->mFaces[i].mNumIndices == 4) {
			indices.push_back(mesh->mFaces[i].mIndices[0]);
			indices.push_back(mesh->mFaces[i].mIndices[3]);
			indices.push_back(mesh->mFaces[i].mIndices[2]);
		}
	}

	int numV = mesh->mNumVertices;
	Vertex* vertices = new Vertex[numV];

	for (int i = 0; i < numV; i++) {
		vertices[i].position = glm::vec4(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z, 1);
		vertices[i].normal = glm::vec4(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z, 0);
	}
	Initialize(numV, vertices, indices.size(), indices.data());
	

	delete[] vertices;
}

void GraphicsEngine::Mesh::Draw() {
	glBindVertexArray(m_vao);

	if (m_ibo != 0) {
		glDrawElements(GL_TRIANGLES, 3 * m_triCount, GL_UNSIGNED_INT, 0);
	}
	else {
		glDrawArrays(GL_TRIANGLES, 0, 3 * m_triCount);
	}
}

void GraphicsEngine::Mesh::LoadMaterial(const char* fileName) {
	std::fstream file(fileName, std::ios::in);
	std::string line;
	std::string header;
	char buffer[256];
	while (!file.eof()) {
		file.getline(buffer, 256);
		line = buffer;
		std::stringstream ss(line, std::stringstream::in || std::stringstream::out);

		if (line.find("Ka") == 0) {
			ss >> header >> m_Ka.x >> m_Ka.y >> m_Ka.z;
		}
		else if (line.find("Ks") == 0) {
			ss >> header >> m_Ks.x >> m_Ks.y >> m_Ks.z;
		}
		else if (line.find("Kd") == 0) {
			ss >> header >> m_Kd.x >> m_Kd.y >> m_Kd.z;
		}
		else if (line.find("Ns") == 0) {
			ss >> header >> m_specularPower;
		}
	}
}

void GraphicsEngine::Mesh::ApplyMaterial(aie::ShaderProgram* shader) {
	shader->bindUniform("Ka", m_Ka);
	shader->bindUniform("Kd", m_Kd);
	shader->bindUniform("Ks", m_Ks);
	shader->bindUniform("SpecularPower", m_specularPower);
}

void GraphicsEngine::Mesh::SetTransform(const glm::mat4& transform) {
	m_transform = transform;
}

glm::mat4 GraphicsEngine::Mesh::GetTransform() const {
	return m_transform;
}
