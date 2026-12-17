#pragma once

#include "Hazel/Core/Log.hpp"

#include <ios>
#include <iostream>
#include <memory>
#include <utility>
#include <algorithm>
#include <functional>
#include <concepts>
#include <cassert>
#include <filesystem>

#include <string>
#include <string_view>
#include <regex>
#include <sstream>
#include <vector>
#include <array>
#include <unordered_map>
#include <unordered_set>

#ifdef HZ_PLATFORM_WINDOWS
	#include <Windows.h>
#endif // HZ_PLATFORM_WINDOWS
