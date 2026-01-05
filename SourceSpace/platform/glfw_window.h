#pragma once

namespace GLFWWindow {
#include <GLFW/glfw3.h>
	typedef GLFWwindow Window;

	bool Initialize();
	int Run(Window* window);
	void Shutdown();
}