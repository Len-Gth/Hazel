#pragma once

#include "Hazel/Renderer/Shader.hpp"
#include "Hazel/Renderer/Buffer.hpp"

#include <glad/glad.h>

namespace Hazel
{
	class OpenGLShader : public Shader
	{
	public:
		OpenGLShader(const std::string& name, const std::string& vertexSrc, const std::string& fragmentSrc);
		OpenGLShader(const std::string& name, const std::filesystem::path& filepath);
		~OpenGLShader() override;
		OpenGLShader(const OpenGLShader&) = delete;
		OpenGLShader(OpenGLShader&& other) noexcept;
		OpenGLShader& operator=(const OpenGLShader&) = delete;
		OpenGLShader& operator=(OpenGLShader&& other) noexcept;
		friend void swap(OpenGLShader& a, OpenGLShader& b) noexcept;

		void Bind() const override;
		void Unbind() const override;

		const std::string& GetName() const override;

	private:
		void UploadUniformInt1_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Int>& value) override;
		void UploadUniformFloat1_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Float>& value) override;
		void UploadUniformFloat2_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Float2>& value) override;
		void UploadUniformFloat3_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Float3>& value) override;
		void UploadUniformFloat4_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Float4>& value) override;
		void UploadUniformMat3_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Mat3>& value) override;
		void UploadUniformMat4_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Mat4>& value) override;
	private:
		void Compile(const std::unordered_map<GLenum, std::string_view>& shaderSources);
	private:
		uint32_t m_RendererID = 0;
		std::string m_Name;
	};
}