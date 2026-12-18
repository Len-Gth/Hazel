#pragma once

#include "Hazel/Renderer/Renderer.hpp"

namespace Hazel
{
	class OpenGLRenderer : public Renderer
	{
	public:
		~OpenGLRenderer() override = default;

	private:
		// RenderCommand
		void Init_Impl() override;
		void SetViewPort_Impl(uint32_t x, uint32_t y, uint32_t width, uint32_t height) override;
		void SetClearColor_Impl(const glm::vec4& color) override;
		void Clear_Impl() override;
		void DrawIndexed_Impl(const Ref<VertexArray>& vertexArray) override;

		// ResourceFactory
		RawPtr<VertexBuffer> CreateVertexBuffer_Impl(RawArrPtr<float> vertices, int32_t size) override;
		RawPtr<IndexBuffer> CreateIndexBuffer_Impl(RawArrPtr<int32_t> indices, int32_t count) override;
		RawPtr<Shader> CreateShader_Impl(const std::string& name, const std::string& vertexSrc, const std::string& fragmentSrc) override;
		RawPtr<Shader> CreateShader_Impl(const std::string& name, const std::filesystem::path& filepath) override;
		RawPtr<VertexArray> CreateVertexArray_Impl() override;
		RawPtr<Texture2D> CreateTexture2D_Impl(uint32_t width, uint32_t height) override;
		RawPtr<Texture2D> CreateTexture2D_Impl(const std::filesystem::path& filepath) override;
	};
}