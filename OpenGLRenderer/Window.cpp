#include "pch.h"
#include "Window.h"
#include "GLFW/glfw3.h"

namespace GraphicsEngine {

	Window::Window() {
	}
	
	Window::~Window() {
	
	}
	
	int Window::Initialize(int width, int height, std::string appName) {
	
		if (glfwInit() == false) {
			return -1;
		}
	
		m_window = glfwCreateWindow(width, height, appName.c_str(), nullptr, nullptr);
	
		if (m_window == nullptr) {
			glfwTerminate();
			return -2;
		}
	
		glfwMakeContextCurrent(m_window);
	
		return 0;
	}
	
	void Window::Update() {
		glfwSwapBuffers(m_window);
		glfwPollEvents();
	}

	void Window::Terminate() {

	}
	
	bool Window::ShouldClose() {
		return glfwWindowShouldClose(m_window) || glfwGetKey(m_window, GLFW_KEY_ESCAPE) ==	GLFW_PRESS;
	}

}
