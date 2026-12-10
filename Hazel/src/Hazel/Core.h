#pragma once

#include <memory>

#ifdef HZ_PLATFORM_WINDOWS
	#if HZ_DYNAMIC_LINK
		#ifdef HZ_BUILD_DLL
			#define HAZEL_API __declspec(dllexport)
		#else
			#define HAZEL_API __declspec(dllimport)
		#endif // HZ_BUILD_DLL
	#else
		#define HAZEL_API
	#endif
#else
	#error Hazel only supports Windows!
#endif // HZ_PLATFORM_WINDOWS

#ifdef HZ_DEBUG
	#define HZ_ENABLE_ASSERT
#endif // HZ_DEBUG


#ifdef HZ_ENABLE_ASSERT
	#define	HZ_ASSERT(x, ...) \
	do{\
		if(!(x))\
		{\
			HZ_ERROR("Assertion failed: {0}" __VA_OPT__(,) __VA_ARGS__); \
			__debugbreak(); \
		}\
	}while(false)
	#define	HZ_CORE_ASSERT(x, ...) \
	do{\
		if(!(x))\
		{\
			HZ_CORE_ERROR("Assertion failed: {0}" __VA_OPT__(,) __VA_ARGS__);\
			__debugbreak();\
		}\
	}while(false)
#else
	#define HZ_ASSERT(x, ...) 
	#define HZ_CORE_ASSERT(x, ...)
#endif // HZ_ENABLE_ASSERT

#define HZ_BIND_EVENT_FN(func) [this](auto& event) { \
    return this->func(event); \
}

#define BIT(x) (1 << x)

namespace Hazel
{
	template <typename T>
	using Scope = std::unique_ptr<T>;

	template <typename T>
	using Ref = std::shared_ptr<T>;

	template <typename T>
	using RawPtr = T*;

	template <typename T>
	using RawArrRef = T*;

	template <typename T, typename... ArgsType>
	[[nodiscard]] auto MakeScope(ArgsType&&... args)
	{
		return std::make_unique<T>(std::forward<ArgsType>(args)...);
	}

	template <typename T, typename... ArgsType>
	[[nodiscard]] auto MakeRef(ArgsType&&... args)
	{
		return std::make_shared<T>(std::forward<ArgsType>(args)...);
	}

	template <typename T, typename... ArgsType>
	[[nodiscard]] auto MakeRawPtr(ArgsType&& ... args)
	{
		return new T(std::forward<ArgsType>(args)...);
	}
}