#include "Sandbox2D.hpp"

#include <imgui/imgui.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <format>
#include <ranges>

Sandbox2D::Sandbox2D()
	: Layer("Sandbox2D")
	, m_CameraController(1280.0f / 720.0f, true)
{ }

void Sandbox2D::OnAttach()
{
	m_CheckerBoardTexture = Hazel::Renderer::CreateTexture2D("assets/textures/Checkerboard.png");
}

void Sandbox2D::OnDetach()
{
	
}

void Sandbox2D::OnUpdate(Hazel::Timestep ts)
{
	PROFILE_SCOPE("Sandbox2D::OnUpdate");

	//////////////////////////
	// ONUPDATE //////////////
	//////////////////////////

	{
		PROFILE_SCOPE("CameraController::OnUpdate");
		m_CameraController.OnUpdate(ts);
	}

	//////////////////////////
	// ONRENDER //////////////
	//////////////////////////

	{
		PROFILE_SCOPE("Renderer Prep");

		Hazel::Renderer::SetClearColor({ 0.1f, 0.1f, 0.1f, 1 });
		Hazel::Renderer::Clear();
	}

	{
		PROFILE_SCOPE("Renderer Draw");

		Hazel::Renderer2D::BeginScene(m_CameraController.GetCamera());
		Hazel::Renderer2D::DrawQuad({ .position{ -1.0f, 0.0f, 0.0f }, .size{ 0.8f, 0.8f }, .rotation =  45.0f , .color{ 0.8f, 0.2f, 0.3f, 1.0f } });
		Hazel::Renderer2D::DrawQuad({ .position{ 0.5f, -0.5f, 0.0f }, .size{ 0.5f, 0.75f }, .rotation = 75.0f, .color = m_RectangleColor });
		Hazel::Renderer2D::DrawQuad({ .position{ 0.0f, 0.0f, -0.1f }, .size{ 10.0f, 10.0f }, .color = { 0.8f, 0.9f, 1.0f, 1.0f }, .texture = m_CheckerBoardTexture, .texTilingFactor = 10.0f });
		Hazel::Renderer2D::EndScene();
	}
}

void Sandbox2D::OnImGuiRender()
{
	ImGui::Begin("Settings");
	ImGui::ColorEdit4("Rectangle Color", glm::value_ptr(m_RectangleColor));

	for (auto& result : m_ProfileResults | std::views::reverse)
	{
		ImGui::TextUnformatted(std::format("{:.3f}ms {}", result.Time, result.Name).c_str());
	}
	ImGui::End();

	m_ProfileResults.clear();
}

void Sandbox2D::OnEvent(Hazel::Event& e)
{
	m_CameraController.OnEvent(e);
}