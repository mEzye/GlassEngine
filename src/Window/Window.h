#pragma once
#include <Include.h>
namespace gs {
	class Window
	{
	protected:
		GLFWwindow* window;
		gs::vec2i winSize;
	public:
		Window(int width = 100, int height = 100, std::string name = "no name", GLFWmonitor* monitor = NULL);		void Close();
		static void PollEvents();
		void SetWinSize(int width, int height);
		void SetWinSize(gs::vec2i size);
		void SetWinPos(int x, int y);
		void SetWinPos(gs::vec2i pos);
		void SetWinName(const char* name);
		void SetWinName(std::string name);
		void SetResetWinFullScreen(bool full);
		GLFWwindow* GetWinPtr();
	};
}

