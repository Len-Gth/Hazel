#include "hzpch.h"
#include "OpenGLBuffer.h"

#include <glad/glad.h>

namespace Hazel
{
	//////////////////////////////
	// OpenGLVertexBuffer ////////
	//////////////////////////////

	Hazel::OpenGLVertexBuffer::OpenGLVertexBuffer(float* vertices, int32_t size)
	{
		glCreateBuffers(1, &m_RendererID);
		glBindBuffer(GL_ARRAY_BUFFER, m_RendererID);
		glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);
	}

	OpenGLVertexBuffer::~OpenGLVertexBuffer()
	{
		glDeleteBuffers(1, &m_RendererID);
	}

	OpenGLVertexBuffer::OpenGLVertexBuffer(OpenGLVertexBuffer&& other) noexcept
		: m_Layout{}
	{
		swap(*this, other);
	}

	OpenGLVertexBuffer& OpenGLVertexBuffer::operator=(OpenGLVertexBuffer&& other) noexcept
	{
		if (this != &other)
		{
			OpenGLVertexBuffer tmp(std::move(other)); // Not required with trivial destructor
			swap(*this, tmp);
		}
		return *this;
	}

	void OpenGLVertexBuffer::Bind() const
	{
		glBindBuffer(GL_ARRAY_BUFFER, m_RendererID);
	}

	void OpenGLVertexBuffer::Unbind() const
	{
		glBindBuffer(GL_ARRAY_BUFFER, 0);
	}

	//////////////////////////////
	// OpenGLIndexBuffer /////////
	//////////////////////////////

	Hazel::OpenGLIndexBuffer::OpenGLIndexBuffer(int32_t* indices, int32_t count)
		: m_Count(count)
	{
		glCreateBuffers(1, &m_RendererID);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_RendererID);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * sizeof(*indices), indices, GL_STATIC_DRAW);
	}

	OpenGLIndexBuffer::~OpenGLIndexBuffer()
	{
		glDeleteBuffers(1, &m_RendererID);
	}

	OpenGLIndexBuffer::OpenGLIndexBuffer(OpenGLIndexBuffer&& other) noexcept
		: m_Count{}
	{
		swap(*this, other);
	}

	OpenGLIndexBuffer& OpenGLIndexBuffer::operator=(OpenGLIndexBuffer&& other) noexcept
	{
		if (this != &other)
		{
			OpenGLIndexBuffer tmp(std::move(other));
			swap(*this, tmp);
		}
		return *this;
	}

	void OpenGLIndexBuffer::Bind() const
	{
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_RendererID);
	}

	void OpenGLIndexBuffer::Unbind() const
	{
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	}

	void swap(OpenGLVertexBuffer& a, OpenGLVertexBuffer& b) noexcept
	{
		using std::swap;
		swap(a.m_Layout, b.m_Layout);
		swap(a.m_RendererID, b.m_RendererID);
	}

	void swap(OpenGLIndexBuffer& a, OpenGLIndexBuffer& b) noexcept
	{
		using std::swap;
		swap(a.m_Count, b.m_Count);
		swap(a.m_RendererID, b.m_RendererID);
	}
}