#include "hzpch.hpp"
#include "Renderer2D.hpp"

#include "Hazel/Renderer/Renderer.hpp"

namespace Hazel
{
	struct Renderer2DStorage
	{
		Ref<Shader> FlatColorShader;
		std::vector<Ref<VertexArray>> VertexArrayContainer; // [TEMP]: Have to create specific class for this
	};

	static Scope<Renderer2DStorage> s_Data;
}

namespace Hazel
{
	void Renderer2D::Init()
	{
		s_Data.reset(MakeRawPtr<Renderer2DStorage>());
		s_Data->FlatColorShader = Hazel::Renderer::CreateShader("assets/shaders/FlatColor.glsl");
	}

	void Renderer2D::Shutdown()
	{
		s_Data.reset();
	}

	void Renderer2D::BeginScene(const OrthographicCamera& camera)
	{
		s_Data->FlatColorShader->Bind();
		s_Data->FlatColorShader->UploadUniform<ShaderDataType::Mat4>("u_ViewProjection", camera.GetViewProjectionMatrix());
		s_Data->FlatColorShader->UploadUniform<ShaderDataType::Mat4>("u_Transform", glm::mat4(1.0f));
	}

	void Renderer2D::EndScene()
	{

	}

	void Renderer2D::DrawQuad(const glm::vec2& position, const glm::vec2& size, const glm::vec4& color)
	{
		DrawQuad({ position.x, position.y, 0.0f }, size, color);
	}

	void Renderer2D::DrawQuad(const glm::vec3& position, const glm::vec2& size, const glm::vec4& color)
	{
		// [TEMP]: This implementation is very unoptimized (and can't draw angled squares)
		s_Data->FlatColorShader->Bind();
		s_Data->FlatColorShader->UploadUniform<ShaderDataType::Float4>("u_Color", color);

		auto quadVertexArray = Renderer::CreateVertexArray();

		auto quadVertices = std::to_array<float>({
			position.x, position.y, position.z,
			position.x + size.x, position.y, position.z,
			position.x + size.x, position.y + size.y, position.z,
			position.x, position.y + size.y, position.z
		});

		auto quadVertexBuffer = Renderer::CreateVertexBuffer(
			quadVertices.data(),
			static_cast<int32_t>(sizeof(quadVertices))
		);

		quadVertexBuffer->SetLayout({
			{ ShaderDataType::Float3, "a_Position" }
		});
		quadVertexArray->AddVertexBuffer(quadVertexBuffer);

		auto quadIndices = std::to_array<int32_t>({ 0, 1, 2, 2, 3, 0 });
		auto quadIndexBuffer = Renderer::CreateIndexBuffer(
			quadIndices.data(),
			static_cast<int32_t>(quadIndices.size())
		);
		quadVertexArray->SetIndexBuffer(quadIndexBuffer);

		quadVertexArray->Bind();
		Renderer::DrawIndexed(quadVertexArray);

		//s_Data->VertexArrayContainer.push_back(quadVertexArray);
	}
}