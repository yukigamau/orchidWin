import orchidWin;
import std;

export module MyApp;

using orchidWin::WinError, orchidWin::WndCls;

export namespace Example
{
	class MyApp :public orchidWin::App
	{
		//WndCls homeCls;

	public:
		WinError createMutex(const std::wstring& name) { return App::createMutex(name); }

	public:
		//LRESULT homeProc(HWND hWnd,UINT )
	};
}

