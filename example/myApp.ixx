module;
#include <Windows.h>

export module MyApp;

import std;
import orchidWin;

using std::make_shared, std::shared_ptr, std::vector;
using orchidWin::Layout, orchidWin::Wnd, orchidWin::WndCls;
using orchidWin::cwUseDefault;
namespace ctrl = orchidWin::wndClsCtrl;

export namespace Example
{
	class MyApp : public orchidWin::App
	{
	public:
		void create();
	};
}

namespace
{
	class CounterWindow final : public Wnd
	{
		enum ControlId: int { display = 1000, decrease, reset, increase };

		int count = 0;
		shared_ptr<Wnd> result;

		shared_ptr<Wnd> makeControl(ControlId id, const wchar_t* text, SIZE size)
		{
			const bool label = id == display;
			auto control = make_shared<Wnd>(hIns, label ? ctrl::static_ : ctrl::button);
			control->setWndName(text);
			control->setStyle(WS_CHILD | (label ? SS_CENTER | SS_CENTERIMAGE : BS_PUSHBUTTON));
			control->setPreferredSize(size);
			control->setMenu(reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)));

			// 此时还没有 HWND，create() 会在创建原生控件后安装子类化。
			control->setSubclass();
			return control;
		}

		LRESULT update(int value)
		{
			count = value;
			const auto text = std::format(L"当前计数：{}", count);
			SetWindowTextW(result->getHWnd(), text.c_str());
			return 0;
		}

		LRESULT onDecrease(Wnd*) { return update(count - 1); }
		LRESULT onReset(Wnd*)    { return update(0); }
		LRESULT onIncrease(Wnd*) { return update(count + 1); }

	public:
		CounterWindow(HINSTANCE instance, const std::wstring& name)
			: Wnd(instance, name, POINT{ cwUseDefault, cwUseDefault })
		{
			setWndName(L"orchidWin · 计数器");
			setPreferredSize({ 480, 240 });
			setPadding({ 16, 16, 16, 16 });
			setGap(12);
			setDestroyPostQuit();

			// 外层只有一列。第二行使用不带 HWND 的 Layout，将三个按钮等宽排列。
			result = makeControl(display, L"当前计数：0", { 260, 64 });
			auto buttons = make_shared<Layout>();
			buttons->setGap(8);
			constexpr SIZE buttonSize{ 80, 36 };
			buttons->pushBack(makeControl(decrease, L"-1", buttonSize));
			buttons->pushBack(makeControl(reset, L"归零", buttonSize));
			buttons->pushBack(makeControl(increase, L"+1", buttonSize));

			pushBack(vector<shared_ptr<Layout>>{ result });
			pushBack(vector<shared_ptr<Layout>>{ buttons });

			// 按钮把 BN_CLICKED 发给父窗口。转换后的成员指针仅绑定到本类实例。
			using orchidWin::command::Button;
			on(int(decrease), Button::clicked, static_cast<Wnd::HandlerCommand>(&CounterWindow::onDecrease));
			on(int(reset), Button::clicked, static_cast<Wnd::HandlerCommand>(&CounterWindow::onReset));
			on(int(increase), Button::clicked, static_cast<Wnd::HandlerCommand>(&CounterWindow::onIncrease));
		}

		bool controlsReady() const
		{
			for (int id = display; id <= increase; ++id)
				if (!GetDlgItem(getHWnd(), id))
					return false;
			return true;
		}
	};
}

void Example::MyApp::create()
{
	WndCls cls(L"orchidWin.Example.Counter");
	if (!cls.registerWithCheck())
	{
		PostQuitMessage(1);
		return;
	}

	auto home = make_shared<CounterWindow>(hIns, cls.getName());
	if (!home->create(nullptr) || !home->controlsReady())
	{
		orchidWin::MsgBox error(L"orchidWin", L"计数器窗口或控件创建失败。");
		error.show();
		if (home->getHWnd())
			DestroyWindow(home->getHWnd());
		else
			PostQuitMessage(1);
		return;
	}

	// 消息循环期间由 App 持有主窗口，布局树持有各子控件。
	wnds.push_back(home);
}
