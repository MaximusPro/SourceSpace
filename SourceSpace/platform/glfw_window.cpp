#include "glfw_window.h"
namespace GLFWWindow  // Namespace for GLFW window management
{
	bool Initialize()
	{
		if (!glfwInit()) {
			// Обработка ошибки инициализации / Handle initialization failure
			return false;
		}

		return true;
	}
	
	int Run(Window* window)
	{
		if (!window) {
			return -1; // Ошибка: контекст не установлен / Error: context not set
		}
		// Основной цикл / Main loop
		while (!glfwWindowShouldClose(window)) {
			// Обработка событий / Poll for events
			glfwPollEvents();
			// Проверка нажатия клавиши Escape / Check if Escape key is pressed
			if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
				glfwSetWindowShouldClose(window, GLFW_TRUE);
			}
			// Очистка экрана / Clear the screen
			//glClear(GL_COLOR_BUFFER_BIT);
			// Установка цвета очистки / Set clear color
			//glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
			// Обмен буферами / Swap buffers
			glfwSwapBuffers(window);
		}
		return 0;
	}
	/*
	void Shutdown()
	{
		glfwTerminate();
	}
	*/
}
