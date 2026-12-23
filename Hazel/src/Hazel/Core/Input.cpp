#include "hzpch.hpp"
#include "Hazel/Core/Input.hpp"

#ifdef HZ_PLATFORM_WINDOWS
#include "Platform/Windows/WindowsInput.hpp"
#endif // HZ_PLATFORM_WINDOWS


namespace Hazel
{
	Scope<Input> Input::s_Instance = Input::Create();

	Scope<Input> Input::Create()
	{
	#ifdef HZ_PLATFORM_WINDOWS
		return MakeScope<WindowsInput>();
	#else
		HZ_CORE_ASSERT(false, "Unknown Platform!");
		return nullptr;
	#endif
	}
}