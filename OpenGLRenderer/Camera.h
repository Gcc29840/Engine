#pragma once
#include "glm/matrix.hpp"

namespace GraphicsEngine {
	
	class Camera {
	public:
		Camera();
		~Camera();

		void Initialize();
		void DebugDraw();

		glm::mat4 GetProjectionView() { return m_projection * m_view; }

	private:
		glm::mat4 m_view;
		glm::mat4 m_projection;
	};

}

