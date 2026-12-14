#include "hzpch.hpp"
#include "OpenGLTexture.hpp"

#include <stb_image.cpp>

#include <glad/glad.h>

namespace Hazel
{
    OpenGLTexture2D::OpenGLTexture2D(uint32_t width, uint32_t height)
        : m_Width(width) 
        , m_Height(height)
        , m_InternalFormat(GL_RGBA8)
        , m_DataFormat(GL_RGBA)
    {
        glCreateTextures(GL_TEXTURE_2D, 1, &m_RendererID);
        glTextureStorage2D(m_RendererID, 1, m_InternalFormat, m_Width, m_Height);

        glTextureParameteri(m_RendererID, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTextureParameteri(m_RendererID, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        glTextureParameteri(m_RendererID, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTextureParameteri(m_RendererID, GL_TEXTURE_WRAP_T, GL_REPEAT);
    }

    Hazel::OpenGLTexture2D::OpenGLTexture2D(const std::filesystem::path& filepath)
        : m_Path(filepath)
    {
        int32_t width, height, channels;
        stbi_set_flip_vertically_on_load(1);
        const std::string pathStr = filepath.string();
        RawPtr<stbi_uc> data = stbi_load(pathStr.c_str(), &width, &height, &channels, 0);
        HZ_CORE_ASSERT(data, "Failed to load image with given filepath: " + pathStr + ".");
        m_Width = width;
        m_Height = height;

        m_InternalFormat = GL_NONE;
        m_DataFormat = GL_NONE;
        if (channels == 4)
        {
            m_InternalFormat = GL_RGBA8;
            m_DataFormat = GL_RGBA;
        }
        else if (channels == 3)
        {
            m_InternalFormat = GL_RGB8;
            m_DataFormat = GL_RGB;
        }
        HZ_CORE_ASSERT(m_InternalFormat != GL_NONE && m_DataFormat != GL_NONE,
            "Format not supported!"
        );

        glCreateTextures(GL_TEXTURE_2D, 1, &m_RendererID);
        glTextureStorage2D(m_RendererID, 1, m_InternalFormat, m_Width, m_Height);

        glTextureParameteri(m_RendererID, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTextureParameteri(m_RendererID, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        glTextureParameteri(m_RendererID, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTextureParameteri(m_RendererID, GL_TEXTURE_WRAP_T, GL_REPEAT);

        glTextureSubImage2D(m_RendererID, 0, 0, 0, m_Width, m_Height, m_DataFormat, GL_UNSIGNED_BYTE, data);

        stbi_image_free(data);
    }

    void OpenGLTexture2D::SetData(RawPtr<void> data, uint32_t size)
    {
        HZ_CORE_ASSERT(([this, data, size]() -> bool {
            uint32_t bpp = m_DataFormat == GL_RGBA ? 4 : 3;
            return size == m_Width * m_Height * bpp;
            }()), "Data size does not match!");
        glTextureSubImage2D(m_RendererID, 0, 0, 0, m_Width, m_Height, m_DataFormat, GL_UNSIGNED_BYTE, data);
    }

    void OpenGLTexture2D::Bind(uint32_t slot) const
    {
        glBindTextureUnit(slot, m_RendererID);
    }
}