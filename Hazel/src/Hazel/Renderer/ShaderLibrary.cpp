#include "hzpch.hpp"
#include "ShaderLibrary.hpp"

namespace Hazel
{
	void ShaderLibrary::Add(const std::string& name, const Ref<Shader>& shader)
	{
		HZ_CORE_ASSERT(not Exists(name), "Shader named \"" + name + "\" already exists!");
		HZ_CORE_ASSERT(shader, "Shader pointer is null!");
		m_Shaders[name] = shader;
	}

	void ShaderLibrary::Add(const Ref<Shader>& shader)
	{
		Add(shader->GetName(), shader);
	}

	Ref<Shader> ShaderLibrary::Load(const std::string& filepath)
	{
		auto shader = Ref<Shader>(Renderer::CreateShader(filepath));
		Add(shader);
		return shader;
	}

	Ref<Shader> ShaderLibrary::Load(const std::string& name, const std::string& filepath)
	{
		auto shader = Ref<Shader>(Renderer::CreateShader(filepath));
		Add(name, shader);
		return shader;
	}

	Ref<Shader> ShaderLibrary::Get(const std::string& name)
	{
		HZ_CORE_ASSERT(Exists(name), "Shader named \"" + name + "\" does not exists.");
		return m_Shaders[name];
	}

	bool ShaderLibrary::Exists(const std::string& name)
	{
		return m_Shaders.contains(name);
	}
}