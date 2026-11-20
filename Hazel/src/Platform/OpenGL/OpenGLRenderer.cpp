#include "hzpch.h"
#include "OpenGLRenderer.h"

#include "OpenGLBuffer.h"
#include "OpenGLShader.h"
#include "OpenGLVertexArray.h"

namespace Hazel
{
	VertexBuffer* OpenGLRenderer::CreateVertexBufferImpl(float* vertices, uint32_t size)
	{
		return new OpenGLVertexBuffer(vertices, size);
	}

	IndexBuffer* OpenGLRenderer::CreateIndexBufferImpl(uint32_t* indices, uint32_t count)
	{
		return new OpenGLIndexBuffer(indices, count);
	}

	Shader* OpenGLRenderer::CreateShaderImpl(const std::string& vertexSrc, const std::string& fragmentSrc)
	{
		return new OpenGLShader(vertexSrc, fragmentSrc);
	}

	VertexArray* OpenGLRenderer::CreateVertexArrayImpl()
	{
		return new OpenGLVertexArray();
	}
}