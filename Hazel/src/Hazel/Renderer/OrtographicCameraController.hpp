#pragma once

#include "Hazel/Core/Core.hpp"
#include "Hazel/Core/Timestep.hpp"
#include "Hazel/Events/ApplicationEvent.hpp"
#include "Hazel/Events/MouseEvent.hpp"
#include "Hazel/Renderer/OrtographicCamera.hpp"

namespace Hazel
{
	class OrtographicCameraController
	{
	public:
		OrtographicCameraController(float aspectRatio, bool enableRotation = false);

		void OnUpdate(Timestep ts);
		void OnEvent(Event& e);

		inline OrthographicCamera& GetCamera() { return m_Camera; }
		inline const OrthographicCamera& GetCamera() const { return m_Camera; }

		inline float GetZoomLevel() const { return m_ZoomLevel; }
		inline void SetZoomLevel(float value) { m_ZoomLevel = value; }

	private:
		bool OnMouseScrolled(MouseScrolledEvent& e);
		bool OnWindowResize(WindowResizeEvent& e);
	private:
		float m_AspectRatio;
		float m_ZoomLevel = 1.0f;
		OrthographicCamera m_Camera;
		glm::vec3 m_CameraPosition = { 0.0f, 0.0f, 0.0f };

		float m_CameraRotation = 0.0f; // In degrees, in the anti-clockwise direction
		float m_CameraTranslationSpeed = 2.0f;
		float m_CameraRotationSpeed = 100.0f;

		bool m_RotationEnabled;
	};
}