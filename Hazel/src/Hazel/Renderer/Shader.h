#pragma once

#include "Hazel/Core.h"

#include <string>

namespace Hazel
{
	class HAZEL_API Shader
	{
	public:
		inline virtual ~Shader() = default;

		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;
	};
}