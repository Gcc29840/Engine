#include "pch.h"
#include "Mesh.h"
#include "glad.h"
#include <cassert>
#include "glm/ext.hpp"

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

void GraphicsEngine::Mesh::Draw() {
	glBindVertexArray(m_vao);

	if (m_ibo != 0) {
		glDrawElements(GL_TRIANGLES, 3 * m_triCount, GL_UNSIGNED_INT, 0);
	}
	else {
		glDrawArrays(GL_TRIANGLES, 0, 3 * m_triCount);
	}
}

void GraphicsEngine::Mesh::SetTransform(const glm::mat4& transform) {
	m_transform = transform;
}

glm::mat4 GraphicsEngine::Mesh::GetTransform() const {
	return m_transform;
}
