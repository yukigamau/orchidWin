module;

#include <Windows.h>
#include <CommCtrl.h>

export module orchidWin.wnd;

import std;
import orchidWin.brush;
import orchidWin_clsStyle;
import orchidWin.cmdShow;
import orchidWin.cursor;
import orchidWin_hinstance;
import orchidWin_icon;
import orchidWin.layout;
import orchidWin.msgBox;
import orchidWin.wndMsg;
import orchidWin.wndProc;

using std::pair, std::unique_ptr, std::unordered_map, std::vector, std::wstring;
using std::format, std::invoke;
using orchidWin::ClsStyle, orchidWin::CmdWithCode;
using orchidWin::Cursor, orchidWin::Layout, orchidWin::MsgBox, orchidWin::StockBrush;
using orchidWin::WndMsg, orchidWin::WndProc;
using orchidWin::getHIns, orchidWin::makeCmdWithCode;

export namespace orchidWin
{
	LRESULT proc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	LRESULT subClassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

	// 窗口类
	class WndCls
	{
		ClsStyle style; // 有默认构造函数
		WndProc lpfnWndProc = proc;
		int cbClsExtra = 0;
		int cbWndExtra = 0;
		Icon icon;
		Cursor cursor;
		HBRUSH hbrBackground = StockBrush::white();
		wstring menuName;
		wstring clsName;

	public:
		WndCls(const wstring& name, WndProc lpfnWndProc = proc);

	public:
		WNDCLASS get();
		wstring getName()const { return clsName; }
		ATOM registerRaw();
		bool registerWithCheck();
	};

	namespace wndClsCtrl
	{
		constexpr wchar_t button[]			= WC_BUTTON;
		constexpr wchar_t comboBox[]		= WC_COMBOBOX;
		constexpr wchar_t edit[]			= WC_EDIT;
		constexpr wchar_t listBox[]			= WC_LISTBOX;
		constexpr wchar_t mdiClient[]		= L"MDIClient";
		constexpr wchar_t scrollBar[]		= WC_SCROLLBAR;
		constexpr wchar_t static_[]			= WC_STATIC;

		constexpr wchar_t cAnimate[]		= ANIMATE_CLASS;
		constexpr wchar_t cDateTimePick[]	= DATETIMEPICK_CLASS;
		constexpr wchar_t cHotKey[]			= HOTKEY_CLASS;
		constexpr wchar_t cLink[]			= WC_LINK;
		constexpr wchar_t cMonthCal[]		= MONTHCAL_CLASS;
		constexpr wchar_t cProgress[]		= PROGRESS_CLASS;
		constexpr wchar_t cRebarName[]		= REBARCLASSNAME;
		constexpr wchar_t cStatusName[]		= STATUSCLASSNAME;
		constexpr wchar_t cToolBarName[]	= TOOLBARCLASSNAME;
		// 随 ICC_BAR_CLASSES、ICC_TAB_CLASSES 等标志一起被自动注册
		constexpr wchar_t cToolTips[]		= TOOLTIPS_CLASS;
		constexpr wchar_t cTrackBar[]		= TRACKBAR_CLASS;
		constexpr wchar_t cUpDown[]			= UPDOWN_CLASS;
		// 由 ICC_LISTVIEW_CLASSES 一并注册
		constexpr wchar_t cHeader[]			= WC_HEADER;
		constexpr wchar_t cListView[]		= WC_LISTVIEW;
		constexpr wchar_t cTabCtrl[]		= WC_TABCONTROL;
		constexpr wchar_t cTreeView[]		= WC_TREEVIEW;
		constexpr wchar_t cIPAddr[]			= WC_IPADDRESS;
		constexpr wchar_t cPageScroller[]	= WC_PAGESCROLLER;
	}

