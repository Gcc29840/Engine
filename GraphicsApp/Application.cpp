#include "Application.h"
#include "Renderer.h"
#include "Window.h"
#include "Mesh.h"
#include "glm/ext.hpp"
#include "Shader.h"
#include <chrono>
#include <iostream>


Application::Application() {
	m_window = new Window();
	m_renderer = new Renderer();
}

Application::~Application() {
	if (m_window) {
		delete m_window;
		m_window = nullptr;
	}

	if (m_renderer) {
		delete m_renderer;
		m_renderer = nullptr;
	}
}

int Application::Initialize(std::string appName) {


	int initCode = m_window->Initialize(WindowWidth, WindowHeight, appName);

	if (m_renderer->Initialize() == false) {
		initCode = -4;
	}

	aie::ShaderProgram* shader = new aie::ShaderProgram();

	shader->loadShader(aie::eShaderStage::VERTEX, "../bin/shaders/Phong.vert");
	shader->loadShader(aie::eShaderStage::FRAGMENT, "../bin/shaders/Phong.frag");

	if (shader->link() == false) {
		initCode = -5;
	}

	m_renderer->AddShader(shader);


	Mesh* mesh = new Mesh();
	mesh->InitializeFromFile("../bin/stanford/bunny.obj");
	mesh->LoadMaterial("../bin/stanford/bunny.mtl");

	glm::mat4 bunnyTransform = {
		1, 0, 0, 0,
		0, 1, 0, 0,
		0, 0, 1, 0,
		0, 0, 0, 1
	};

	mesh->SetTransform(bunnyTransform);

	m_renderer->AddMesh(mesh, 0);

	m_renderer->SetLightDirection(glm::normalize(glm::vec3(-1, 0, 0)));

	return initCode;
}

int Application::Run() {

	float lastSystemTime = m_window->GetTime();
	

	while (!m_window->ShouldClose()) {
		float deltaTime = m_window->GetTime() - lastSystemTime;

		m_window->Update();

		m_mousePos = m_window->GetMousePos();

		//handle input
		glm::vec3 translation = { 0,0,0 };

		float speed = deltaTime * 10;

		if (m_window->IsKeyDown(KEY_W)) {
			translation.z += speed;
		}
		if (m_window->IsKeyDown(KEY_S)) {
			translation.z -= speed;
		}
		if (m_window->IsKeyDown(KEY_A)) {
			translation.x -= speed;
		}
		if (m_window->IsKeyDown(KEY_D)) {
			translation.x += speed;
		}
		if (m_window->IsKeyDown(KEY_X)) {
			translation.y += speed;
		}
		if (m_window->IsKeyDown(KEY_Z)) {
			translation.y -= speed;
		}
		m_renderer->TranslateCamera(translation);
		
		if (m_window->IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {

			glm::vec2 mouseDelta = m_mousePos - m_lastMousePos;

			m_renderer->RotateCamera(-(speed * mouseDelta.y), speed * mouseDelta.x);
		}
		

		m_renderer->Update(deltaTime);

		m_lastMousePos = m_mousePos;
		lastSystemTime += deltaTime;
	}
	return 0;
}

void Application::Terminate() {
	m_renderer->Terminate();
	m_window->Terminate();
}


