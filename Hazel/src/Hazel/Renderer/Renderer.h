#pragma once

#include "Buffer.h"
#include "Shader.h"
#include "VertexArray.h"

namespace Hazel
{
	enum class RendererAPI
	{
		None = 0, 
		OpenGL = 1
	};

	class Renderer
	{
	public:
		virtual ~Renderer() = default;

		inline static RendererAPI GetAPI() { return s_RendererAPI; }
		static void SetAPI(RendererAPI api);

		static VertexBuffer* CreateVertexBuffer(float* vertices, uint32_t size);
		static IndexBuffer* CreateIndexBuffer(uint32_t* indices, uint32_t count);
		static Shader* CreateShader(const std::string& vertexSrc, const std::string& fragmentSrc);
		static VertexArray* CreateVertexArray();

	private:
		virtual VertexBuffer* CreateVertexBufferImpl(float* vertices, uint32_t size) = 0;
		virtual IndexBuffer* CreateIndexBufferImpl(uint32_t* indices, uint32_t count) = 0;
		virtual Shader* CreateShaderImpl(const std::string& vertexSrc, const std::string& fragmentSrc) = 0;
		virtual VertexArray* CreateVertexArrayImpl() = 0;

		static std::unique_ptr<Renderer> s_Instance;
		static RendererAPI s_RendererAPI;
	};
}