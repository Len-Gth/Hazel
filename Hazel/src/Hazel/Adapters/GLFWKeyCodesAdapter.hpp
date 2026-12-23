#pragma once

#include "Hazel/Core/KeyCodes.hpp"
#include "Hazel/Core/MouseCodes.hpp"

#include <GLFW/glfw3.h>

namespace Hazel
{
	using GLFWKey = int;

	inline static constexpr GLFWKey ToGLFWKeyCode(KeyCode keycode)
	{
		return static_cast<GLFWKey>(keycode);
	}

	inline static constexpr KeyCode FromGLFWKeycode(GLFWKey keycode)
	{
		return static_cast<KeyCode>(keycode);
	}

	inline static constexpr GLFWKey ToGLFWMouseCode(MouseCode button)
	{
		return static_cast<GLFWKey>(button);
	}

	inline static constexpr MouseCode FromGLFWMouseCode(GLFWKey button)
	{
		return static_cast<MouseCode>(button);
	}
}