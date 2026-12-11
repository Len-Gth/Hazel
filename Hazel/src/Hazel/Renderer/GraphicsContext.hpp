#pragma once

#include "Hazel/Core/Core.hpp"

namespace Hazel
{
	class HAZEL_API GraphicsContext
	{
	public:
		inline GraphicsContext() = default;
		inline virtual ~GraphicsContext() = default;

		virtual void Init() = 0;
		virtual void SwapBuffers() = 0;
	};
}