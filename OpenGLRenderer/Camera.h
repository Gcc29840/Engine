#pragma once
#include "glm/matrix.hpp"

namespace GraphicsEngine {
	
	class Camera {
	public:
		Camera();
		~Camera();

		void Initialize(float width, float height, float theta, float phi, glm::vec3 pos);
		void DebugDraw();

		glm::mat4 GetProjectionView() { return m_projection * m_view; }

		void MoveRight(float distance);
		void MoveUp(float distance);
		void MoveForward(float distance);

		void RotateTheta(float degrees);
		void RotatePhi(float degrees);

		void UpdateMatrices();

		glm::vec3 GetPosition() { return m_position; }

	private:
		glm::mat4 m_view;
		glm::mat4 m_projection;

		float m_theta;
		float m_phi;
		glm::vec3 m_position;

		float m_width;
		float m_height;
	};

}

