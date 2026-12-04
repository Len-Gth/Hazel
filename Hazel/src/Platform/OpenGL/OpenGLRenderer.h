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
		void Init_Impl() override;
		void SetClearColor_Impl(const glm::vec4& color) override;
		void Clear_Impl() override;
		void DrawIndexed_Impl(const Ref<VertexArray>& vertexArray) override;

		// ResourceFactory
		RawRef<VertexBuffer> CreateVertexBuffer_Impl(RawArrRef<float> vertices, int32_t size) override;
		RawRef<IndexBuffer> CreateIndexBuffer_Impl(RawArrRef<int32_t> indices, int32_t count) override;
		RawRef<Shader> CreateShader_Impl(const std::string& vertexSrc, const std::string& fragmentSrc) override;
		RawRef<VertexArray> CreateVertexArray_Impl() override;
		RawRef<Texture2D> CreateTexture2D_Impl(const std::string& path) override;
	};
}