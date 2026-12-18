#include "hzpch.hpp"
#include "Renderer2D.hpp"

#include "Hazel/Renderer/Renderer.hpp"
#include "Hazel/Debug/Instrumentor.hpp"

#include <glm/gtc/matrix_transform.hpp>

namespace Hazel
{
	struct Renderer2DStorage
	{
		Ref<VertexArray> QuadVertexArray;
		Ref<Shader> TextureShader;
		Ref<Texture2D> WhiteTexture;
	};

	static Scope<Renderer2DStorage> s_Data;
}

namespace Hazel
{
	void Renderer2D::Init()
	{
		HZ_PROFILE_FUNCTION();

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

		// WhileColorShader
		s_Data->WhiteTexture = Renderer::CreateTexture2D(1, 1);
		uint32_t whiteTextureData = 0xffffffff;
		s_Data->WhiteTexture->SetData(&whiteTextureData, sizeof(whiteTextureData));

		// TextureShader
		s_Data->TextureShader = Renderer::CreateShader("assets/shaders/Texture.glsl");
		s_Data->TextureShader->Bind();
		s_Data->TextureShader->UploadUniform<ShaderDataType::Int>("u_Texture", 0);
	}

	void Renderer2D::Shutdown()
	{
		HZ_PROFILE_FUNCTION();

		s_Data.reset();
	}

	void Renderer2D::BeginScene(const OrthographicCamera& camera)
	{
		HZ_PROFILE_FUNCTION();

		s_Data->TextureShader->Bind();
		s_Data->TextureShader->UploadUniform<ShaderDataType::Mat4>("u_ViewProjection", camera.GetViewProjectionMatrix());
	}

	void Renderer2D::EndScene()
	{
		HZ_PROFILE_FUNCTION();

	}

	void Renderer2D::DrawQuad(const DrawQuad_Struct& values)
	{
		HZ_PROFILE_FUNCTION();

		s_Data->TextureShader->UploadUniform<ShaderDataType::Float4>("u_Color", values.color);
		s_Data->TextureShader->UploadUniform<ShaderDataType::Float>("u_TilingFactor", values.texTilingFactor);
		if (values.texture)
			values.texture->Bind();
		else
			s_Data->WhiteTexture->Bind();

		glm::mat4 transform = glm::translate(glm::mat4(1.0f), values.position) *
			glm::rotate(glm::mat4(1.0f), glm::radians(values.rotation), glm::vec3(0.0f, 0.0f, 1.0f)) *
			glm::scale(glm::mat4(1.0f), { values.size.x, values.size.y, 1.0f });
		s_Data->TextureShader->UploadUniform<ShaderDataType::Mat4>("u_Transform", transform);

		s_Data->QuadVertexArray->Bind();
		Renderer::DrawIndexed(s_Data->QuadVertexArray);
	}
}