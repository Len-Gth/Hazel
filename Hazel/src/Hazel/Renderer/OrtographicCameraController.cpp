#include "hzpch.hpp"
#include "OrtographicCameraController.hpp"

#include "Hazel/Core/Input.hpp"
#include "Hazel/Core/KeyCodes.hpp"
#include "Hazel/Debug/Instrumentor.hpp"

namespace Hazel
{
	OrtographicCameraController::OrtographicCameraController(float aspectRatio, bool enableRotation)
		: m_AspectRatio(aspectRatio)
		, m_Camera(-aspectRatio * m_ZoomLevel, aspectRatio * m_ZoomLevel, -m_ZoomLevel, m_ZoomLevel)
		, m_RotationEnabled(enableRotation)
	{ }

	void OrtographicCameraController::OnUpdate(Timestep ts)
	{
		HZ_PROFILE_FUNCTION();

		glm::vec2 rotationAmount = {
			cos(glm::radians(m_CameraRotation)) * m_CameraTranslationSpeed * ts *  m_ZoomLevel,
			sin(glm::radians(m_CameraRotation)) * m_CameraTranslationSpeed * ts * m_ZoomLevel
		};
		glm::vec2 intensity{ 0.0f, 0.0f };

		// Camera Position
		if (Hazel::Input::IsKeyPressed(Hazel::KeyCode::A))
			intensity.x -= 1;
		if (Hazel::Input::IsKeyPressed(Hazel::KeyCode::D))
			intensity.x += 1;
		if (Hazel::Input::IsKeyPressed(Hazel::KeyCode::S))
			intensity.y -= 1;
		if (Hazel::Input::IsKeyPressed(Hazel::KeyCode::W))
			intensity.y += 1;
		m_CameraPosition.x += intensity.x * rotationAmount.x - intensity.y * rotationAmount.y;
		m_CameraPosition.y += intensity.x * rotationAmount.y + intensity.y * rotationAmount.x;

		// Camera Rotation
		if (m_RotationEnabled)
		{
			if (Hazel::Input::IsKeyPressed(Hazel::KeyCode::Q))
				m_CameraRotation += m_CameraRotationSpeed * ts;
			if (Hazel::Input::IsKeyPressed(Hazel::KeyCode::E))
				m_CameraRotation -= m_CameraRotationSpeed * ts;
			m_Camera.SetRotation(m_CameraRotation);
		}
		m_Camera.SetPosition(m_CameraPosition);
	}

	void OrtographicCameraController::OnEvent(Event& e)
	{
		HZ_PROFILE_FUNCTION();

		EventDispatcher dispatcher(e);
		dispatcher.Dispatch<MouseScrolledEvent>(HZ_BIND_EVENT_FN(OnMouseScrolled));
		dispatcher.Dispatch<WindowResizeEvent>(HZ_BIND_EVENT_FN(OnWindowResize));
	}

	bool OrtographicCameraController::OnMouseScrolled(MouseScrolledEvent& e)
	{
		HZ_PROFILE_FUNCTION();

		m_ZoomLevel -= e.GetYOffset() * 0.25f;
		m_ZoomLevel = std::max(m_ZoomLevel, 0.25f);
		m_ZoomLevel = std::min(m_ZoomLevel, 10.0f);
		m_Camera.SetProjection(-m_AspectRatio * m_ZoomLevel, m_AspectRatio * m_ZoomLevel, -m_ZoomLevel, m_ZoomLevel);
		return false;
	}

	bool OrtographicCameraController::OnWindowResize(WindowResizeEvent& e)
	{
		HZ_PROFILE_FUNCTION();

		m_AspectRatio = static_cast<float>(e.GetWidth()) / static_cast<float>(e.GetHeight());
		m_Camera.SetProjection(-m_AspectRatio * m_ZoomLevel, m_AspectRatio * m_ZoomLevel, -m_ZoomLevel, m_ZoomLevel);
		return false;
	}
}