	enum class WndClsWnd : DWORD
	{
		overLapped		= WS_OVERLAPPED,
		popup			= WS_POPUP,
		child			= WS_CHILD,
		minimize		= WS_MINIMIZE,
		visible			= WS_VISIBLE,
		disabled		= WS_DISABLED,
		clipSiblings	= WS_CLIPSIBLINGS,
		clipChildren	= WS_CLIPCHILDREN,
		maximize		= WS_MAXIMIZE,
		caption			= WS_CAPTION,
		border			= WS_BORDER,
		dlgFrame		= WS_DLGFRAME,
		vScroll			= WS_VSCROLL,
		hScroll			= WS_HSCROLL,
		sysMenu			= WS_SYSMENU,
		thickFrame		= WS_THICKFRAME,
		group			= WS_GROUP,
		tabStop			= WS_TABSTOP,
		minBox			= WS_MINIMIZEBOX,
		maxBox			= WS_MAXIMIZEBOX,
		tiled			= WS_TILED,
		iconic			= WS_ICONIC,
		sizeBox			= WS_SIZEBOX,
		tiledWin		= WS_TILEDWINDOW,

		overLappedWin	= WS_OVERLAPPEDWINDOW,
		popupWin		= WS_POPUPWINDOW,
		childWin		= WS_CHILDWINDOW,
	};

	enum class WndExStyle :DWORD
	{
		dlgModalFrame		= WS_EX_DLGMODALFRAME,
		noParentNotify		= WS_EX_NOPARENTNOTIFY,
		topMost				= WS_EX_TOPMOST,
		acceptFiles			= WS_EX_ACCEPTFILES,
		transparent			= WS_EX_TRANSPARENT,
		mdiChild			= WS_EX_MDICHILD,
		toolWindow			= WS_EX_TOOLWINDOW,
		windowEdge			= WS_EX_WINDOWEDGE,
		clientEdge			= WS_EX_CLIENTEDGE,
		contextHelp			= WS_EX_CONTEXTHELP,
		right				= WS_EX_RIGHT,
		left				= WS_EX_LEFT,
		rTLReading			= WS_EX_RTLREADING,
		lTRReading			= WS_EX_LTRREADING,
		leftScrollBar		= WS_EX_LEFTSCROLLBAR,
		rightScrollBar		= WS_EX_RIGHTSCROLLBAR,
		controlParent		= WS_EX_CONTROLPARENT,
		staticEdge			= WS_EX_STATICEDGE,
		appWindow			= WS_EX_APPWINDOW,
		overLappedWindow	= WS_EX_OVERLAPPEDWINDOW,
		paletteWindow		= WS_EX_PALETTEWINDOW,
		layered				= WS_EX_LAYERED,
		noInheritLayout		= WS_EX_NOINHERITLAYOUT,
		noRedirectionBitmap	= WS_EX_NOREDIRECTIONBITMAP,
		layoutRTL			= WS_EX_LAYOUTRTL,
		composited			= WS_EX_COMPOSITED,
		noActivate			= WS_EX_NOACTIVATE,
	};

	// 在Win32编程中，Wnd不一定是窗口，也可以是一个控件
	// 或者说Win32中，所见多为窗口
	// 默认为一个OVERLAPPEDWINDOW，默认大小、默认位置
	// 如果程序员要求修改某一个消息的默认处理方式，可以继承后覆盖
	class Wnd : public Layout
	{
	public:
		using Handler = LRESULT(Wnd::*)(HWND, UINT, WPARAM, LPARAM);
		// Wnd* 的用处是传入父Wnd
		using HandlerCommand = LRESULT(Wnd::*)(Wnd*);
		using HandlerNotify = LRESULT(Wnd::*)(Wnd*, LPARAM);

	protected:
		DWORD exStyle = 0;
		wstring clsName;
		wstring wndName;
		DWORD style = (DWORD)WndClsWnd::overLappedWin;
		HMENU menu = nullptr;
		HINSTANCE hIns;

		HWND hWnd = nullptr;
		int id = 0;
		bool layoutReady = false; // 子控件完成创建和测量后才处理尺寸变化

	protected:
		// 消息槽不使用WndMsg，以应对用户自定义的消息
		// 或者对付相同取值的消息
		unordered_map<UINT, Handler> slots;

		// 根据控件ID进行绑定
		unordered_map<CmdWithCode, HandlerCommand> commandSlots;
		unordered_map<CmdWithCode, HandlerNotify> notifySlots;

	public:
		/* 子类化处理 */
		bool setSubclass();
		WNDPROC oldProc = nullptr; // 为空说明没有设置子类化

	public:
		Wnd(HINSTANCE hIns, const wstring& clsName);
		Wnd(HINSTANCE hIns, const wstring& clsName, POINT pos);
		Wnd(HINSTANCE hIns, const wstring& clsName, pair<int, int> pos);
		virtual ~Wnd() = default;

