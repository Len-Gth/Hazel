#pragma once

#include "Hazel/Core/Layer.hpp"
#include "Hazel/Events/ApplicationEvent.hpp"
#include "Hazel/Events/KeyEvent.hpp"
#include "Hazel/Events/MouseEvent.hpp"

namespace Hazel
{
	class HAZEL_API ImGuiLayer : public Layer
	{
	public:
		ImGuiLayer();
		~ImGuiLayer() override;

		void OnAttach() override;
		void OnDetach() override;
		void OnImGuiRender() override;

		void Begin();
		void End();

	private:
		float m_Time = 0.0f;
	};
}