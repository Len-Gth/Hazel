#pragma once

#ifdef HZ_PLATFORM_WINDOWS

extern Hazel::Application* Hazel::CreateApplication();

int main(int argc, char** argv) 
{
	Hazel::Log::Init();
	HZ_CORE_WARN("Log initialized");

	auto app = std::unique_ptr<Hazel::Application>(Hazel::CreateApplication());
	app->Run();
}

#endif // HZ_PLATFORM_WINDOWS