	public:
		HWND create(HWND parent)override;
		bool show(CmdShow cs = CmdShow::show) const noexcept { return ShowWindow(hWnd, (int)cs); }
		bool show(int nCmdShow) const noexcept { return ShowWindow(hWnd, nCmdShow); }
		bool hide() const noexcept { return ShowWindow(hWnd, SW_HIDE); }

	public:
		void setExStyle(DWORD exStyle) { this->exStyle = exStyle; }
		void setclsName(const wstring& clsName) { this->clsName = clsName; }
		void setWndName(const wstring& wndName) { this->wndName = wndName; }
		void setStyle(DWORD style) { this->style = style; }
		void setStyle(WndClsWnd style) { this->style = (DWORD)style; }
		void setMenu(HMENU menu) { this->menu = menu; }
		void setHIns(HINSTANCE hIns) { this->hIns = hIns; }
		void setHWnd(HWND hWnd) { this->hWnd = hWnd; }

		void addExStyle(DWORD add) { exStyle |= add; }
		void addStyle(DWORD add) { style |= add; }

		void removeExStye(DWORD remove) { exStyle &= (~remove); }
		void removeStyle(DWORD remove) { style &= (~remove); }

		auto getExStyle()const { return exStyle; }
		auto getClsName()const { return clsName; }
		auto getWndName()const { return wndName; }
		auto getStyle()const { return style; }
		auto getMenu()const { return menu; }
		auto getHIns()const { return hIns; }
		LPVOID getParam()const { return const_cast<Wnd*>(this); }
		auto getHWnd()const { return hWnd; }

	public:
		/* 布局 */
		RECT arrangeSelf(RECT finalRect)override;

	protected:
		void arrangeChildren(RECT rc);

