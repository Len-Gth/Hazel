#pragma once

#include "Hazel/Renderer/Renderer.h"

namespace Hazel
{
	class OpenGLRenderer : public Renderer
	{
	public:
		~OpenGLRenderer() override = default;

	private:
		// RenderCommand
		void SetClearColorImpl(const glm::vec4& color) override;
		void ClearImpl() override;
		void DrawIndexedImpl(const Ref<VertexArray>& vertexArray) override;

		// ResourceFactory
		RawRef<VertexBuffer> CreateVertexBufferImpl(RawArrRef<float> vertices, int32_t size) override;
		RawRef<IndexBuffer> CreateIndexBufferImpl(RawArrRef<int32_t> indices, int32_t count) override;
		RawRef<Shader> CreateShaderImpl(const std::string& vertexSrc, const std::string& fragmentSrc) override;
		RawRef<VertexArray> CreateVertexArrayImpl() override;
	};
}