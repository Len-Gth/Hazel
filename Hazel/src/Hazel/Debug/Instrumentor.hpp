#pragma once

#include "Hazel/Core/Core.hpp"
#include "Hazel/Core/Log.hpp"

#include <string>
#include <string_view>
#include <chrono>
#include <algorithm>
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <thread>

namespace Hazel
{
	using FloatingPointMicroseconds = std::chrono::duration<double, std::micro>; // [TODO]: see if this using leaks

	struct ProfileResult
	{
		std::string_view Name;
		FloatingPointMicroseconds Start;
		FloatingPointMicroseconds ElapsedTime;
		std::thread::id ThreadID;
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
		{ }

		static Instrumentor& Get()
		{
			static Instrumentor instance;
			return instance;
		}

		void BeginSession(std::string_view name, const std::filesystem::path& filepath = "result.json")
		{
			std::lock_guard lock(m_Mutex);
			if (m_CurrentSession)
			{
				// If there is already a current session, then close it before beginning new one.
				// Subsequent profiling output meant for the original session will end up in the
				// newly opened session instead.  That's better than having badly formatted
				// profiling output.
				if (Log::GetCoreLogger())
				{	// Edge case: BeginSession() might be before Log::Init()
					HZ_CORE_ERROR("Instrumentor::BeginSession('{0}') when session '{1}' already open.", name, m_CurrentSession->Name);
				}
				return;
			}
			m_OutputStream.open(filepath);
			if (m_OutputStream.is_open())
			{
				m_CurrentSession = MakeScope<InstrumentationSession>(name);
				WriteHeader();
			}
			else
			{
				if (Log::GetCoreLogger())
				{
					HZ_CORE_ERROR("Instrumentor could not open result file '{0}'", filepath.string());
				}
			}
		}

		void EndSession()
		{
			std::lock_guard lock(m_Mutex);
			InternalEndSession();
		}

		void WriteProfile(const ProfileResult& result)
		{
			std::stringstream json;

			std::string name(result.Name);
			std::replace(name.begin(), name.end(), '"', '\'');

			json << std::setprecision(3) << std::fixed
				<< ",{"
				<< "\"cat\":\"function\","
				<< "\"dur\":" << result.ElapsedTime.count() << ","
				<< "\"name\":\"" << name << "\","
				<< "\"ph\":\"X\","
				<< "\"pid\":0,"
				<< "\"tid\":" << result.ThreadID << ","
				<< "\"ts\":" << result.Start.count()
				<< "}";

			std::lock_guard lock(m_Mutex);
			if (m_CurrentSession)
			{
				m_OutputStream << json.str();
				m_OutputStream.flush();
			}
		}
	
	private:
		// Note: you must already own lock on m_Mutex before
		// calling InternalEndSession()
		void InternalEndSession() 
		{
			if (m_CurrentSession) 
			{
				WriteFooter();
				m_OutputStream.close();
				m_CurrentSession.reset();
			}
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

	private:
		std::mutex m_Mutex;
		Scope<InstrumentationSession> m_CurrentSession;
		std::ofstream m_OutputStream;
	};

	class InstrumentationTimer
	{
	public:
		InstrumentationTimer(std::string_view name)
			: m_Name(name)
			, m_StartTimepoint(std::chrono::steady_clock::now())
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
			auto endTimepoint = std::chrono::steady_clock::now();

			auto highResStart = FloatingPointMicroseconds{ m_StartTimepoint.time_since_epoch() };
			auto elapsedTime = std::chrono::time_point_cast<std::chrono::microseconds>(endTimepoint).time_since_epoch() -
				std::chrono::time_point_cast<std::chrono::microseconds>(m_StartTimepoint).time_since_epoch();

			Instrumentor::Get().WriteProfile({ m_Name, highResStart, elapsedTime, std::this_thread::get_id()});

			m_Stopped = true;
		}

	private:
		std::string_view m_Name;
		std::chrono::time_point<std::chrono::steady_clock> m_StartTimepoint;
		bool m_Stopped;
	};
}

#if HZ_PROFILE >= 1
	#define HZ_PROFILE_BEGIN_SESSION(name, filepath) ::Hazel::Instrumentor::Get().BeginSession(name, filepath)
	#define HZ_PROFILE_END_SESSION() ::Hazel::Instrumentor::Get().EndSession()
	#define HZ_PROFILE_SCOPE(name) ::Hazel::InstrumentationTimer HZ_CONCAT(timer, __LINE__)(name)
	#define HZ_PROFILE_FUNCTION() HZ_PROFILE_SCOPE(HZ_FUNC_SIG)
#else
	#define HZ_PROFILE_BEGIN_SESSION(name, filepath) 
	#define HZ_PROFILE_END_SESSION() 
	#define HZ_PROFILE_SCOPE(name) 
	#define HZ_PROFILE_FUNCTION() 
#endif //  HZ_PROFILE