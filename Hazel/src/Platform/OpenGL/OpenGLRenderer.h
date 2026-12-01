#pragma once

#include "Hazel/Renderer/Renderer.h"

namespace Hazel
{
	class OpenGLRenderer : public Renderer
	{
	public:
		virtual ~OpenGLRenderer() = default;

	private:
		// RenderCommand
		void SetClearColorImpl(const glm::vec4& color) override;
		void ClearImpl() override;
		void DrawIndexedImpl(const std::shared_ptr<VertexArray>& vertexArray) override;

		// ResourceFactory
		VertexBuffer* CreateVertexBufferImpl(float* vertices, int32_t size) override;
		IndexBuffer* CreateIndexBufferImpl(int32_t* indices, int32_t count) override;
		Shader* CreateShaderImpl(const std::string& vertexSrc, const std::string& fragmentSrc) override;
		VertexArray* CreateVertexArrayImpl() override;
	};
}