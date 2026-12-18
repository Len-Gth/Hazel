#include "hzpch.hpp"
#include "OpenGLRenderer.hpp"

#include "Platform/OpenGL/OpenGLBuffer.hpp"
#include "Platform/OpenGL/OpenGLShader.hpp"
#include "Platform/OpenGL/OpenGLVertexArray.hpp"
#include "Platform/OpenGL/OpenGLTexture.hpp"

#include <glad/glad.h>

namespace Hazel
{
	//////////////////////////
	// RenderCommands ////////
	//////////////////////////

	void OpenGLRenderer::Init_Impl()
	{
		HZ_PROFILE_FUNCTION();

		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		glEnable(GL_DEPTH_TEST);
	}

	void OpenGLRenderer::SetViewPort_Impl(uint32_t x, uint32_t y, uint32_t width, uint32_t height)
	{
		glViewport(x, y, width, height);
	}

	void OpenGLRenderer::SetClearColor_Impl(const glm::vec4& color)
	{
		glClearColor(color.r, color.g, color.b, color.a);
	}

	void OpenGLRenderer::Clear_Impl()
	{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}

	void OpenGLRenderer::DrawIndexed_Impl(const Ref<VertexArray>& vertexArray)
	{
		glDrawElements(GL_TRIANGLES, vertexArray->GetIndexBuffer()->GetCount(), GL_UNSIGNED_INT, nullptr);
	}

	//////////////////////////
	// ResourceFactory ///////
	//////////////////////////

	RawPtr<VertexBuffer> OpenGLRenderer::CreateVertexBuffer_Impl(RawArrPtr<float> vertices, int32_t size)
	{
		return MakeRawPtr<OpenGLVertexBuffer>(vertices, size);
	}

	RawPtr<IndexBuffer> OpenGLRenderer::CreateIndexBuffer_Impl(RawArrPtr<int32_t> indices, int32_t count)
	{
		return MakeRawPtr<OpenGLIndexBuffer>(indices, count);
	}

	RawPtr<Shader> OpenGLRenderer::CreateShader_Impl(const std::string& name, const std::string& vertexSrc, const std::string& fragmentSrc)
	{
		return MakeRawPtr<OpenGLShader>(name, vertexSrc, fragmentSrc);
	}

	RawPtr<Shader> Hazel::OpenGLRenderer::CreateShader_Impl(const std::string& name, const std::filesystem::path& filepath)
	{
		return MakeRawPtr<OpenGLShader>(name, filepath);
	}

	RawPtr<VertexArray> OpenGLRenderer::CreateVertexArray_Impl()
	{
		return MakeRawPtr<OpenGLVertexArray>();
	}

	RawPtr<Texture2D> OpenGLRenderer::CreateTexture2D_Impl(uint32_t width, uint32_t height)
	{
		return MakeRawPtr<OpenGLTexture2D>(width, height);
	}

	RawPtr<Texture2D> Hazel::OpenGLRenderer::CreateTexture2D_Impl(const std::filesystem::path& filepath)
	{
		return MakeRawPtr<OpenGLTexture2D>(filepath);
	}
}