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

	RawRef<VertexBuffer> OpenGLRenderer::CreateVertexBuffer_Impl(RawArrRef<float> vertices, int32_t size)
	{
		return MakeRawRef<OpenGLVertexBuffer>(vertices, size);
	}

	RawRef<IndexBuffer> OpenGLRenderer::CreateIndexBuffer_Impl(RawArrRef<int32_t> indices, int32_t count)
	{
		return MakeRawRef<OpenGLIndexBuffer>(indices, count);
	}

	RawRef<Shader> OpenGLRenderer::CreateShader_Impl(const std::string& vertexSrc, const std::string& fragmentSrc)
	{
		return MakeRawRef<OpenGLShader>(vertexSrc, fragmentSrc);
	}

	RawRef<VertexArray> OpenGLRenderer::CreateVertexArray_Impl()
	{
		return MakeRawRef<OpenGLVertexArray>();
	}

	RawRef<Texture2D> OpenGLRenderer::CreateTexture2D_Impl(const std::string& path)
	{
		return MakeRawRef<OpenGLTexture2D>(path);
	}
}