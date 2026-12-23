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
	HZ_PROFILE_FUNCTION();

	m_CheckerBoardTexture = Hazel::Renderer::CreateTexture2D("assets/textures/Checkerboard.png");
}

void Sandbox2D::OnDetach()
{
	HZ_PROFILE_FUNCTION();

}

void Sandbox2D::OnUpdate(Hazel::Timestep ts)
{
	HZ_PROFILE_FUNCTION();

	//////////////////////////
	// ONUPDATE //////////////
	//////////////////////////

	m_CameraController.OnUpdate(ts);

	//////////////////////////
	// ONRENDER //////////////
	//////////////////////////

	{
		HZ_PROFILE_SCOPE("Renderer Prep");

		Hazel::Renderer::SetClearColor({ 0.1f, 0.1f, 0.1f, 1 });
		Hazel::Renderer::Clear();
	}

	{
		HZ_PROFILE_SCOPE("Renderer Draw");

		Hazel::Renderer2D::BeginScene(m_CameraController.GetCamera());
		Hazel::Renderer2D::DrawQuad({ 
			.Position{ -1.0f, 0.0f, 0.0f },
			.Size{ 0.8f, 0.8f },
			.Rotation =  45.0f,
			.Color{ 0.8f, 0.2f, 0.3f, 1.0f } 
			});
		Hazel::Renderer2D::DrawQuad({ 
			.Position{ 0.5f, -0.5f, 0.0f }, 
			.Size{ 0.5f, 0.75f }, 
			.Rotation = 75.0f, 
			.Color = m_RectangleColor 
			});
		Hazel::Renderer2D::DrawQuad({ 
			.Position{ 0.0f, 0.0f, -0.1f }, 
			.Size{ 10.0f, 10.0f }, 
			.Color = { 0.8f, 0.9f, 1.0f, 1.0f }, 
			.Texture = m_CheckerBoardTexture, 
			.TexTilingFactor = 10.0f 
			});
		Hazel::Renderer2D::EndScene();
	}
}

void Sandbox2D::OnImGuiRender()
{
	ImGui::Begin("Settings");
	ImGui::ColorEdit4("Rectangle Color", glm::value_ptr(m_RectangleColor));
	ImGui::End();
}

void Sandbox2D::OnEvent(Hazel::Event& e)
{
	m_CameraController.OnEvent(e);
}