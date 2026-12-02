#include "hzpch.h"
#include "OpenGLRenderer.h"

#include "OpenGLBuffer.h"
#include "OpenGLShader.h"
#include "OpenGLVertexArray.h"

#include <glad/glad.h>

namespace Hazel
{
	RawRef<VertexBuffer> OpenGLRenderer::CreateVertexBufferImpl(RawArrRef<float> vertices, int32_t size)
	{
		return new OpenGLVertexBuffer(vertices, size);
	}

	RawRef<IndexBuffer> OpenGLRenderer::CreateIndexBufferImpl(RawArrRef<int32_t> indices, int32_t count)
	{
		return new OpenGLIndexBuffer(indices, count);
	}

	RawRef<Shader> OpenGLRenderer::CreateShaderImpl(const std::string& vertexSrc, const std::string& fragmentSrc)
	{
		return new OpenGLShader(vertexSrc, fragmentSrc);
	}

	RawRef<VertexArray> OpenGLRenderer::CreateVertexArrayImpl()
	{
		return new OpenGLVertexArray();
	}

	void OpenGLRenderer::SetClearColorImpl(const glm::vec4& color)
	{
		glClearColor(color.r, color.g, color.b, color.a);
	}

	void OpenGLRenderer::ClearImpl()
	{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}

	void OpenGLRenderer::DrawIndexedImpl(const Ref<VertexArray>& vertexArray)
	{
		glDrawElements(GL_TRIANGLES, vertexArray->GetIndexBuffer()->GetCount(), GL_UNSIGNED_INT, nullptr);
	}
}