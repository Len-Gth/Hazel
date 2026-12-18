#include "hzpch.hpp"
#include "OpenGLShader.hpp"

#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>

namespace Hazel
{
	static GLenum FromStringView(std::string_view type)
	{
		if (type == "vertex")
			return GL_VERTEX_SHADER;
		if (type == "fragment" || type == "pixel")
			return GL_FRAGMENT_SHADER;

		HZ_CORE_ASSERT(false, "Unknown shader type!");
		return 0;
	}

	static std::string ReadFile(const std::filesystem::path& filepath)
	{
		HZ_PROFILE_FUNCTION();

		std::ifstream in(filepath, std::ios::binary);
		if (not in)
		{
			HZ_CORE_ERROR("Coult not open file \"{0}\"", filepath.generic_string());
			return {};
		}

		in.seekg(0, std::ios::end);
		const std::streamsize size = in.tellg();
		if (size < 0)
		{
			HZ_CORE_ERROR("Could not determine size of file \"{0}\"", filepath.generic_string());
			return {};
		}

		std::string result(static_cast<size_t>(size), '\0');
		in.seekg(0, std::ios::beg);
		if (not in.read(result.data(), size))
		{
			HZ_CORE_ERROR("Could not read from file \"{0}\"", filepath.generic_string());
			return {};
		}
		return result;
	}

	static std::unordered_map<GLenum, std::string_view> Preprocess(const std::string& source)
	{
		HZ_PROFILE_FUNCTION();

		static const std::regex r(
			"#type (.*)(?:\\n|\\r)((?:(?!#type )(?:.|\\n|\\r))*)"
		);

		std::unordered_map<GLenum, std::string_view> shaderSources;
		std::string_view sourceView = source;
		size_t lineOffset = 1;

		while (not sourceView.empty())
		{
			std::match_results<std::string_view::const_iterator> match;

			if (not std::regex_search(sourceView.begin(), sourceView.end(), match, r))
			{
				size_t line = lineOffset + std::count(sourceView.begin(), sourceView.end(), '\n');

				HZ_CORE_ASSERT(false, "Invalid shader at line" + std::to_string(line) + ".");
				break;
			}

			std::string_view shaderType = sourceView.substr(
				match.position(1), match.length(1)
			);

			std::string_view shaderSource = sourceView.substr(
				match.position(2), match.length(2)
			);

			shaderSources[FromStringView(shaderType)] = shaderSource;

			// Update line offset before advancing
			lineOffset += std::count(
				sourceView.begin(),
				sourceView.begin() + match.position() + match.length(),
				'\n'
			);

			sourceView.remove_prefix(match.position() + match.length());
		}

		return shaderSources;
	}
}

namespace Hazel
{
	Hazel::OpenGLShader::OpenGLShader(const std::string& name, const std::string& vertexSrc, const std::string& fragmentSrc)
		: m_Name(name)
	{
		HZ_PROFILE_FUNCTION();

		std::unordered_map<GLenum, std::string_view> shaderSources;
		shaderSources[GL_VERTEX_SHADER] = vertexSrc;
		shaderSources[GL_FRAGMENT_SHADER] = fragmentSrc;
		Compile(shaderSources);
	}

	Hazel::OpenGLShader::OpenGLShader(const std::string& name, const std::filesystem::path& filepath)
		: m_Name(name)
	{
		HZ_PROFILE_FUNCTION();

		std::string source = ReadFile(filepath);
		Compile(Preprocess(source));
	}

	OpenGLShader::~OpenGLShader()
	{
		HZ_PROFILE_FUNCTION();

		glDeleteProgram(m_RendererID);
	}

	OpenGLShader::OpenGLShader(OpenGLShader&& other) noexcept
	{
		swap(*this, other);
	}

	OpenGLShader& OpenGLShader::operator=(OpenGLShader&& other) noexcept
	{
		if (this != &other)
		{
			OpenGLShader tmp(std::move(other));
			swap(*this, tmp);
		}
		return *this;
	}

	void OpenGLShader::Bind() const
	{
		HZ_PROFILE_FUNCTION();

		glUseProgram(m_RendererID);
	}

