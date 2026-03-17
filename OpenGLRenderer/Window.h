#pragma once
#include <string>

class GLFWwindow;

namespace GraphicsEngine {

	class __declspec(dllexport) Window {
	public:
		Window();
		~Window();

		int Initialize(int width, int height, std::string	appName);
		void Update();
		void Terminate();

		bool ShouldClose();

	private:
		GLFWwindow* m_window = nullptr;
		int m_width = 0;
		int m_height = 0;
	};
}

