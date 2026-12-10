import orchidWin;
import std;

export module MyApp;

using std::pair, std::shared_ptr;
using std::make_shared;
using orchidWin::MsgBox, orchidWin::WinError, orchidWin::Wnd, orchidWin::WndCls, orchidWin::WndMsg;
using orchidWin::getHIns;
using orchidWin::cwUseDefault;

export namespace Example
{
	class MyApp :public orchidWin::App
	{
	public:
		MyApp();

	public:
		WinError createMutex(const std::wstring& name) { return App::createMutex(name); }

	public:
		void create();
	};
}

using Example::MyApp;

MyApp::MyApp()
{
	WndCls cls(L"home");
	if (cls.registerWithCheck() == false)
	{
		MsgBox mb(L"error", L"注册失败");
		mb.show();
		return;
	}

	shared_ptr<Wnd> pHome = make_shared<Wnd>(getHIns(), cls.getName(), pair{cwUseDefault,cwUseDefault});
	pHome->setDesired({ cwUseDefault,cwUseDefault });
	pHome->setDestroyPostQuit();
	wnds.push_back(pHome);
}

void Example::MyApp::create()
{
	wnds[0]->create(nullptr);
}
