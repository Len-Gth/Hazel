#include "hzpch.hpp"
#include "WindowsInput.hpp"

#include "Hazel/Core/Application.hpp"

#include <GLFW/glfw3.h>

namespace Hazel
{
	Input* Input::s_Instance = new WindowsInput();

	bool WindowsInput::IsKeyPressed_Impl(int keycode)
	{
		auto window = static_cast<RawPtr<GLFWwindow>>(Application::Get().GetWindow().GetNativeWindow());
		auto state = glfwGetKey(window, keycode);
		return state == GLFW_PRESS || state == GLFW_REPEAT;
	}

	bool WindowsInput::IsMouseButtonPressed_Impl(int button)
	{
		auto window = static_cast<RawPtr<GLFWwindow>>(Application::Get().GetWindow().GetNativeWindow());
		auto state = glfwGetMouseButton(window, button);
		return state == GLFW_PRESS;
	}

	std::pair<float, float> WindowsInput::GetMousePos_Impl()
	{
		auto window = static_cast<RawPtr<GLFWwindow>>(Application::Get().GetWindow().GetNativeWindow());
		double xpos, ypos;
		glfwGetCursorPos(window, &xpos, &ypos);

		return { static_cast<float>(xpos), static_cast<float>(ypos) };
	}

	float WindowsInput::GetMouseX_Impl()
	{
		auto [x, y] = GetMousePos_Impl();
		return x;
	}

	float WindowsInput::GetMouseY_Impl()
	{
		auto [x, y] = GetMousePos_Impl();
		return y;
	}
}