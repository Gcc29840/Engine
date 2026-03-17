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
	
	void Camera::Initialize() {
		Gizmos::create(10000, 1000, 0, 0);
		m_view = glm::lookAt(glm::vec3(10, 10, 10), glm::vec3(0), glm::vec3(0, 1, 0));
		m_projection = glm::perspective(glm::pi<float>() * 0.25f, 16 / 9.f, 0.1f, 1000.f);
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

}