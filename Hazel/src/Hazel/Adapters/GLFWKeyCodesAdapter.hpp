#pragma once

#include "Hazel/Core/KeyCodes.hpp"
#include "Hazel/Core/MouseButtonCodes.hpp"

#include <GLFW/glfw3.h>

namespace Hazel
{
	using GLFWKey = int;

	inline static constexpr GLFWKey ToGLFWKeycode(KeyCodeType keycode)
	{
		return keycode;
	}

	inline static constexpr KeyCodeType FromGLFWKeycode(GLFWKey keycode)
	{
		return static_cast<KeyCodeType>(keycode);
	}

	inline static constexpr GLFWKey ToGLFWMBCode(MouseButtonCodeType button)
	{
		return button;
	}

	inline static constexpr MouseButtonCodeType FromGLFWMBCode(GLFWKey button)
	{
		return static_cast<MouseButtonCodeType>(button);
	}
}