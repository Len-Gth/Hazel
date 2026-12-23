#include "hzpch.hpp"
#include "Renderer.hpp"

#include "Hazel/Renderer/Renderer2D.hpp"
#include "Hazel/Debug/Instrumentor.hpp"
#include "Platform/OpenGL/OpenGLRenderer.hpp"

namespace Hazel
{
	Scope<Renderer> Renderer::s_Instance = nullptr;
	API Renderer::s_API = API::None;
	Scope<Renderer::SceneData> Renderer::s_SceneData = MakeScope<Renderer::SceneData>();

	void Renderer::SetAPI(API api)
	{
		s_API = api;

		switch (Renderer::GetAPI())
		{
		case API::None:
			HZ_CORE_ASSERT(false, "Renderer::API::None is currently not supported!");
			break;
		case API::OpenGL:
			s_Instance.reset(MakeRawPtr<OpenGLRenderer>());
			break;
		default:
			HZ_CORE_ASSERT(false, "Unknown Renderer::API!");
		}
		Renderer::Init(); // [NOTE]: This might be moved after calling Renderer::SetAPI in Sandbox
	}

	void Renderer::BeginScene(OrthographicCamera& camera)
	{
		s_SceneData->ViewProjectionMatrix = camera.GetViewProjectionMatrix();
	}

	void Renderer::EndScene()
	{
		// [TODO]:
	}

	void Renderer::Init()
	{
		HZ_PROFILE_FUNCTION();

		s_Instance->Init_Impl();
		Renderer2D::Init();
	}

	void Renderer::Shutdown()
	{
		Renderer2D::Shutdown();
	}

	void Renderer::OnWindowResize(uint32_t width, uint32_t height)
	{
		s_Instance->SetViewPort_Impl(0, 0, width, height);
	}

	void Renderer::SetClearColor(const glm::vec4& color)
	{
		s_Instance->SetClearColor_Impl(color);
	}

	void Renderer::Clear()
	{
		s_Instance->Clear_Impl();
	}

	void Renderer::Submit(const std::shared_ptr<Shader>& shader, const std::shared_ptr<VertexArray>& vertexArray, const glm::mat4& transform)
	{
		HZ_CORE_ASSERT(shader && vertexArray);
		shader->Bind();
		shader->UploadUniform<ShaderDataType::Mat4>("u_ViewProjection", s_SceneData->ViewProjectionMatrix);
		shader->UploadUniform<ShaderDataType::Mat4>("u_Transform", transform);

		vertexArray->Bind();
		DrawIndexed(vertexArray);
	}

	void Renderer::DrawIndexed(const Ref<VertexArray>& vertexArray)
	{
		return s_Instance->DrawIndexed_Impl(vertexArray);
	}

	Ref<VertexBuffer> Renderer::CreateVertexBuffer(RawArrPtr<float> vertices, int32_t size)
	{
		HZ_CORE_ASSERT(size >= 0, "Error creating VertexBuffer!");
		return Ref<VertexBuffer>(s_Instance->CreateVertexBuffer_Impl(vertices, size)); 
	}

	Ref<IndexBuffer> Renderer::CreateIndexBuffer(RawArrPtr<int32_t> indices, int32_t count)
	{
		HZ_HEAVY_CORE_ASSERT((count >= 0 && [indices, count]() -> bool
			{
				for (int i = 0; i < count; ++i)
					if (indices[i] < 0)
						return false;
				return true;
			}()), "Error creating IndexBuffer!");
		return Ref<IndexBuffer>(s_Instance->CreateIndexBuffer_Impl(indices, count));
	}

	Ref<Shader> Renderer::CreateShader(const std::string& name, const std::string& vertexSrc, const std::string& fragmentSrc)
	{
		HZ_CORE_ASSERT(vertexSrc.size() && fragmentSrc.size(), "Error creating Shader!");
		return Ref<Shader>(s_Instance->CreateShader_Impl(name, vertexSrc, fragmentSrc));
	}

	Ref<Shader> Hazel::Renderer::CreateShader(const std::string& name, const std::filesystem::path& filepath)
	{
		HZ_CORE_ASSERT(not name.empty() && [&filepath]() -> bool
			{
				std::error_code ec;
				return std::filesystem::is_regular_file(filepath, ec) && not ec;
			}(), "Error creating Shader!");
		return Ref<Shader>(s_Instance->CreateShader_Impl(name, filepath));
	}

	Ref<Shader> Hazel::Renderer::CreateShader(const std::filesystem::path& filepath)
	{
		HZ_CORE_ASSERT([&filepath]() -> bool
			{
				std::error_code ec;
				return std::filesystem::is_regular_file(filepath, ec) && not ec;
			}(), "Error creating Shader!");
		return Ref<Shader>(s_Instance->CreateShader_Impl(filepath.stem().string(), filepath));
	}

	Ref<VertexArray> Renderer::CreateVertexArray()
	{
		return Ref<VertexArray>(s_Instance->CreateVertexArray_Impl());
	}

	Ref<Texture2D> Renderer::CreateTexture2D(uint32_t width, uint32_t height)
	{
		return Ref<Texture2D>(s_Instance->CreateTexture2D_Impl(width, height));
	}

	Ref<Texture2D> Hazel::Renderer::CreateTexture2D(const std::filesystem::path& filepath)
	{
		HZ_CORE_ASSERT([&filepath]() -> bool 
			{
				std::error_code ec;
				return std::filesystem::is_regular_file(filepath, ec) && not ec;
			}(), "Error creating Texture2D!");
		return Ref<Texture2D>(s_Instance->CreateTexture2D_Impl(filepath));
	}
}