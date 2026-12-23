#pragma once
#include "glm/glm.hpp"

namespace aie { class ShaderProgram; }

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
		void Initialize(unsigned int vertexCount, const Vertex* vertices, unsigned int indexCount = 0, unsigned int* indices = nullptr);
		void InitializeFromFile(const char* filename);

		virtual void Draw();

		void LoadMaterial(const char* fileName);
		void ApplyMaterial(aie::ShaderProgram* shader);

		void SetTransform(const glm::mat4& transform);
		glm::mat4 GetTransform()const;

	private:
		unsigned int m_triCount;

		unsigned int m_vao;
		unsigned int m_vbo;
		unsigned int m_ibo;

		glm::vec3 m_Ka;
		glm::vec3 m_Kd;
		glm::vec3 m_Ks;
		float m_specularPower;

		glm::mat4 m_transform;
	};
}