	void OpenGLShader::Unbind() const
	{
		HZ_PROFILE_FUNCTION();

		glUseProgram(0);
	}

	const std::string& OpenGLShader::GetName() const
	{
		return m_Name;
	}

	void OpenGLShader::UploadUniformInt1_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Int>& value)
	{
		GLint location = glGetUniformLocation(m_RendererID, name.c_str());
		glUniform1i(location, value);
	}

	void OpenGLShader::UploadUniformFloat1_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Float>& value)
	{
		GLint location = glGetUniformLocation(m_RendererID, name.c_str());
		glUniform1f(location, value);
	}

	void OpenGLShader::UploadUniformFloat2_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Float2>& value)
	{
		GLint location = glGetUniformLocation(m_RendererID, name.c_str());
		glUniform2f(location, value.x, value.y);
	}

	void OpenGLShader::UploadUniformFloat3_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Float3>& value)
	{
		GLint location = glGetUniformLocation(m_RendererID, name.c_str());
		glUniform3f(location, value.x, value.y, value.z);
	}

	void OpenGLShader::UploadUniformFloat4_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Float4>& value)
	{
		GLint location = glGetUniformLocation(m_RendererID, name.c_str());
		glUniform4f(location, value.x, value.y, value.z, value.w);
	}

	void OpenGLShader::UploadUniformMat3_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Mat3>& value)
	{
		GLint location = glGetUniformLocation(m_RendererID, name.c_str());
		glUniformMatrix3fv(location, 1, GL_FALSE, glm::value_ptr(value));
	}

	void OpenGLShader::UploadUniformMat4_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Mat4>& value)
	{
		GLint location = glGetUniformLocation(m_RendererID, name.c_str());
		glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
	}

	void Hazel::OpenGLShader::Compile(const std::unordered_map<GLenum, std::string_view>& shaderSources)
	{
		HZ_PROFILE_FUNCTION();

		GLuint program = glCreateProgram();
		std::vector<GLuint> glShaderIDs;
		glShaderIDs.reserve(shaderSources.size());
		for (auto [type, source] : shaderSources)
		{
			GLuint shader = glCreateShader(type);

			RawArrPtr<const GLchar> sourceCStr = source.data();
			GLint sourceLength = static_cast<GLint>(source.size());

			glShaderSource(shader, 1, &sourceCStr, &sourceLength);

			glCompileShader(shader);

			GLint isCompiled = 0;
			glGetShaderiv(shader, GL_COMPILE_STATUS, &isCompiled);
			if (isCompiled == GL_FALSE)
			{
				GLint maxLength = 0;
				glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &maxLength);

				std::vector<GLchar> infoLog(maxLength);
				glGetShaderInfoLog(shader, maxLength, &maxLength, &infoLog[0]);

				glDeleteShader(0);

				HZ_CORE_ERROR("{0}", infoLog.data());
				HZ_CORE_ASSERT(false, "Shader compilation failure!");
				break;
			}

			glAttachShader(program, shader);
			glShaderIDs.push_back(shader);
		}

		m_RendererID = program;
		glLinkProgram(program);

		GLint isLinked = 0;
		glGetProgramiv(program, GL_LINK_STATUS, static_cast<RawPtr<int>>(&isLinked));
		if (isLinked == GL_FALSE)
		{
			GLint maxLength = 0;
			glGetProgramiv(program, GL_INFO_LOG_LENGTH, &maxLength);

			std::vector<GLchar> infoLog(maxLength);
			glGetProgramInfoLog(program, maxLength, &maxLength, &infoLog[0]);

			glDeleteProgram(program);
			for (auto id : glShaderIDs)
				glDeleteShader(id);

			HZ_CORE_ERROR("{0}", infoLog.data());
			HZ_CORE_ASSERT(false, "Shader link failure!");
			return;
		}
		
		for (auto id : glShaderIDs)
		{
			glDeleteShader(id);
		}
	}

	void swap(OpenGLShader& a, OpenGLShader& b) noexcept
	{
		using std::swap;
		swap(a.m_RendererID, b.m_RendererID);
	}
}