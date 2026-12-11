#pragma once

#include <memory>

// Platform detection using predefined macros
#ifdef _WIN32
	#ifdef _WIN64
		#define HZ_PLATFORM_WINDOWS
	#else
		#error "x86 builds are not supported!"
	#endif 
#elif defined(__APPLE__) || defined(__MACH__)
	#include <TargetConditionals.h>
	/* TARGET_OS_MAC exists on all the platforms
		 * so we must check all of them (in this order)
		 * to ensure that we're running on MAC
		 * and not some other Apple platform */
	#if TARGET_IPHONE_SIMULATOR == 1
		#error "IOS simulator is not supported!"
	#elif TARGET_OS_IPHONE == 1
		#define HZ_PLATFORM_IOS
		#error "IOS is not supported!"
	#elif TARGET_OS_MAC == 1
		#define HZ_PLATFORM_MACOS
		#error "MacOS is not supported!"
	#else
		#error "Unknown Apple platform!"
	#endif 
/* We also have to check __ANDROID__ before __linux__
* since android is based on the linux kernel
* it has __linux__ defined */
#elif defined(__ANDROID__)
	#define HZ_PLATFORM_ANDROID
	#error "Android is not supported!"
#elif defined(__linux__)
	#define HZ_PLATFORM_LINUX
	#error "Linux is not supported!"
#else
	/* Unknown compiler/platform */
	#error "Unknown platform!"
#endif 

// DLL SUPPORT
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
#endif // HZ_PLATFORM_WINDOWS

#ifdef HZ_DEBUG
	#define HZ_ENABLE_ASSERT
#endif // HZ_DEBUG


#ifdef HZ_ENABLE_ASSERT
	#define	HZ_ASSERT(x, ...) \
	do{\
		if(not (x))\
		{\
			HZ_ERROR("Assertion failed: {0}" __VA_OPT__(,) __VA_ARGS__); \
			__debugbreak(); \
		}\
	}while(false)
	#define	HZ_CORE_ASSERT(x, ...) \
	do{\
		if(not (x))\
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