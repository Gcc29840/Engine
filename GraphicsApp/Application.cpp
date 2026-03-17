#include "Application.h"
#include "Renderer.h"
#include "Window.h"
#include "Mesh.h"
#include "glm/ext.hpp"
#include "Shader.h"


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

	shader->loadShader(aie::eShaderStage::VERTEX, "../bin/shaders/Simple.vert");
	shader->loadShader(aie::eShaderStage::FRAGMENT, "../bin/shaders/Simple.frag");

	if (shader->link() == false) {
		initCode = -5;
	}

	m_renderer->AddShader(shader);

	Mesh* mesh = new Mesh();
	mesh->InitializeQuad();

	glm::mat4 quadTransform = {
		10, 0, 0, 0,
		0, 10, 0, 0,
		0, 0, 10, 0,
		0, 0, 0, 1
	};

	mesh->SetTransform(quadTransform);

	m_renderer->AddMesh(mesh, 0);

	return initCode;
}

int Application::Run() {

	while (!m_window->ShouldClose()) {
		m_window->Update();
	
		m_renderer->Update();
	}
	return 0;
}

void Application::Terminate() {
	m_renderer->Terminate();
	m_window->Terminate();
}


