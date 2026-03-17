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

private:
	std::string m_name;

	Window* m_window;
	Renderer* m_renderer;
};

