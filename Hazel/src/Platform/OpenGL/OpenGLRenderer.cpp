#include "hzpch.h"
#include "OpenGLRenderer.h"

#include "OpenGLBuffer.h"
#include "OpenGLShader.h"
#include "OpenGLVertexArray.h"
#include "OpenGLTexture.h"

#include <glad/glad.h>

namespace Hazel
{
	//////////////////////////
	// RenderCommands ////////
	//////////////////////////

	void OpenGLRenderer::Init_Impl()
	{
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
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

	RawPtr<VertexBuffer> OpenGLRenderer::CreateVertexBuffer_Impl(RawArrRef<float> vertices, int32_t size)
	{
		return MakeRawPtr<OpenGLVertexBuffer>(vertices, size);
	}

	RawPtr<IndexBuffer> OpenGLRenderer::CreateIndexBuffer_Impl(RawArrRef<int32_t> indices, int32_t count)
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

	RawPtr<Texture2D> OpenGLRenderer::CreateTexture2D_Impl(const std::string& path)
	{
		return MakeRawPtr<OpenGLTexture2D>(path);
	}
}