#include "hzpch.hpp"
#include "OpenGLBuffer.hpp"

#include <glad/glad.h>

namespace Hazel
{
	//////////////////////////////
	// OpenGLVertexBuffer ////////
	//////////////////////////////

	Hazel::OpenGLVertexBuffer::OpenGLVertexBuffer(RawArrPtr<float> vertices, int32_t size)
	{
		HZ_PROFILE_FUNCTION();

		glCreateBuffers(1, &m_RendererID);
		glBindBuffer(GL_ARRAY_BUFFER, m_RendererID);
		glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);
	}

	OpenGLVertexBuffer::~OpenGLVertexBuffer()
	{
		HZ_PROFILE_FUNCTION();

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
			OpenGLVertexBuffer tmp(std::move(other));
			swap(*this, tmp);
		}
		return *this;
	}

	void OpenGLVertexBuffer::Bind() const
	{
		HZ_PROFILE_FUNCTION();

		glBindBuffer(GL_ARRAY_BUFFER, m_RendererID);
	}

	void OpenGLVertexBuffer::Unbind() const
	{
		HZ_PROFILE_FUNCTION();

		glBindBuffer(GL_ARRAY_BUFFER, 0);
	}

	//////////////////////////////
	// OpenGLIndexBuffer /////////
	//////////////////////////////

	Hazel::OpenGLIndexBuffer::OpenGLIndexBuffer(RawArrPtr<int32_t> indices, int32_t count)
		: m_Count(count)
	{
		HZ_PROFILE_FUNCTION();

		glCreateBuffers(1, &m_RendererID);
		glBindBuffer(GL_ARRAY_BUFFER, m_RendererID);
		glBufferData(GL_ARRAY_BUFFER, count * sizeof(*indices), indices, GL_STATIC_DRAW);
	}

	OpenGLIndexBuffer::~OpenGLIndexBuffer()
	{
		HZ_PROFILE_FUNCTION();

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
		HZ_PROFILE_FUNCTION();

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_RendererID);
	}

	void OpenGLIndexBuffer::Unbind() const
	{
		HZ_PROFILE_FUNCTION();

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