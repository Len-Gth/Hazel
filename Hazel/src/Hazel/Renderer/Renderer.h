#pragma once

#include "Hazel/Core.h"

#include "Buffer.h"
#include "Shader.h"
#include "VertexArray.h"
#include "OrtographicCamera.h"
#include "Texture.h"

#include <memory>
#include <glm/glm.hpp>

namespace Hazel
{
	enum class API
	{
		None = 0, 
		OpenGL = 1
	};

	class Renderer
	{
	public:
		virtual ~Renderer() = default;

		inline static API GetAPI() { return s_API; }
		static void SetAPI(API api);

		static void BeginScene(OrtographicCamera& camera);
		static void EndScene();

		// RenderCommand
		static void Init();
		static void SetClearColor(const glm::vec4& color);
		static void Clear();
		static void Submit(const std::shared_ptr<Shader>& shader, const std::shared_ptr<VertexArray>& vertexArray, const glm::mat4& transform = glm::mat4(1.0f));

		// ResourceFactory
		[[nodiscard]] static RawRef<VertexBuffer> CreateVertexBuffer(float* vertices, int32_t size);
		[[nodiscard]] static RawRef<IndexBuffer> CreateIndexBuffer(int32_t* indices, int32_t count);
		[[nodiscard]] static RawRef<Shader> CreateShader(const std::string& vertexSrc, const std::string& fragmentSrc);
		[[nodiscard]] static RawRef<VertexArray> CreateVertexArray();
		[[nodiscard]] static RawRef<Texture2D> CreateTexture2D(const std::string& path);

	private:
		// RenderCommand Implementation
		virtual void Init_Impl() = 0;
		virtual void SetClearColor_Impl(const glm::vec4& color) = 0;
		virtual void Clear_Impl() = 0;
		virtual void DrawIndexed_Impl(const std::shared_ptr<VertexArray>& vertexArray) = 0;

		// ResourceFactory Implementation
		[[nodiscard]] virtual RawRef<VertexBuffer> CreateVertexBuffer_Impl(float* vertices, int32_t size) = 0;
		[[nodiscard]] virtual RawRef<IndexBuffer> CreateIndexBuffer_Impl(int32_t* indices, int32_t count) = 0;
		[[nodiscard]] virtual RawRef<Shader> CreateShader_Impl(const std::string& vertexSrc, const std::string& fragmentSrc) = 0;
		[[nodiscard]] virtual RawRef<VertexArray> CreateVertexArray_Impl() = 0;
		[[nodiscard]] virtual RawRef<Texture2D> CreateTexture2D_Impl(const std::string& path) = 0;
	private:
		struct SceneData
		{
			glm::mat4 ViewProjectionMatrix{};
		};
		
		static Scope<SceneData> s_SceneData;
		static Scope<Renderer> s_Instance;
		static API s_API;
	};
}