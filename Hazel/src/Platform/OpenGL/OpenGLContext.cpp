#include "hzpch.hpp"
#include "OpenGLContext.hpp"

#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <GL/GL.h>

namespace Hazel
{
	OpenGLContext::OpenGLContext(RawPtr<GLFWwindow> windowHandle)
		: m_WindowHandle(windowHandle)
	{
		HZ_CORE_ASSERT(windowHandle, "Window handle is null!");
	}

	void OpenGLContext::Init()
	{
		HZ_PROFILE_FUNCTION();

		glfwMakeContextCurrent(m_WindowHandle);
		int status = gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress));
		HZ_CORE_ASSERT(status, "Failed to initialize Glad!");

		{
			const auto vendor = reinterpret_cast<RawArrPtr<const char>>(glGetString(GL_VENDOR));
			const auto renderer = reinterpret_cast<RawArrPtr<const char>>(glGetString(GL_RENDERER));
			const auto version = reinterpret_cast<RawArrPtr<const char>>(glGetString(GL_VERSION));

			HZ_CORE_INFO("OpenGL Info:\n"
				"\tVendor:   {0}\n"
				"\tRenderer: {1}\n"
				"\tVersion:  {2}",
				vendor, renderer, version);

			HZ_CORE_ASSERT([]() -> bool
				{
					int versionMajor{};
					int versionMinor{};
					glGetIntegerv(GL_MAJOR_VERSION, &versionMajor);
					glGetIntegerv(GL_MINOR_VERSION, &versionMinor);

					return versionMajor > 4 || (versionMajor == 4 && versionMinor >= 5);
				}(),
				"Hazel requires at least OpenGL version 4.5");
		}
	}

	void OpenGLContext::SwapBuffers()
	{
		HZ_PROFILE_FUNCTION();

		glfwSwapBuffers(m_WindowHandle);
	}
}