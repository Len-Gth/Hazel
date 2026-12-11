#pragma once

#include "Hazel/Core/Core.hpp"
#include "Hazel/Renderer/VertexArray.hpp"

namespace Hazel
{
	class HAZEL_API OpenGLVertexArray : public VertexArray
	{
	public:
		OpenGLVertexArray();
		~OpenGLVertexArray() override;
		OpenGLVertexArray(const OpenGLVertexArray&) = delete;
		OpenGLVertexArray(OpenGLVertexArray&& other) noexcept;
		OpenGLVertexArray& operator=(const OpenGLVertexArray&) = delete;
		OpenGLVertexArray& operator=(OpenGLVertexArray&& other) noexcept;
		friend void swap(OpenGLVertexArray& a, OpenGLVertexArray& b) noexcept;


		void Bind() const override;
		void Unbind() const override;

		void AddVertexBuffer(Ref<VertexBuffer>& vertexBuffer) override;
		void SetIndexBuffer(Ref<IndexBuffer>& indexBuffer) override;

		const std::vector<Hazel::Ref<VertexBuffer>>& GetVertexBuffer() const override;
		const Hazel::Ref<IndexBuffer>& GetIndexBuffer() const override;

	private:
		uint32_t m_RendererID = 0;
		uint32_t m_VertexBufferIndex = 0;
		std::vector<Hazel::Ref<VertexBuffer>> m_VertexBuffers{};
		Hazel::Ref<IndexBuffer> m_IndexBuffer{};
	};
}