#include "hzpch.hpp"
#include "OrtographicCameraController.hpp"

#include "Hazel/Core/Input.hpp"
#include "Hazel/Core/KeyCodes.hpp"

namespace Hazel
{
	OrtographicCameraController::OrtographicCameraController(float aspectRatio, bool enableRotation)
		: m_AspectRatio(aspectRatio)
		, m_Camera(-aspectRatio * m_ZoomLevel, aspectRatio * m_ZoomLevel, -m_ZoomLevel, m_ZoomLevel)
		, m_RotationEnabled(enableRotation)
	{ }

	void OrtographicCameraController::OnUpdate(Timestep ts)
	{
		// Camera Position
		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_A))
			m_CameraPosition.x -= m_ZoomLevel * m_CameraTranslationSpeed * ts;
		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_D))
			m_CameraPosition.x += m_ZoomLevel * m_CameraTranslationSpeed * ts;
		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_S))
			m_CameraPosition.y -= m_ZoomLevel * m_CameraTranslationSpeed * ts;
		if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_W))
			m_CameraPosition.y += m_ZoomLevel * m_CameraTranslationSpeed * ts;
		// Camera Rotation
		if (m_RotationEnabled)
		{
			if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_Q))
				m_CameraRotation += m_CameraRotationSpeed * ts;
			if (Hazel::Input::IsKeyPressed(Hazel::HZ_KEY_E))
				m_CameraRotation -= m_CameraRotationSpeed * ts;
			m_Camera.SetRotation(m_CameraRotation);
		}
		m_Camera.SetPosition(m_CameraPosition);
	}

	void OrtographicCameraController::OnEvent(Event& e)
	{
		EventDispatcher dispatcher(e);
		dispatcher.Dispatch<MouseScrolledEvent>(HZ_BIND_EVENT_FN(OnMouseScrolled));
		dispatcher.Dispatch<WindowResizeEvent>(HZ_BIND_EVENT_FN(OnWindowResize));
	}

	bool OrtographicCameraController::OnMouseScrolled(MouseScrolledEvent& e)
	{
		m_ZoomLevel -= e.GetYOffset() * 0.25f;
		m_ZoomLevel = std::max(m_ZoomLevel, 0.25f);
		m_ZoomLevel = std::min(m_ZoomLevel, 10.0f);
		m_Camera.SetProjection(-m_AspectRatio * m_ZoomLevel, m_AspectRatio * m_ZoomLevel, -m_ZoomLevel, m_ZoomLevel);
		return false;
	}

	bool OrtographicCameraController::OnWindowResize(WindowResizeEvent& e)
	{
		m_AspectRatio = static_cast<float>(e.GetWidth()) / static_cast<float>(e.GetHeight());
		m_Camera.SetProjection(-m_AspectRatio * m_ZoomLevel, m_AspectRatio * m_ZoomLevel, -m_ZoomLevel, m_ZoomLevel);
		return false;
	}
}