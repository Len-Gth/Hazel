#pragma once

#include "Hazel/Core.h"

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

		virtual void UploadUniformMat4(const std::string& name, const glm::mat4& matrix) = 0;
	};
}