#pragma once

#include "Hazel/Core/Core.hpp"
#include "Hazel/Renderer/OrtographicCamera.hpp"
#include "Hazel/Renderer/Texture.hpp"

namespace Hazel
{
	class Renderer2D
	{
	public:
		Renderer2D() = delete;

		static void Init();
		static void Shutdown();

		static void BeginScene(const OrthographicCamera& camera);
		static void EndScene();


		struct DrawQuad_Struct
		{
			const glm::vec3& position = { 0.0f, 0.0f, 0.0f };
			const glm::vec2& size = {1.0f, 1.0f};
			float rotation = 0.0f;
			const glm::vec4& color = glm::vec4(1.0f);
			Ref<Texture2D> texture = nullptr;
			float texTilingFactor = 1.0f;
		};
		static void DrawQuad(const DrawQuad_Struct& values);
	};
}