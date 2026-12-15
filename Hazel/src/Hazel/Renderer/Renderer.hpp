#pragma once

#include "Hazel/Core/Core.hpp"
#include "Hazel/Renderer/Buffer.hpp"
#include "Hazel/Renderer/Shader.hpp"
#include "Hazel/Renderer/VertexArray.hpp"
#include "Hazel/Renderer/OrtographicCamera.hpp"
#include "Hazel/Renderer/Texture.hpp"

#include <memory>
#include <filesystem>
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

		static void BeginScene(OrthographicCamera& camera);
		static void EndScene();

		// RenderCommand
		static void Init();
		static void Shutdown();
		static void OnWindowResize(uint32_t width, uint32_t height);
		static void SetClearColor(const glm::vec4& color);
		static void Clear();
		static void Submit(const Ref<Shader>& shader, const Ref<VertexArray>& vertexArray, const glm::mat4& transform = glm::mat4(1.0f));
		static void DrawIndexed(const Ref<VertexArray>& vertexArray);

		// ResourceFactory
		[[nodiscard]] static Ref<VertexBuffer> CreateVertexBuffer(RawArrRef<float> vertices, int32_t size);
		[[nodiscard]] static Ref<IndexBuffer> CreateIndexBuffer(RawArrRef<int32_t> indices, int32_t count);
		[[nodiscard]] static Ref<Shader> CreateShader(const std::string& name, const std::string& vertexSrc, const std::string& fragmentSrc);
		[[nodiscard]] static Ref<Shader> CreateShader(const std::string& name, const std::filesystem::path& filepath);
		[[nodiscard]] static Ref<Shader> CreateShader(const std::filesystem::path& filepath);
		[[nodiscard]] static Ref<VertexArray> CreateVertexArray();
		[[nodiscard]] static Ref<Texture2D> CreateTexture2D(uint32_t width, uint32_t height);
		[[nodiscard]] static Ref<Texture2D> CreateTexture2D(const std::filesystem::path& filepath);

	private:
		// RenderCommand Implementation
		virtual void Init_Impl() = 0;
		virtual void SetViewPort_Impl(uint32_t x, uint32_t y, uint32_t width, uint32_t height) = 0;
		virtual void SetClearColor_Impl(const glm::vec4& color) = 0;
		virtual void Clear_Impl() = 0;
		virtual void DrawIndexed_Impl(const Ref<VertexArray>& vertexArray) = 0;

		// ResourceFactory Implementation
		[[nodiscard]] virtual RawPtr<VertexBuffer> CreateVertexBuffer_Impl(RawArrRef<float> vertices, int32_t size) = 0;
		[[nodiscard]] virtual RawPtr<IndexBuffer> CreateIndexBuffer_Impl(RawArrRef<int32_t> indices, int32_t count) = 0;
		[[nodiscard]] virtual RawPtr<Shader> CreateShader_Impl(const std::string& name, const std::string& vertexSrc, const std::string& fragmentSrc) = 0;
		[[nodiscard]] virtual RawPtr<Shader> CreateShader_Impl(const std::string& name, const std::filesystem::path& filepath) = 0;
		[[nodiscard]] virtual RawPtr<VertexArray> CreateVertexArray_Impl() = 0;
		[[nodiscard]] virtual RawPtr<Texture2D> CreateTexture2D_Impl(uint32_t width, uint32_t height) = 0;
		[[nodiscard]] virtual RawPtr<Texture2D> CreateTexture2D_Impl(const std::filesystem::path& filepath) = 0;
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