#pragma once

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

#define BIND_EVENT_FN(func) [this](auto& event) { \
    return this->func(event); \
}

#define BIT(x) (1 << x)