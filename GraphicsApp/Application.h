#pragma once
#include "Gizmos.h"
#include "Shader.h"
#include <string>

namespace GraphicsEngine {
	class Window;
	class Mesh;
	class Renderer;
}

using namespace GraphicsEngine;


const int WindowWidth = 1280;
const int WindowHeight = 720;

class Application {
public:
	Application();
	~Application();

	int Initialize(std::string appName);
	
	int Run();

	void Terminate();

	glm::vec2 GetMouseDelta() { return m_mousePos - m_lastMousePos; }

private:
	std::string m_name;

	Window* m_window;
	Renderer* m_renderer;

	glm::vec2 m_mousePos;
	glm::vec2 m_lastMousePos;
};

