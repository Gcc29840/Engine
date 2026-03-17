#include "pch.h"
#include "Renderer.h"
#include <Windows.h>
#include "glad.h"
#include "Gizmos.h"
#include "Mesh.h"
#include "Camera.h"
#include "Shader.h"

namespace GraphicsEngine {

	Renderer::Renderer() {
		m_camera = new Camera();
	}
	
	Renderer::~Renderer() {
		if (m_camera) {
			delete m_camera;
			m_camera = nullptr;
		}

		for (int i = 0; i < m_meshes.size(); i++) {
			delete m_meshes[i];
			m_meshes[i] = nullptr;
		}

		for (int i = 0; i < m_shaders.size(); i++) {
			delete m_shaders[i];
			m_shaders[i] = nullptr;
		}
	}
	
	bool Renderer::Initialize() {
		if (!gladLoadGL()) {
			return false;
		}

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glClearColor(0.5, 0.5, 0.5, 1.f);
		glEnable(GL_DEPTH_TEST);
	
		m_camera->Initialize();

		return true;
	}
	
	void Renderer::Update() {
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		aie::Gizmos::clear();

		m_camera->DebugDraw();


		aie::Gizmos::draw(m_camera->GetProjectionView());

		for (int i = 0; i < m_shaders.size(); i++) {
			m_shaders[i]->bind();
		}

		for (int i = 0; i < m_meshes.size(); i++) {

			glm::mat4 plm = m_camera->GetProjectionView() * m_meshes[i]->GetTransform();

			m_shaders[m_shaderMappings.at(m_meshes[i])]->bindUniform("ProjectionViewModel", plm);

			m_meshes[i]->Draw();
		}
	}
	
	void Renderer::Terminate() {
	
	}
	void Renderer::AddMesh(Mesh* mesh, int shaderIndex) {
		m_meshes.push_back(mesh);

		m_shaderMappings.insert(std::pair<Mesh*, int>(mesh, shaderIndex));
	}
	void Renderer::AddShader(aie::ShaderProgram* shaderProgram) {
		m_shaders.push_back(shaderProgram);
	}
}
