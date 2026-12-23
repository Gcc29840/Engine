#pragma once
#include <vector>
#include <unordered_map>
#include "glm/vec3.hpp"

namespace aie {
	class ShaderProgram;
}

namespace GraphicsEngine {

	class Camera;
	class Mesh;
	
	
	class __declspec(dllexport) Renderer {
	public:

		struct Light {
			glm::vec3 direction;
			glm::vec3 colour;
		};

		Renderer();
		~Renderer();

		bool Initialize();

		void Update(float deltaTime);

		void Terminate();

		void AddMesh(Mesh* mesh, int shaderIndex);
		void AddShader(aie::ShaderProgram* shaderProgram);

		void TranslateCamera(glm::vec3 translation);
		void RotateCamera(float phi, float theta);

		void SetLightDirection(glm::vec3 direction) { m_light->direction = direction; }

	private:
		Camera* m_camera = nullptr;

		std::vector<Mesh*> m_meshes;
		std::vector<aie::ShaderProgram*> m_shaders;
		std::unordered_map<Mesh*, int> m_shaderMappings;

		Light* m_light;

		glm::vec3 m_ambientLight;
	};
}

