#include "Window.h"

gs::Window::Window(int width, int height, std::string name , GLFWmonitor* monitor)
{
	this->winSize.x = width;
	this->winSize.y = height;
	this->window = glfwCreateWindow(width, height, name.c_str(), monitor, NULL);
}

void gs::Window::Close()
{
	glfwSetWindowShouldClose(window, GLFW_TRUE);
}

void gs::Window::PollEvents()
{
	glfwPollEvents();
}

void gs::Window::SetWinSize(int width, int height)
{
	this->winSize.x = width;
	this->winSize.y = height;
	glfwSetWindowSize(window, width, height);
}

void gs::Window::SetWinSize(gs::vec2i size)
{
	this->winSize = size;
	glfwSetWindowSize(window, size.x, size.y);
}

void gs::Window::SetWinPos(int x, int y)
{
	glfwSetWindowPos(window, x, y);
}

void gs::Window::SetWinPos(gs::vec2i pos)
{
	glfwSetWindowPos(window, pos.x, pos.y);
}

void gs::Window::SetWinName(const char* name)
{
	glfwSetWindowTitle(window, name);
}

void gs::Window::SetWinName(std::string name)
{
	glfwSetWindowTitle(window, name.c_str());
}

void gs::Window::SetResetWinFullScreen(bool full)
{
	if (full) {
		// Make the window full screen on the primary monitor
		GLFWmonitor* primary = glfwGetPrimaryMonitor();
		glfwSetWindowMonitor(window, primary, 0, 0, 1920, 1080, GLFW_DONT_CARE);
	}
	else {
		// Change the window back to windowed mode
		glfwSetWindowMonitor(window, NULL, 100, 100, winSize.x, winSize.y, GLFW_DONT_CARE);
	}
}

GLFWwindow* gs::Window::GetWinPtr()
{
	return this->window;
}
