#pragma once
#include "glm/glm.hpp"

namespace GraphicsEngine {

	class __declspec(dllexport) Mesh {
	public:
		struct Vertex {
			glm::vec4 position;
			glm::vec4 normal;
			glm::vec2 texCoord;
		};

	public:
		Mesh();
		virtual ~Mesh();

		void InitializeQuad();

		virtual void Draw();

		void SetTransform(const glm::mat4& transform);
		glm::mat4 GetTransform()const;

	private:
		unsigned int m_triCount;

		unsigned int m_vao;
		unsigned int m_vbo;
		unsigned int m_ibo;

		glm::mat4 m_transform;
	};
}

