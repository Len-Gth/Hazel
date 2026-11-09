#pragma once

#include "Hazel/KeyCodes.h"
#include "Hazel/MouseButtonCodes.h"

#include <GLFW/glfw3.h>

namespace Hazel
{
	using GLFWKey = int;

	inline constexpr GLFWKey ToGLFWKeycode(KeyCodeType keycode)
	{
		return keycode;
	}

	inline constexpr KeyCodeType FromGLFWKeycode(GLFWKey keycode)
	{
		return static_cast<KeyCodeType>(keycode);
	}

	inline constexpr GLFWKey ToGLFWMBCode(MouseButtonCodeType button)
	{
		return button;
	}

	inline constexpr MouseButtonCodeType FromGLFWMBCode(GLFWKey button)
	{
		return static_cast<MouseButtonCodeType>(button);
	}
}