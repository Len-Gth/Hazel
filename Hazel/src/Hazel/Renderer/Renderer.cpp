#include "hzpch.h"
#include "Renderer.h"

#include "Platform/OpenGL/OpenGLRenderer.h"

namespace Hazel
{
	std::unique_ptr<Renderer> Renderer::s_Instance = nullptr;
	API Renderer::s_API = API::None;
	Renderer::SceneData* Renderer::s_SceneData = new Renderer::SceneData;

	void Renderer::SetAPI(API api)
	{
		s_API = api;

		switch (Renderer::GetAPI())
		{
		case API::None:
			HZ_CORE_ASSERT(false, "Renderer::API::None is currently not supported!");
			break;
		case API::OpenGL:
			s_Instance.reset(new OpenGLRenderer());
			break;
		default:
			HZ_CORE_ASSERT(false, "Unknown Renderer::API!");
		}
	}

	void Renderer::BeginScene(OrtographicCamera& camera)
	{
		s_SceneData->ViewProjectionMatrix = camera.GetViewProjectionMatrix();
	}

	void Renderer::EndScene()
	{
		// To be implemented
	}

	void Renderer::SetClearColor(const glm::vec4& color)
	{
		s_Instance->SetClearColorImpl(color);
	}

	void Renderer::Clear()
	{
		s_Instance->ClearImpl();
	}

	void Renderer::Submit(const std::shared_ptr<Shader>& shader, const std::shared_ptr<VertexArray>& vertexArray, const glm::mat4& transform)
	{
		HZ_CORE_ASSERT(shader && vertexArray);
		shader->Bind();
		shader->UploadUniform<ShaderDataType::Mat4>("u_ViewProjection", s_SceneData->ViewProjectionMatrix);
		shader->UploadUniform<ShaderDataType::Mat4>("u_Transform", transform);

		vertexArray->Bind();
		s_Instance->DrawIndexedImpl(vertexArray);
	}

	RawRef<VertexBuffer> Renderer::CreateVertexBuffer(float* vertices, int32_t size)
	{
		HZ_CORE_ASSERT(size >= 0);
		return s_Instance->CreateVertexBufferImpl(vertices, size); 
	}

	RawRef<IndexBuffer> Renderer::CreateIndexBuffer(int32_t* indices, int32_t count)
	{
		HZ_CORE_ASSERT(count >= 0 && [&]() -> bool
			{
				for (int i = 0; i < count; ++i)
					if (indices[i] < 0)
						return false;
				return true;
			}());
		return s_Instance->CreateIndexBufferImpl(indices, count);
	}

	RawRef<Shader> Renderer::CreateShader(const std::string& vertexSrc, const std::string& fragmentSrc)
	{
		HZ_CORE_ASSERT(vertexSrc.size() && fragmentSrc.size());
		return s_Instance->CreateShaderImpl(vertexSrc, fragmentSrc);
	}

	RawRef<VertexArray> Renderer::CreateVertexArray()
	{
		return s_Instance->CreateVertexArrayImpl();
	}
}