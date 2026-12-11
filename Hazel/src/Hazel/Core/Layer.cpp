#include "hzpch.hpp"
#include "Layer.hpp"

namespace Hazel
{
	Layer::Layer(const std::string& name) 
		: m_DebugName(name) 
	{ }

	Layer::~Layer() = default;
}