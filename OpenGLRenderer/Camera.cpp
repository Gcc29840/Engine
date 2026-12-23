#include "pch.h"
#include "Gizmos.h"
#include "Camera.h"
#include "glm/ext.hpp"

using namespace aie;

namespace GraphicsEngine {

	Camera::Camera() {
		m_view = glm::identity<glm::mat4>();
		m_projection = glm::identity<glm::mat4>();
	}
	
	Camera::~Camera() {
		Gizmos::destroy();
	}
	
	void Camera::Initialize(float width, float height, float theta, float phi, glm::vec3 pos) {
		Gizmos::create(10000, 1000, 0, 0);
		
		m_width = width;
		m_height = height;
		m_theta = theta;
		m_phi = phi;
		m_position = pos;

		UpdateMatrices();
	}
	
	void Camera::DebugDraw() {
	
		Gizmos::addTransform(glm::mat4(1));
	
		glm::vec4 white(1);
	
		glm::vec4 black(0, 0, 0, 1);
	
		for (int i = 0; i < 21; i++) {
			Gizmos::addLine(glm::vec3(-10 + i, 0, 10), glm::vec3(-10 + i, 0, -10), i == 10 ?	white : black);
	
			Gizmos::addLine(glm::vec3(10, 0, -10 + i), glm::vec3(-10, 0, -10 + i), i == 10 ?	white : black);
		}
	}

	void Camera::MoveRight(float distance) {

		float thetaR = glm::radians(m_theta);

		glm::vec3 right(-sin(thetaR), 0, cos(thetaR));

		m_position += right * distance;
	}

	void Camera::MoveUp(float distance) {
		m_position.y += distance;
	}

	void Camera::MoveForward(float distance) {
		float thetaR = glm::radians(m_theta);
		float phiR = glm::radians(m_phi);

		glm::vec3 forward(cos(phiR) * cos(thetaR), sin(phiR), cos(phiR) * sin(thetaR));

		m_position += forward * distance;
	}

	void Camera::RotateTheta(float degrees) {
		m_theta += degrees;
	}

	void Camera::RotatePhi(float degrees) {
		m_phi += degrees;

		if (m_phi > 70) {
			m_phi = 70;
		}
		if (m_phi < -70) {
			m_phi = -70;
		}
	}

	void Camera::UpdateMatrices() {
		//calculate view matrix
		float thetaR = glm::radians(m_theta);
		float phiR = glm::radians(m_phi);

		glm::vec3 forward(cos(phiR) * cos(thetaR), sin(phiR), cos(phiR) * sin(thetaR));

		m_view = glm::lookAt(m_position, m_position + forward, glm::vec3(0, 1, 0));

		//calculate projection matrix
		m_projection = glm::perspective(glm::pi<float>() * 0.25f, m_width / m_height, 0.1f, 1000.f);
	}

	

}