#include "hzpch.hpp"
#include "LayerStack.hpp"

namespace Hazel
{
	LayerStack::LayerStack() = default;

	LayerStack::~LayerStack()
	{
		for (auto& layer : m_Layers)
		{
			layer->OnDetach();
			layer.reset();
		}
	}

	void LayerStack::PushLayer(LayerPtr layer)
	{
		auto it = m_Layers.emplace(m_Layers.begin() + m_LayerInsertIndex, std::move(layer));
		m_LayerInsertIndex++;
		(*it)->OnAttach();
	}

	void LayerStack::PushOverlay(LayerPtr overlay)
	{
		m_Layers.emplace_back(std::move(overlay));
		m_Layers.back()->OnAttach();
	}

	void LayerStack::PopLayer(LayerPtr& layer)
	{
		auto it = std::find(m_Layers.begin(), m_Layers.begin() + m_LayerInsertIndex, layer);
		if (it != m_Layers.begin() + m_LayerInsertIndex)
		{
			(*it)->OnDetach();
			m_Layers.erase(it); 
			m_LayerInsertIndex--;
		}
	}

	void LayerStack::PopOverlay(LayerPtr& overlay)
	{
		auto it = std::find(m_Layers.begin() + m_LayerInsertIndex, m_Layers.end(), overlay);
		if (it != m_Layers.end())
		{
			(*it)->OnDetach();
			m_Layers.erase(it);
		}
	}
}