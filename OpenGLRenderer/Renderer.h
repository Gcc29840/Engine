#pragma once
#include <vector>
#include <unordered_map>

namespace aie {
	class ShaderProgram;
}

namespace GraphicsEngine {

	class Camera;
	class Mesh;
	
	
	class __declspec(dllexport) Renderer {
	public:
		Renderer();
		~Renderer();

		bool Initialize();

		void Update();

		void Terminate();

		void AddMesh(Mesh* mesh, int shaderIndex);
		void AddShader(aie::ShaderProgram* shaderProgram);

	private:
		Camera* m_camera = nullptr;

		std::vector<Mesh*> m_meshes;
		std::vector<aie::ShaderProgram*> m_shaders;
		std::unordered_map<Mesh*, int> m_shaderMappings;
	};
}

