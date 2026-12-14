#pragma once

#include "Hazel/Renderer/Texture.hpp"

#include <filesystem>
#include <glad/glad.h> // [TODO]: Remove if possible

namespace Hazel
{
	class OpenGLTexture2D : public Texture2D
	{
	public:
		OpenGLTexture2D(uint32_t width, uint32_t height);
		OpenGLTexture2D(const std::filesystem::path& filepath);
		~OpenGLTexture2D() override = default;


		inline uint32_t GetWidth() const override { return m_Width; }
		inline uint32_t GetHeight() const override { return m_Height; }

		void SetData(RawPtr<void> data, uint32_t size) override;
		
		void Bind(uint32_t slot) const override;

	private:
		std::filesystem::path m_Path;
		uint32_t m_Width, m_Height;
		uint32_t m_RendererID = 0;
		GLenum m_InternalFormat;
		GLenum m_DataFormat;
	};
}