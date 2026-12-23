#include <Hazel.hpp>
#include <Hazel/Core/EntryPoint.hpp>

#include "ExampleLayer.hpp" // [TEMP]:
#include "Sandbox2D.hpp"

class Sandbox : public Hazel::Application 
{
public:
	Sandbox() 
	{
		Hazel::Renderer::SetAPI(Hazel::API::OpenGL);
		//PushLayer(Hazel::LayerStack::MakeLayer<ExampleLayer>());
		PushLayer(Hazel::LayerStack::MakeLayer<Sandbox2D>());
	}

	~Sandbox() = default;
};

Hazel::RawPtr<Hazel::Application> Hazel::CreateApplication() 
{
	return Hazel::MakeRawPtr<Sandbox>();
}