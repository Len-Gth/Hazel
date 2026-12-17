#pragma once

#include <Hazel.hpp>

#include "Timer.hpp"

class Sandbox2D : public Hazel::Layer
{
public:
	Sandbox2D();
	~Sandbox2D() override = default;

	void OnAttach() override;
	void OnDetach() override;
	void OnUpdate(Hazel::Timestep timestep) override;
	void OnImGuiRender() override;
	void OnEvent(Hazel::Event& e) override;

private:
	Hazel::OrtographicCameraController m_CameraController;
	Hazel::Ref<Hazel::Texture2D> m_CheckerBoardTexture;

	glm::vec4 m_RectangleColor = { 0.2f, 0.8f, 0.3f, 1.0f };

	std::vector<ProfileResult> m_ProfileResults;
};