#pragma once

#include "Hazel/Core/Input.hpp"

namespace Hazel
{
	class WindowsInput : public Input
	{
	protected:
		virtual bool IsKeyPressed_Impl(KeyCode keycode) override;

		virtual bool IsMouseButtonPressed_Impl(MouseCode button) override;
		virtual std::pair<float, float> GetMousePos_Impl() override;
		virtual float GetMouseX_Impl() override;
		virtual float GetMouseY_Impl() override;
	};
}