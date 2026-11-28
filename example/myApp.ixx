import orchidWin;

export module MyApp;
import std;

export namespace Example
{
	using orchidWin::WinError;

	class MyApp :public orchidWin::App
	{
	public:
		WinError createMutex(const std::wstring& name) { return App::createMutex(name); }
	};
}