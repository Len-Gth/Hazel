#pragma once

#include "Hazel/Core/Core.hpp"

namespace Hazel
{
	class Timestep
	{
	public:
		explicit Timestep(float time = 0.0f)
			: m_Time(time)
		{ }

		operator float() const { return m_Time; }

		float GetSeconds() const { return m_Time; }
		float GetMilliseconds() const { return m_Time * 1'000; }

	private:
		float m_Time;
	};
}