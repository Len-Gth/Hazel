#include "hzpch.h"
#include "Renderer.h"

#include "Platform/OpenGL/OpenGLRenderer.h"

namespace Hazel
{
	std::unique_ptr<Renderer> Renderer::s_Instance = nullptr;
	RendererAPI Renderer::s_RendererAPI = RendererAPI::None;

	void Renderer::SetAPI(RendererAPI api)
	{
		s_RendererAPI = api;

		switch (Renderer::GetAPI())
		{
		case RendererAPI::None:
			HZ_CORE_ASSERT(false, "RendererAPI::None is currently not supported!");
			break;
		case RendererAPI::OpenGL:
			return s_Instance.reset(new OpenGLRenderer());
		}

		HZ_CORE_ASSERT(false, "Unknown RendererAPI!");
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