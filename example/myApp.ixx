import orchidWin;
import std;

export module MyApp;

using std::pair, std::shared_ptr, std::vector;
using std::make_shared;
using orchidWin::Layout;
using orchidWin::MsgBox, orchidWin::WinError, orchidWin::Wnd, orchidWin::WndCls;
using orchidWin::WndClsWnd, orchidWin::WndMsg;
using orchidWin::getHIns;
using orchidWin::cwUseDefault;

namespace wndClsCtrl = orchidWin::wndClsCtrl;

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
	pHome->setPreferredSize({ cwUseDefault,cwUseDefault });
	pHome->setDestroyPostQuit();
	wnds.push_back(pHome);

	// 添加一个按钮
	shared_ptr<Wnd> pBtn = make_shared<Wnd>(getHIns(), cls.getName(), pair{10,10});
	pBtn->setclsName(wndClsCtrl::button);
	pBtn->setStyle((DWORD)WndClsWnd::child);
	pBtn->setPreferredSize({ 100,100 });
	pBtn->setMenu((HMENU)1001);
	vector<shared_ptr<Layout>> btns;
	btns.push_back(pBtn);
	pHome->pushBack(btns);
}

void Example::MyApp::create()
{
	wnds[0]->create(nullptr);
}
