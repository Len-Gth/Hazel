#pragma once

#include "Hazel/Core/Core.hpp"
#include "Hazel/Renderer/ShaderDataType.hpp"

#include <string>
#include <glm/glm.hpp>

namespace Hazel
{
	class HAZEL_API Shader
	{
	public:
		inline virtual ~Shader() = default;

		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;

		virtual const std::string& GetName() const = 0;

		template <ShaderDataType SDType>
		void UploadUniform(const std::string& name, const ShaderDataType_Type<SDType>& value)
		{
			if constexpr (SDType == ShaderDataType::Int) return UploadUniformInt1_Impl(name, value);
			else if constexpr (SDType == ShaderDataType::Float) return UploadUniformFloat1_Impl(name, value);
			else if constexpr (SDType == ShaderDataType::Float2) return UploadUniformFloat2_Impl(name, value);
			else if constexpr (SDType == ShaderDataType::Float3) return UploadUniformFloat3_Impl(name, value);
			else if constexpr (SDType == ShaderDataType::Float4) return UploadUniformFloat4_Impl(name, value);
			else if constexpr (SDType == ShaderDataType::Mat3) return UploadUniformMat3_Impl(name, value);
			else if constexpr (SDType == ShaderDataType::Mat4) return UploadUniformMat4_Impl(name, value);
			else static_assert(false, "UploadUniform does not implement this ShaderDataType!");
		}

	private:
		virtual void UploadUniformInt1_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Int>& value) = 0;
		virtual void UploadUniformFloat1_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Float>& value) = 0;
		virtual void UploadUniformFloat2_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Float2>& value) = 0;
		virtual void UploadUniformFloat3_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Float3>& value) = 0;
		virtual void UploadUniformFloat4_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Float4>& value) = 0;
		virtual void UploadUniformMat3_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Mat3>& value) = 0;
		virtual void UploadUniformMat4_Impl(const std::string& name, const ShaderDataType_Type<ShaderDataType::Mat4>& value) = 0;
	};
}