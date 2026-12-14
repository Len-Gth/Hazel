#pragma once

#include "Hazel/Renderer/Texture.hpp"

namespace Hazel
{
	class OpenGLTexture2D : public Texture2D
	{
	public:
		OpenGLTexture2D(const std::filesystem::path& filepath);
		~OpenGLTexture2D() override = default;

		inline uint32_t GetWidth() const override { return m_Width; }
		inline uint32_t GetHeight() const override { return m_Height; }

		void Bind(uint32_t slot) const override;

	private:
		std::filesystem::path m_Path;
		uint32_t m_Width, m_Height;
		uint32_t m_RendererID = 0;
	};
}