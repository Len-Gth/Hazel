#pragma once

#include "Buffer.h"
#include "Shader.h"
#include "VertexArray.h"
#include "OrtographicCamera.h"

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
		static void SetClearColor(const glm::vec4& color);
		static void Clear();
		static void Submit(const std::shared_ptr<Shader>& shader, const std::shared_ptr<VertexArray>& vertexArray, const glm::mat4& transform = glm::mat4(1.0f));

		// ResourceFactory
		[[nodiscard]] static RawRef<VertexBuffer> CreateVertexBuffer(float* vertices, int32_t size);
		[[nodiscard]] static RawRef<IndexBuffer> CreateIndexBuffer(int32_t* indices, int32_t count);
		[[nodiscard]] static RawRef<Shader> CreateShader(const std::string& vertexSrc, const std::string& fragmentSrc);
		[[nodiscard]] static RawRef<VertexArray> CreateVertexArray();

	private:
		// RenderCommand Implementation
		virtual void SetClearColorImpl(const glm::vec4& color) = 0;
		virtual void ClearImpl() = 0;
		virtual void DrawIndexedImpl(const std::shared_ptr<VertexArray>& vertexArray) = 0;

		// ResourceFactory Implementation
		[[nodiscard]] virtual RawRef<VertexBuffer> CreateVertexBufferImpl(float* vertices, int32_t size) = 0;
		[[nodiscard]] virtual RawRef<IndexBuffer> CreateIndexBufferImpl(int32_t* indices, int32_t count) = 0;
		[[nodiscard]] virtual RawRef<Shader> CreateShaderImpl(const std::string& vertexSrc, const std::string& fragmentSrc) = 0;
		[[nodiscard]] virtual RawRef<VertexArray> CreateVertexArrayImpl() = 0;
	private:
		struct SceneData
		{
			glm::mat4 ViewProjectionMatrix{};
		};
		
		static SceneData* s_SceneData;
		static std::unique_ptr<Renderer> s_Instance;
		static API s_API;
	};
}