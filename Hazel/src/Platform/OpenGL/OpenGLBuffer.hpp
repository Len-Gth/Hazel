#pragma once

#include "Hazel/Renderer/Buffer.hpp"

namespace Hazel
{
	class OpenGLVertexBuffer : public VertexBuffer 
	{
	public:
		OpenGLVertexBuffer(RawArrRef<float> vertices, int32_t size);
		~OpenGLVertexBuffer() override;
		OpenGLVertexBuffer(const OpenGLVertexBuffer&) = delete;
		OpenGLVertexBuffer(OpenGLVertexBuffer&& other) noexcept;
		OpenGLVertexBuffer& operator=(const OpenGLVertexBuffer&) = delete;
		OpenGLVertexBuffer& operator=(OpenGLVertexBuffer&& other) noexcept;
		friend void swap(OpenGLVertexBuffer& a, OpenGLVertexBuffer& b) noexcept;

		void Bind() const override;
		void Unbind() const override;

		inline const BufferLayout& GetLayout() const override { return m_Layout; }
		inline void SetLayout(const BufferLayout& buffer) override { m_Layout = buffer; }

	private:
		BufferLayout m_Layout{};
		uint32_t m_RendererID = 0;
	};

	class OpenGLIndexBuffer : public IndexBuffer
	{
	public:
		OpenGLIndexBuffer(RawArrRef<int32_t> indices, int32_t count);
		~OpenGLIndexBuffer() override;
		OpenGLIndexBuffer(const OpenGLIndexBuffer&) = delete;
		OpenGLIndexBuffer(OpenGLIndexBuffer&& other) noexcept;
		OpenGLIndexBuffer& operator=(const OpenGLIndexBuffer&) = delete;
		OpenGLIndexBuffer& operator=(OpenGLIndexBuffer&& other) noexcept;
		friend void swap(OpenGLIndexBuffer& a, OpenGLIndexBuffer& b) noexcept;

		void Bind() const override;
		void Unbind() const override;
		inline uint32_t GetCount() const override { return m_Count; }

	private:
		uint32_t m_RendererID = 0;
		int32_t m_Count{};
	};
}