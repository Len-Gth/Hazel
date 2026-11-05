#pragma once

#include "Core.h"

namespace Hazel {

class HAZEL_API Application
{
private:

public:
	Application();
	virtual ~Application();
	void Run();

};

Application* CreateApplication();

}


