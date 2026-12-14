#include "hzpch.hpp"
#include "Renderer2D.hpp"

#include "Hazel/Renderer/Renderer.hpp"

#include <glm/gtc/matrix_transform.hpp>

namespace Hazel
{
	struct Renderer2DStorage
	{
		Ref<VertexArray> QuadVertexArray;
		Ref<Shader> FlatColorShader;
		Ref<Shader> TextureShader;
	};

	static Scope<Renderer2DStorage> s_Data;
}

namespace Hazel
{
	void Renderer2D::Init()
	{
		s_Data.reset(MakeRawPtr<Renderer2DStorage>());

		// QuadVertexArray
		s_Data->QuadVertexArray = Renderer::CreateVertexArray();

		auto quadVertices = std::to_array<float>({
				-0.5f, -0.5f, 0.0f, 0.0f, 0.0f,
				 0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
				 0.5f,  0.5f, 0.0f, 1.0f, 1.0f,
				-0.5f,  0.5f, 0.0f, 0.0f, 1.0f
		});

		auto quadVertexBuffer = Renderer::CreateVertexBuffer(
			quadVertices.data(),
			static_cast<int32_t>(sizeof(quadVertices))
		);

		quadVertexBuffer->SetLayout({
			{ ShaderDataType::Float3, "a_Position" },
			{ ShaderDataType::Float2, "a_TexCoord" }
		});
		s_Data->QuadVertexArray->AddVertexBuffer(quadVertexBuffer);

		auto quadIndices = std::to_array<int32_t>({ 0, 1, 2, 2, 3, 0 });
		auto quadIndexBuffer = Renderer::CreateIndexBuffer(
			quadIndices.data(),
			static_cast<int32_t>(quadIndices.size())
		);
		s_Data->QuadVertexArray->SetIndexBuffer(quadIndexBuffer);

		// FlatColorShader
		s_Data->FlatColorShader = Renderer::CreateShader("assets/shaders/FlatColor.glsl");

		// TextureShader
		s_Data->TextureShader = Renderer::CreateShader("assets/shaders/Texture.glsl");
		s_Data->TextureShader->Bind();
		s_Data->TextureShader->UploadUniform<ShaderDataType::Int>("u_Texture", 0);
	}

	void Renderer2D::Shutdown()
	{
		s_Data.reset();
	}

	void Renderer2D::BeginScene(const OrthographicCamera& camera)
	{
		s_Data->FlatColorShader->Bind();
		s_Data->FlatColorShader->UploadUniform<ShaderDataType::Mat4>("u_ViewProjection", camera.GetViewProjectionMatrix());

		s_Data->TextureShader->Bind();
		s_Data->TextureShader->UploadUniform<ShaderDataType::Mat4>("u_ViewProjection", camera.GetViewProjectionMatrix());
	}

	void Renderer2D::EndScene()
	{

	}

	void Renderer2D::DrawQuad(const glm::vec2& position, const glm::vec2& size, float rotation, const glm::vec4& color)
	{
		DrawQuad({ position.x, position.y, 0.0f }, size, rotation, color);
	}

	void Renderer2D::DrawQuad(const glm::vec3& position, const glm::vec2& size, float rotation, const glm::vec4& color)
	{
		s_Data->FlatColorShader->Bind();
		s_Data->FlatColorShader->UploadUniform<ShaderDataType::Float4>("u_Color", color);

		glm::mat4 transform = glm::translate(glm::mat4(1.0f), position) *
			glm::rotate(glm::mat4(1.0f), glm::radians(rotation), glm::vec3(0.0f, 0.0f, 1.0f)) *
			glm::scale(glm::mat4(1.0f), { size.x, size.y, 1.0f });
		s_Data->FlatColorShader->UploadUniform<ShaderDataType::Mat4>("u_Transform", transform);

		s_Data->QuadVertexArray->Bind();
		Renderer::DrawIndexed(s_Data->QuadVertexArray);
	}

	void Renderer2D::DrawQuad(const glm::vec2& position, const glm::vec2& size, float rotation, Ref<Texture2D> texture)
	{
		DrawQuad({ position.x, position.y, 0.0f }, size, rotation, texture);
	}

	void Renderer2D::DrawQuad(const glm::vec3& position, const glm::vec2& size, float rotation, Ref<Texture2D> texture)
	{
		texture->Bind();
		s_Data->TextureShader->Bind();

		glm::mat4 transform = glm::translate(glm::mat4(1.0f), position) *
			glm::rotate(glm::mat4(1.0f), glm::radians(rotation), glm::vec3(0.0f, 0.0f, 1.0f)) *
			glm::scale(glm::mat4(1.0f), { size.x, size.y, 1.0f });

		s_Data->TextureShader->UploadUniform<ShaderDataType::Mat4>("u_Transform", transform);

		s_Data->QuadVertexArray->Bind();
		Renderer::DrawIndexed(s_Data->QuadVertexArray);
	}
}