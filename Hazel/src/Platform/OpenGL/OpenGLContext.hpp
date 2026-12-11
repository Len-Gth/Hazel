#pragma once

#include "Hazel/Renderer/GraphicsContext.hpp"

struct GLFWwindow;

namespace Hazel
{
	class OpenGLContext : public GraphicsContext
	{
	public:
		OpenGLContext(RawPtr<GLFWwindow> windowHandle);
		~OpenGLContext() override = default;

		void Init() override;
		void SwapBuffers() override;
	private:
		RawPtr<GLFWwindow> m_WindowHandle;
	};
}