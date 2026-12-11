#pragma once

#include "Hazel/Core/Core.hpp"
#include "Hazel/Core/Timestep.hpp"
#include "Hazel/Events/Event.hpp"

namespace Hazel
{
	class HAZEL_API Layer
	{
	public:
		Layer(const std::string& name = "Layer");
		virtual ~Layer();

		inline virtual void OnAttach() {}
		inline virtual void OnDetach() {}
		inline virtual void OnUpdate(Timestep timestep) {}
		inline virtual void OnImGuiRender() {}
		inline virtual void OnEvent(Event& e) {}

		inline const std::string& GetName() const { return m_DebugName; }

	protected:
		std::string m_DebugName;
	};
}