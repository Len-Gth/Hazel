#pragma once

#include <string_view>
#include <chrono>
#include <cassert>

struct ProfileResult
{
	std::string_view Name;
	float Time;
};

template <typename Fn>
requires std::invocable<Fn, ProfileResult>
class Timer
{
public:
	Timer(std::string_view name, Fn&& func)
		: m_Name(name)
		, m_Func(func)	
		, m_StartTimepoint(std::chrono::high_resolution_clock::now())
		, m_Stopped(false)
	{ }

	~Timer()
	{
		if (not m_Stopped)
			Stop();
	}

	decltype(auto) Stop()
	{
		assert(not m_Stopped && "Timer::Stop() called twice");

		auto endTimepoint = std::chrono::high_resolution_clock::now();

		long long start	 = std::chrono::time_point_cast<std::chrono::microseconds>(m_StartTimepoint).time_since_epoch().count();
		long long end	 = std::chrono::time_point_cast<std::chrono::microseconds>(endTimepoint).time_since_epoch().count();

		m_Stopped = true;

		float duration = (end - start) * 0.001f;
		return std::invoke(m_Func, ProfileResult{ m_Name, duration });
	}

private:
	std::string_view m_Name;
	Fn m_Func;
	std::chrono::time_point<std::chrono::steady_clock> m_StartTimepoint;
	bool m_Stopped;
};

#define PROFILE_SCOPE(name) Timer timer##__LINE__(name, [&](ProfileResult profileresult){\
	m_ProfileResults.push_back(profileresult);\
	})