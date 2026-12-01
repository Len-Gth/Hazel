#pragma once

#include "Hazel/Core.h"
#include "Hazel/Renderer/VertexArray.h"

namespace Hazel
{
	class HAZEL_API OpenGLVertexArray : public VertexArray
	{
	public:
		OpenGLVertexArray();
		virtual ~OpenGLVertexArray();
		OpenGLVertexArray(const OpenGLVertexArray&) = delete;
		OpenGLVertexArray(OpenGLVertexArray&& other) noexcept;
		OpenGLVertexArray& operator=(const OpenGLVertexArray&) = delete;
		OpenGLVertexArray& operator=(OpenGLVertexArray&& other) noexcept;
		friend void swap(OpenGLVertexArray& a, OpenGLVertexArray& b) noexcept;


		void Bind() const override;
		void Unbind() const override;

		void AddVertexBuffer(std::shared_ptr<VertexBuffer>& vertexBuffer) override;
		void SetIndexBuffer(std::shared_ptr<IndexBuffer>& indexBuffer) override;

		const std::vector<std::shared_ptr<VertexBuffer>>& GetVertexBuffer() const override;
		const std::shared_ptr<IndexBuffer>& GetIndexBuffer() const override;

	private:
		uint32_t m_RendererID = 0;
		std::vector<std::shared_ptr<VertexBuffer>> m_VertexBuffers{};
		std::shared_ptr<IndexBuffer> m_IndexBuffer{};
	};
}