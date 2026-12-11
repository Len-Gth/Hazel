#pragma once

#include "Hazel/Core/Core.hpp"
#include "Hazel/Core/Layer.hpp"

#include <vector>

namespace Hazel
{
	class HAZEL_API LayerStack
	{
	public:
		// [NOTE]: Tried this implementation with unique_ptr for curiosity. Might have to change them to shared_ptr eventaully.
		using LayerPtr = Scope<Layer>;
		using LayersType = std::vector<LayerPtr>;
		using Iterator = LayersType::iterator;
		using ConstIterator = LayersType::const_iterator;

		template <typename Derived, typename... ArgsType>
		inline static constexpr auto MakeLayerPtr(ArgsType&&... args)
		{
			return MakeScope<Derived>(std::forward<ArgsType>(args)...);
		}

	public:
		LayerStack();
		~LayerStack();

		void PushLayer(LayerPtr layer);
		void PushOverlay(LayerPtr overlay);
		void PopLayer(LayerPtr& layer);
		void PopOverlay(LayerPtr& overlay);

		inline Iterator begin() { return m_Layers.begin(); }
		inline Iterator end() { return m_Layers.end(); }
		inline ConstIterator begin() const { return m_Layers.begin(); }
		inline ConstIterator end() const { return m_Layers.end(); }

	private:
		LayersType m_Layers{};
		int32_t m_LayerInsertIndex = 0;
	};
}

