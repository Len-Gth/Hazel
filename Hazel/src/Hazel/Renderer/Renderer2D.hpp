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
			const Required<glm::vec3>& Position;
			const Required<glm::vec2>& Size;
			float Rotation = 0.0f; // [NOTE]: in degrees (from 0.0f to 360.0f)
			const glm::vec4& Color = s_DefColor;
			Ref<Texture2D> Texture = nullptr;
			float TexTilingFactor = 1.0f;

		private:
			inline static constexpr glm::vec4 s_DefColor = glm::vec4(1.0f);
		};
		static void DrawQuad(const DrawQuad_Struct& args);
	};
}