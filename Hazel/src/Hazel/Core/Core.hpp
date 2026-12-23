#pragma once
#include "Hazel/Core/CoreConfig.hpp"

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

#if HZ_ENABLE_ASSERT == 1
	#ifdef HZ_DEBUG
		#undef HZ_ENABLE_ASSERT
		#define HZ_ENABLE_ASSERT 1
	#else
		#undef HZ_ENABLE_ASSERT
		#define HZ_ENABLE_ASSERT 0
	#endif // HZ_DEBUG
#endif


#if HZ_ENABLE_ASSERT >= 1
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

	#if HZ_ENABLE_HEAVY_ASSERT >= 1
		#define	HZ_HEAVY_ASSERT(x, ...) \
			do{\
				if(not (x))\
				{\
					HZ_ERROR("Assertion failed: {0}" __VA_OPT__(,) __VA_ARGS__); \
					__debugbreak(); \
				}\
			}while(false)
		#define	HZ_HEAVY_CORE_ASSERT(x, ...) \
			do{\
				if(not (x))\
				{\
					HZ_CORE_ERROR("Assertion failed: {0}" __VA_OPT__(,) __VA_ARGS__);\
					__debugbreak();\
				}\
			}while(false)
	#else
		#define	HZ_HEAVY_ASSERT(x, ...)
		#define	HZ_HEAVY_CORE_ASSERT(x, ...)
	#endif
#else
	#define HZ_ASSERT(x, ...) 
	#define HZ_CORE_ASSERT(x, ...)
	#define	HZ_HEAVY_ASSERT(x, ...)
	#define	HZ_HEAVY_CORE_ASSERT(x, ...)
#endif // HZ_ENABLE_ASSERT

// Resolve which function signature macro will be used. Note that this only
// is resolved when the (pre)compiler starts, so the syntax highlighting
// could mark the wrong one in your editor!
#if defined(__GNUC__) || (defined(__MWERKS__) && (__MWERKS__ >= 0x3000)) || (defined(__ICC) && (__ICC >= 600)) || defined(__ghs__)
	#define HZ_FUNC_SIG __PRETTY_FUNCTION__
#elif defined(__DMC__) && (__DMC__ >= 0x810)
	#define HZ_FUNC_SIG __PRETTY_FUNCTION__
#elif defined(__FUNCSIG__)
	#define HZ_FUNC_SIG __FUNCSIG__
#elif (defined(__INTEL_COMPILER) && (__INTEL_COMPILER >= 600)) || (defined(__IBMCPP__) && (__IBMCPP__ >= 500))
	#define HZ_FUNC_SIG __FUNCTION__
#elif defined(__BORLANDC__) && (__BORLANDC__ >= 0x550)
	#define HZ_FUNC_SIG __FUNC__
#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901)
	#define HZ_FUNC_SIG __func__
#elif defined(__cplusplus) && (__cplusplus >= 201103)
	#define HZ_FUNC_SIG __func__
#else
	#define HZ_FUNC_SIG "HZ_FUNC_SIG unknown!"
#endif

#define HZ_BIND_EVENT_FN(func) [this](auto& event) { \
    return this->func(event); \
}

#define HZ_CONCAT_IMPL(a, b) a##b
#define HZ_CONCAT(a, b) HZ_CONCAT_IMPL(a, b)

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
	using RawArrPtr = T*;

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

	template <typename T, bool = std::is_class_v<std::remove_cvref_t<T>>>
	struct Required;

	template <typename T>
	struct Required<T, true> : T
	{
		Required() = delete;

		template <typename... Args>
			requires std::constructible_from<T, Args...>
		Required(Args&&... args)
			: T(std::forward<Args>(args)...)
		{
		}
	};

	template <typename T>
	struct Required<T, false>
	{
		T Value;

		Required() = delete;

		template <typename... Args>
			requires std::constructible_from<T, Args...>
		Required(Args&&... args)
			: Value(std::forward<Args>(args)...)
		{
		}

		T Get() { return Value; }
		
		[[deprecated("Warning for possibly unwanted implicit conversion")]] 
		operator T () { return Value; } // [WARN]: Implicit conversion
	};
}