	public:
		/* 消息 */
		LRESULT route(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
		bool on(UINT uMsg, Handler handler, bool force = false);
		bool on(WndMsg wm, Handler handler, bool force = false);
		bool on(int id, int code, HandlerCommand handler, bool force = false);
		bool on(int id, command::Button code, HandlerCommand handler, bool force = false);
		bool on(int id, UINT code, HandlerNotify handler, bool force = false);

		LRESULT onCommand(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
		// 只有顶层窗口可以用
		LRESULT onDestroy(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) { PostQuitMessage(0); return 0; }
		LRESULT onNcDestroy(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
		LRESULT onNotify(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
		LRESULT onSize(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

		void initRoute();
		void setDestroyPostQuit() { on(WndMsg::destroy, &Wnd::onDestroy, true); }
	};
}

using orchidWin::Layout, orchidWin::Wnd, orchidWin::WndCls;

WndCls::WndCls(const wstring& name, WndProc lpfnWndProc)
	:clsName{ name }, lpfnWndProc{ lpfnWndProc }
{

}

WNDCLASS orchidWin::WndCls::get()
{
	WNDCLASS wc{};
	wc.style = style.get();
	wc.lpfnWndProc = lpfnWndProc;
	wc.cbClsExtra = cbClsExtra;
	wc.cbWndExtra = cbWndExtra;
	wc.hInstance = getHIns();
	wc.hIcon = icon.get();
	wc.hCursor = cursor.get();
	wc.hbrBackground = hbrBackground;

	if (menuName.size() && menuName[0] != L'\0')
		wc.lpszMenuName = menuName.c_str();
	else
		wc.lpszMenuName = nullptr;

	wc.lpszClassName = clsName.c_str();

	return wc;
}

ATOM orchidWin::WndCls::registerRaw()
{
	WNDCLASS wc = get();
	return RegisterClass(&wc);
}

// 一个简单的处理
static void debugRegisterCheck(const WNDCLASS& wc, const wstring& clsName)
{
	DWORD err = GetLastError();
	wstring errText = L"There is an error found by orchidWin library.\n";
	errText += format(L"Error code: {}\n", err);
	errText += L"Where: orchidWin::WndCls::registerWithCheck()\n";
	errText += format(L"className: {}\n", clsName);

	switch (err)
	{
	case 87:
		if (wc.hInstance == nullptr)
			errText += L"\nwc.hInstance is NULLPTR\n";
		break;

	case 1813:
		if (wc.lpszMenuName)
			errText += format(L"\nThe menu {}: menu resource not found\n", wc.lpszMenuName);
		else
			errText += format(L"\nThe menu is nullptr\n");
		if (wc.hIcon)
			errText += format(L"\nThe hIcon is: {}\n", int(wc.hIcon));
		if (wc.hCursor)
			errText += format(L"\nThe hCursor is: {}\n", int(wc.hCursor));
		break;

	default:
		break;
	}

	// 不抛出错误，只是弹出问题弹窗
	MsgBox mb(L"An error found", errText);
	mb.setIconError();
	mb.show();
}

bool orchidWin::WndCls::registerWithCheck()
{
	ATOM res = registerRaw();
	if (res)
		return true;
	
	// 排查问题
	debugRegisterCheck(get(), clsName);

	return false;
}

bool orchidWin::Wnd::setSubclass()
{
	if (oldProc)
		return false;
	else
	{
		oldProc = (WNDPROC)SetWindowLongPtrW(hWnd, GWLP_WNDPROC, (LPARAM)subClassProc);
		return true;
	}
}

Wnd::Wnd(HINSTANCE hIns, const wstring& clsName)
	:hIns{ hIns }, clsName{ clsName }
{
	initRoute();
}

orchidWin::Wnd::Wnd(HINSTANCE hIns, const wstring& clsName, POINT pos)
	:hIns{ hIns }, clsName{ clsName }
{
	this->pos = pos;

	initRoute();
}

orchidWin::Wnd::Wnd(HINSTANCE hIns, const wstring& clsName, pair<int, int> pos)
	:hIns{ hIns }, clsName{ clsName }
{
	this->pos = POINT(pos.first, pos.second);

	initRoute();
}

HWND Wnd::create(HWND parent)
{
	layoutReady = false;
	// hWnd将在消息 WM_NCCREATE 时得到，在CreateWindowEx这里得到hWnd太晚了，很多消息已经处理完毕
	hWnd = CreateWindowEx(exStyle, clsName.c_str(), wndName.c_str(), style,
		pos.x, pos.y, preferredSize.cx, preferredSize.cy, parent, menu, hIns, this);
	if (!hWnd)
		return nullptr;
	show();

	Layout::create(hWnd);

	RECT rc{};
	if (GetClientRect(hWnd, &rc))
	{
		measure({ rc.right,rc.bottom });
		layoutReady = true;
		if (!IsIconic(hWnd))
			arrangeChildren(rc);
	}

	return hWnd;
}

#pragma region 布局

RECT orchidWin::Wnd::arrangeSelf(RECT finalRect)
{
	frame = finalRect;
	if (hWnd)
		SetWindowPos(hWnd, nullptr, finalRect.left, finalRect.top,
			finalRect.right - finalRect.left,
			finalRect.bottom - finalRect.top,
			SWP_NOZORDER | SWP_NOACTIVATE);

	RECT rc{};
	if (hWnd && GetClientRect(hWnd, &rc))
		return deflate(rc, padding);
	else
		return { 0,0,0,0 };
}

void orchidWin::Wnd::arrangeChildren(RECT rc)
{
	if (autoLayout)
		arrangeTable(deflate(rc, padding));
	else
		arrangeFree();
}

/* 布局 */
#pragma endregion

LRESULT Wnd::route(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	auto find = slots.find(uMsg);
	if (find != slots.end())
		return (this->*(find->second))(hWnd, uMsg, wParam, lParam);
	else
		return orchidWin::onDefault(hWnd, uMsg, wParam, lParam);
}

bool orchidWin::Wnd::on(UINT uMsg, Handler handler, bool force)
{
	auto result = slots.try_emplace(uMsg, handler);
	auto it = result.first;
	bool inserted = result.second;

	if (inserted)
		return true;

	if (force)
	{
		it->second = handler;
		return true;
	}
	else
		return false;
}
bool orchidWin::Wnd::on(WndMsg wm, Handler handler, bool force)
{
	return on(UINT(wm), handler, force);
}

bool orchidWin::Wnd::on(int id, int code, HandlerCommand handler, bool force)
{
	auto result = commandSlots.try_emplace(makeCmdWithCode(id, code), handler);
	auto it = result.first;
	bool inserted = result.second;

	if (inserted)
		return true;

	if (force)
	{
		it->second = handler;
		return true;
	}
	else
		return false;
}
bool orchidWin::Wnd::on(int id, command::Button code, HandlerCommand handler, bool force)
{
	return on(id, (int)code, handler, force);
}

bool orchidWin::Wnd::on(int id, UINT code, HandlerNotify handler, bool force)
{
	auto result = notifySlots.try_emplace(makeCmdWithCode(id, code), handler);
	auto it = result.first;
	bool inserted = result.second;

	if (inserted)
		return true;

	if (force)
	{
		it->second = handler;
		return true;
	}
	else
		return false;
}

LRESULT orchidWin::Wnd::onCommand(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	HWND hCtrl = (HWND)lParam;
	int id = LOWORD(wParam);
	int code = HIWORD(wParam);

	if(hCtrl) // 普通控件
	{
		auto find = commandSlots.find(makeCmdWithCode(id, code));
		if (find != commandSlots.end())
			return (this->*(find->second))(this);
		else
			return orchidWin::onDefault(hWnd, uMsg, wParam, lParam);
	}
	else // 菜单
	{
		// TODO: 菜单
	}
}

LRESULT orchidWin::Wnd::onNcDestroy(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	// 解除 HWND 对 Wnd 的引用
	SetWindowLongPtr(hWnd, GWLP_USERDATA, 0);

	// 解释 Wnd 对 HWND 的引用
	this->hWnd = nullptr;

	// 窗口不再布局
	layoutReady = false;

	// 使用默认销毁处理
	return orchidWin::onDefault(hWnd, uMsg, wParam, lParam);
}

LRESULT orchidWin::Wnd::onNotify(HWND hWnd, UINT uMsgg, WPARAM wParam, LPARAM lParam)
{
	LPNMHDR pnmh = (LPNMHDR)lParam;

	const HWND hCtrl = pnmh->hwndFrom;
	const int id = pnmh->idFrom;
	const UINT code = pnmh->code;

	auto find = notifySlots.find(makeCmdWithCode(id, code));
	if (find != notifySlots.end())
		return (this->*(find->second))(this, lParam);
	else
		return orchidWin::onDefault(hWnd, uMsgg, wParam, lParam);
}

LRESULT orchidWin::Wnd::onSize(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if (!layoutReady || wParam == SIZE_MINIMIZED || items.empty())
		return 0;

	RECT rc{};
	if (GetClientRect(hWnd, &rc))
	{
		// 自然尺寸与实际尺寸已分离，可以按新的客户区尺寸重新测量
		measure({ rc.right,rc.bottom });
		arrangeChildren(rc);
	}

	return 0;
}

void orchidWin::Wnd::initRoute()
{
	on(WndMsg::command, &Wnd::onCommand);
	on(WndMsg::ncDestroy, &Wnd::onNcDestroy);
	on(WndMsg::notify, &Wnd::onNotify);
	on(WndMsg::size, &Wnd::onSize);
}

Wnd* getSelf(HWND hWnd, UINT uMsg, LPARAM lParam)
{
	Wnd* self = nullptr;

	// WM_NCCREATE是第一个能拿到 CREATESTRUCT 中 lpCreateParams 的消息。
	if (uMsg == WM_NCCREATE)
	{
		// 创建阶段：从 CREATESTRUCT 拿到 this，存进窗口用户数据
		auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
		self = static_cast<Wnd*>(cs->lpCreateParams);
		SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));

		// 这里的hWnd要比CreateWindowEx更早
		self->setHWnd(hWnd);
	}
	else
	{
		// 后续消息：从窗口用户数据取回 this
		self = reinterpret_cast<Wnd*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
	}

	return self;
}

LRESULT orchidWin::proc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	Wnd* self = getSelf(hWnd, uMsg, lParam);
	
	if (self)
		return self->route(hWnd, uMsg, wParam, lParam);
	else
		return orchidWin::onDefault(hWnd, uMsg, wParam, lParam);
}

LRESULT orchidWin::subClassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	Wnd* self = getSelf(hWnd, uMsg, lParam);
	if (self)
		return self->route(hWnd, uMsg, wParam, lParam);	// 如果需要subclass，说明其已经有自己的消息处理函数，一般不用route
	else
		return self->oldProc(hWnd, uMsg, wParam, lParam); // 使用其原来注册的Proc
}
