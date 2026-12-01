#pragma once

#include "Hazel/Core.h"
#include "Layer.h"

#include <vector>

namespace Hazel
{
	class HAZEL_API LayerStack
	{
	public:
		using layers_type = std::vector<Layer*>;
		using iterator = layers_type::iterator;
		using const_iterator = layers_type::const_iterator;

	public:
		LayerStack();
		~LayerStack();

		void PushLayer(Layer* layer);
		void PushOverlay(Layer* overlay);
		void PopLayer(Layer* layer);
		void PopOverlay(Layer* overlay);

		inline iterator begin() { return m_Layers.begin(); }
		inline iterator end() { return m_Layers.end(); }
		inline const_iterator begin() const { return m_Layers.begin(); }
		inline const_iterator end() const { return m_Layers.end(); }

	private:
		layers_type m_Layers{};
		int32_t m_LayerInsertIndex = 0;
	};
}

