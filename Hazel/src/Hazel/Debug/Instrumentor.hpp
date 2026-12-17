#pragma once

#include "Hazel/Core/Core.hpp"
#include "Hazel/Core/Log.hpp"

#include <string>
#include <string_view>
#include <chrono>
#include <algorithm>
#include <fstream>
#include <filesystem>

#include <thread>

namespace Hazel
{
	struct ProfileResult
	{
		std::string_view Name;
		long long Start, End;
		size_t ThreadID;
	};

	struct InstrumentationSession
	{
		std::string_view Name;
	};

	class Instrumentor
	{
	public:
		Instrumentor()
			: m_CurrentSession(nullptr)
			, m_ProfileCount(0)
		{ }

		void BeginSession(std::string_view name, const std::filesystem::path& filepath = "result.json")
		{
			m_OutputStream.open(filepath);
			WriteHeader();
			m_CurrentSession = MakeScope<InstrumentationSession>(name);
		}

		void EndSession()
		{
			WriteFooter();
			m_OutputStream.close();
			m_CurrentSession.reset();
			m_ProfileCount = 0;
		}

		void WriteProfile(const ProfileResult& result)
		{
			if (m_ProfileCount++ > 0)
				m_OutputStream << ",";

			std::string name(result.Name);
			std::replace(name.begin(), name.end(), '"', '\'');

			m_OutputStream << "{"
				<< "\"cat\":\"function\","
				<< "\"dur\":" << (result.End - result.Start) << ","
				<< "\"name\":\"" << name << "\","
				<< "\"ph\":\"X\","
				<< "\"pid\":0,"
				<< "\"tid\":" << result.ThreadID << ","
				<< "\"ts\":" << result.Start
				<< "}";

			m_OutputStream.flush();
		}

		void WriteHeader()
		{
			m_OutputStream << "{\"otherData\": {}, \"traceEvents\":[";
			m_OutputStream.flush();
		}

		void WriteFooter()
		{
			m_OutputStream << "]}";
			m_OutputStream.flush();
		}

		static Instrumentor& Get()
		{
			static Instrumentor instance;
			return instance;
		}

	private:
		Scope<InstrumentationSession> m_CurrentSession;
		std::ofstream m_OutputStream;
		int32_t m_ProfileCount;
	};

	class InstrumentationTimer
	{
	public:
		InstrumentationTimer(std::string_view name)
			: m_Name(name)
			, m_StartTimepoint(std::chrono::high_resolution_clock::now())
			, m_Stopped(false)
		{
		}

		~InstrumentationTimer()
		{
			if (not m_Stopped)
				Stop();
		}

		void Stop()
		{
			HZ_CORE_ASSERT(not m_Stopped, "Timer has already been stopped!");
			auto endTimepoint = std::chrono::high_resolution_clock::now();

			long long start = std::chrono::time_point_cast<std::chrono::microseconds>(m_StartTimepoint).time_since_epoch().count();
			long long end = std::chrono::time_point_cast<std::chrono::microseconds>(endTimepoint).time_since_epoch().count();

			size_t threadID = std::hash<std::thread::id>{}(std::this_thread::get_id());
			Instrumentor::Get().WriteProfile({ m_Name, start, end, threadID });

			m_Stopped = true;
		}

	private:
		std::string_view m_Name;
		std::chrono::time_point<std::chrono::high_resolution_clock> m_StartTimepoint;
		bool m_Stopped;
	};
}

#if HZ_PROFILE >= 1
	#define HZ_PROFILE_BEGIN_SESSION(name, filepath) ::Hazel::Instrumentor::Get().BeginSession(name, filepath)
	#define HZ_PROFILE_END_SESSION() ::Hazel::Instrumentor::Get().EndSession()
	#define HZ_PROFILE_SCOPE(name) ::Hazel::InstrumentationTimer HZ_CONCAT(timer, __LINE__)(name)
	#define HZ_PROFILE_FUNCTION() HZ_PROFILE_SCOPE(__FUNCSIG__)
#else
	#define HZ_PROFILE_BEGIN_SESSION(name, filepath) 
	#define HZ_PROFILE_END_SESSION() 
	#define HZ_PROFILE_SCOPE(name) 
	#define HZ_PROFILE_FUNCTION() 
#endif //  HZ_PROFILE