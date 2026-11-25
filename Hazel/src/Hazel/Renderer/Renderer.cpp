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

	}

	void Renderer::SetClearColor(const glm::vec4& color)
	{
		s_Instance->SetClearColorImpl(color);
	}

	void Renderer::Clear()
	{
		s_Instance->ClearImpl();
	}

	void Renderer::Submit(const std::shared_ptr<Shader>& shader, const std::shared_ptr<VertexArray>& vertexArray)
	{
		shader->Bind();
		shader->UploadUniformMat4("u_ViewProjection", s_SceneData->ViewProjectionMatrix);

		vertexArray->Bind();
		s_Instance->DrawIndexedImpl(vertexArray);
	}

	VertexBuffer* Renderer::CreateVertexBuffer(float* vertices, uint32_t size)
	{
		return s_Instance->CreateVertexBufferImpl(vertices, size); 
	}

	IndexBuffer* Renderer::CreateIndexBuffer(uint32_t* indices, uint32_t count)
	{
		return s_Instance->CreateIndexBufferImpl(indices, count);
	}

	Shader* Renderer::CreateShader(const std::string& vertexSrc, const std::string& fragmentSrc)
	{
		return s_Instance->CreateShaderImpl(vertexSrc, fragmentSrc);
	}

	VertexArray* Renderer::CreateVertexArray()
	{
		return s_Instance->CreateVertexArrayImpl();
	}
}