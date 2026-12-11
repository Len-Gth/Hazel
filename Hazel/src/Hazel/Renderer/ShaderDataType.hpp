#pragma once

#include "Hazel/Core/Core.hpp"
#include "Hazel/Core/Log.hpp"

#include <glm/glm.hpp> 

// [TODO]: complete various declaration to support every ShaderDataType value

namespace Hazel
{
	enum class ShaderDataType
	{
		None = 0,
		Float, Float2, Float3, Float4,
		Mat3, Mat4,
		Int, Int2, Int3, Int4,
		Bool
	};

	template <ShaderDataType SDType>
	struct ShaderDataType_Type_ { using type = void; };

	template<> struct ShaderDataType_Type_<ShaderDataType::Float> { using type = float; };
	template<> struct ShaderDataType_Type_<ShaderDataType::Float2> { using type = glm::vec2; };
	template<> struct ShaderDataType_Type_<ShaderDataType::Float3> { using type = glm::vec3; };
	template<> struct ShaderDataType_Type_<ShaderDataType::Float4> { using type = glm::vec4; };
	template<> struct ShaderDataType_Type_<ShaderDataType::Mat3> { using type = glm::mat3; };
	template<> struct ShaderDataType_Type_<ShaderDataType::Mat4> { using type = glm::mat4; };
	template<> struct ShaderDataType_Type_<ShaderDataType::Int> { using type = int; };
	template<> struct ShaderDataType_Type_<ShaderDataType::Int2> { using type = glm::ivec2; };
	template<> struct ShaderDataType_Type_<ShaderDataType::Int3> { using type = glm::ivec3; };
	template<> struct ShaderDataType_Type_<ShaderDataType::Int4> { using type = glm::ivec4; };

	template <ShaderDataType SDType>
	using ShaderDataType_Type = typename ShaderDataType_Type_<SDType>::type;

	inline static constexpr uint32_t ShaderDataTypeCount(ShaderDataType type)
	{
		switch (type)
		{
		case ShaderDataType::Float:		return 1;
		case ShaderDataType::Float2:	return 2;
		case ShaderDataType::Float3:	return 3;
		case ShaderDataType::Float4:	return 4;

		case ShaderDataType::Mat3:		return 3 * 3;
		case ShaderDataType::Mat4:		return 4 * 4;

		case ShaderDataType::Int:		return 1;
		case ShaderDataType::Int2:		return 2;
		case ShaderDataType::Int3:		return 3;
		case ShaderDataType::Int4:		return 4;

		case ShaderDataType::Bool:		return 1;
		}

		HZ_CORE_ASSERT(false, "Unknown ShaderDataType!");
		return 0;
	}

	inline static constexpr uint32_t ShaderDataTypeSize(ShaderDataType type)
	{
		switch (type)
		{
		case ShaderDataType::Float:
		case ShaderDataType::Float2:
		case ShaderDataType::Float3:
		case ShaderDataType::Float4:
			return sizeof(float) * ShaderDataTypeCount(type);

		case ShaderDataType::Mat3:
		case ShaderDataType::Mat4:
			return sizeof(float) * ShaderDataTypeCount(type);

		case ShaderDataType::Int:
		case ShaderDataType::Int2:
		case ShaderDataType::Int3:
		case ShaderDataType::Int4:
			return sizeof(int) * ShaderDataTypeCount(type);

		case ShaderDataType::Bool:
			return sizeof(bool) * ShaderDataTypeCount(type);
		}

		HZ_CORE_ASSERT(false, "Unknown ShaderDataType!");
		return 0;
	}
}