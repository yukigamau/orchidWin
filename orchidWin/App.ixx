module;
#include <Windows.h>
export module orchidWin_app;

import std;
import orchidWin_hinstance;
import orchidWin_mutex;
import orchidWin.winerror;
import orchidWin.wnd;

using std::shared_ptr, std::vector;
using orchidWin::Wnd;

export namespace orchidWin
{
	// 一个程序的入口
	// 实际使用时，应当对其进行继承，定制一个App类
	class App
	{
	protected:
		const HINSTANCE hIns;
		NamedMutex nm;
		vector<shared_ptr<Wnd>> wnds;

	public:
		App();

#pragma region mutex的处理
	public:
		WinError createMutex(const std::wstring& name);
#pragma endregion

	public:
		void messageLoop();

		// App入口
		int run();
	};
}

using orchidWin::App, orchidWin::WinError;

App::App()
	:hIns{ getHIns() }
{
}

WinError App::createMutex(const std::wstring& name)
{
	return nm.create(name);
}

void App::messageLoop()
{
	MSG msg;
	while (GetMessage(&msg, nullptr, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
}

int App::run()
{
	messageLoop();
	return 0;
}