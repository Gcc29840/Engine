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
		m_light = new Light();
	}
	
	Renderer::~Renderer() {
		if (m_camera) {
			delete m_camera;
			m_camera = nullptr;
		}
		if (m_light) {
			delete m_light;
			m_light = nullptr;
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
	
		m_camera->Initialize(16, 9, -135, glm::degrees(-atan(14/10)), {10, 10, 10});

		m_light->direction = { 0, 1, 0 };
		m_light->colour = { 1, 1, 1 };

		m_ambientLight = { 0.25, 0.25, 0.25 };

		return true;
	}
	
	void Renderer::Update(float deltaTime) {
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		aie::Gizmos::clear();

		m_camera->UpdateMatrices();
		m_camera->DebugDraw();
		aie::Gizmos::draw(m_camera->GetProjectionView());


		for (int i = 0; i < m_shaders.size(); i++) {
			m_shaders[i]->bind();
		}

		for (int i = 0; i < m_meshes.size(); i++) {

			//bind lighting transforms
			m_shaders[m_shaderMappings.at(m_meshes[i])]->bindUniform("LightDirection", m_light->direction);
			m_shaders[m_shaderMappings.at(m_meshes[i])]->bindUniform("AmbientColour", m_ambientLight);
			m_shaders[m_shaderMappings.at(m_meshes[i])]->bindUniform("LightColour", m_light->colour);
			
			m_shaders[m_shaderMappings.at(m_meshes[i])]->bindUniform("CameraPosition", m_camera->GetPosition());
			

			//bind transform
			glm::mat4 plm = m_camera->GetProjectionView() * m_meshes[i]->GetTransform();
			m_shaders[m_shaderMappings.at(m_meshes[i])]->bindUniform("ProjectionViewModel", plm);

			m_shaders[m_shaderMappings.at(m_meshes[i])]->bindUniform("ModelMatrix", m_meshes[i]->GetTransform());


			m_meshes[i]->ApplyMaterial(m_shaders[m_shaderMappings.at(m_meshes[i])]);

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

	void Renderer::TranslateCamera(glm::vec3 translation) {
		m_camera->MoveUp(translation.y);
		m_camera->MoveRight(translation.x);
		m_camera->MoveForward(translation.z);
	}

	void Renderer::RotateCamera(float phi, float theta) {
		m_camera->RotatePhi(phi);
		m_camera->RotateTheta(theta);
	}
}
