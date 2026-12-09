module;

#include <Windows.h>
#include <CommCtrl.h>

export module orchidWin.wnd;

import std;
import orchidWin_brush;
import orchidWin_clsStyle;
import orchidWin.cursor;
import orchidWin_hinstance;
import orchidWin_icon;
import orchidWin_messageBox;
import orchidWin.wndMsg;
import orchidWin.wndProc;

using std::pair, std::unique_ptr, std::unordered_map, std::vector, std::wstring;
using std::format, std::invoke;
using orchidWin::ClsStyle, orchidWin::Cursor, orchidWin::MsgBox, orchidWin::StockBrush;
using orchidWin::WndMsg, orchidWin::WndProc;
using orchidWin::getHIns;

export namespace orchidWin
{
	LRESULT proc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

	// 窗口类
	class WndCls
	{
		ClsStyle style; // 有默认构造函数
		WndProc lpfnWndProc = proc;
		int cbClsExtra = 0;
		int cbWndExtra = 0;
		Icon icon;
		Cursor cursor;
		HBRUSH hbrBackground;
		wstring menuName;
		wstring className;

	public:
		WndCls(WndProc lpfnWndProc = proc);

	public:
		WNDCLASS get();
		wstring getName()const { return className; }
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

	enum class CmdShow
	{
		hide = SW_HIDE,
		showNormal = SW_SHOWNORMAL,
		normal = SW_NORMAL,
		showMin = SW_SHOWMINIMIZED,
		showMax = SW_SHOWMAXIMIZED,
		max = SW_MAX,
		showNoActivate = SW_SHOWNOACTIVATE,
		show = SW_SHOW,
		min = SW_MINIMIZE,
		showMinNoActive = SW_SHOWMINNOACTIVE,
		showNA = SW_SHOWNA,
		restore = SW_RESTORE,
		showDefault = SW_SHOWDEFAULT,
		forceMin = SW_FORCEMINIMIZE,
	};

	// 布局
	class Layout
	{
	protected:
		vector<unique_ptr<Layout>> items;
		int x = 0;
		int y = 0;
		int width = 0;
		int height = 0;
		
	public:
		virtual ~Layout() = default;

	public:
		void setX(int x) { this->x = x; }
		void setY(int y) { this->y = y; }
		void setPos(POINT pos) { x = pos.x, y = pos.y; }
		void setWidth(int width) { this->width = width; }
		void setHeight(int height) { this->height = height; }
		void setSize(SIZE size) { width = size.cx, height = size.cy; }

		auto getX()const { return x; }
		auto getY()const { return y; }
		auto getPos()const { return POINT{ x,y }; }
		auto getWidth()const { return width; }
		auto getHeight()const { return height; }
		auto getSizes()const { return SIZE{ width,height }; }

	public:
		virtual HWND create();
	};

	using CmdWithCode = std::uint64_t;
	CmdWithCode makeCmdWithCode(int id, int code)noexcept
	{
		return (std::uint64_t(id) << 32) | std::uint64_t(code);
	}
	CmdWithCode makeCmdWithCode(int id, UINT code)noexcept
	{
		return (std::uint64_t(id) << 32) | std::uint64_t(code);
	}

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
		HWND parent = nullptr;
		HMENU menu = nullptr;
		HINSTANCE hIns;
		LPVOID param = this;

		HWND hWnd = nullptr;
		int id = 0;

	protected:
		// 消息槽不使用WndMsg，以应对用户自定义的消息
		// 或者对付相同取值的消息
		unordered_map<UINT, Handler> slots;

		// 根据控件ID进行绑定
		unordered_map<CmdWithCode, HandlerCommand> commandSlots;
		unordered_map<CmdWithCode, HandlerNotify> notifySlots;

	public:
		static constexpr int cwUseDefault = CW_USEDEFAULT;

	public:
		Wnd(HINSTANCE hIns);
		virtual ~Wnd() = default;

	public:
		HWND create()override;
		bool show(CmdShow cs) const noexcept { return ShowWindow(hWnd, (int)cs); }
		bool show(int nCmdShow) const noexcept { return ShowWindow(hWnd, nCmdShow); }

	public:
		void setExStyle(DWORD exStyle) { this->exStyle = exStyle; }
		void setclsName(const wstring& clsName) { this->clsName = clsName; }
		void setWndName(const wstring& wndName) { this->wndName = wndName; }
		void setStyle(DWORD style) { this->style = style; }
		void setParent(HWND parent) { this->parent = parent; }
		void setMenu(HMENU menu) { this->menu = menu; }
		void setHIns(HINSTANCE hIns) { this->hIns = hIns; }
		void setParam(LPVOID param) { this->param = param; }
		void setHWnd(HWND hWnd) { this->hWnd = hWnd; }

		void addExStyle(DWORD add) { exStyle |= add; }
		void addStyle(DWORD add) { style |= add; }

		void removeExStye(DWORD remove) { exStyle &= (~remove); }
		void removeStyle(DWORD remove) { style &= (~remove); }

		auto getExStyle()const { return exStyle; }
		auto getClsName()const { return clsName; }
		auto getWndName()const { return wndName; }
		auto getStyle()const { return style; }
		auto getParent()const { return parent; }
		auto getMenu()const { return menu; }
		auto getHIns()const { return hIns; }
		auto getParam()const { return param; }
		auto getHWnd()const { return hWnd; }

	public:
		LRESULT route(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
		bool on(UINT uMsg, Handler handler, bool force = false);
		bool on(WndMsg wm, Handler handler, bool force = false);
		bool on(int id, int code, HandlerCommand handler, bool force = false);
		bool on(int id, command::Button code, HandlerCommand handler, bool force = false);
		bool on(int id, UINT code, HandlerNotify handler, bool force = false);

		LRESULT onDestroy(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) { PostQuitMessage(0); return 0; }
		LRESULT onCommand(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
		LRESULT onNotify(HWND hWnd, UINT uMsgg, WPARAM wParam, LPARAM lParam);
	};
}

using orchidWin::Layout, orchidWin::Wnd, orchidWin::WndCls;

WndCls::WndCls(WndProc lpfnWndProc)
	:style{ ClsStyle::vRedraw | ClsStyle::hRedraw | ClsStyle::dblClks }, lpfnWndProc{ lpfnWndProc },
	cbClsExtra{ 0 }, cbWndExtra{ 0 }, icon{ L"" }, hbrBackground{ StockBrush::white() }
{

}

WNDCLASS orchidWin::WndCls::get()
{
	WNDCLASS wc;
	wc.style = style.get();
	wc.lpfnWndProc = lpfnWndProc;
	wc.cbClsExtra = cbClsExtra;
	wc.cbWndExtra = cbWndExtra;
	wc.hInstance = getHIns();
	wc.hIcon = icon.get();
	wc.hCursor = cursor.get();
	wc.hbrBackground = hbrBackground;
	wc.lpszMenuName = menuName.c_str();
	wc.lpszClassName = className.c_str();

	return wc;
}

ATOM orchidWin::WndCls::registerRaw()
{
	WNDCLASS wc = get();
	return RegisterClass(&wc);
}

bool orchidWin::WndCls::registerWithCheck()
{
	ATOM res = registerRaw();
	if (res)
		return true;

	DWORD err = GetLastError();
	wstring errText = L"There is an error found by orchidWin library.\n";
	errText += format(L"Error code: {}\n", err);
	errText += L"Where: orchidWin::WndCls::registerWithCheck()\n";
	errText += format(L"className: {}", className);

	// 不抛出错误，只是弹出问题弹窗
	MsgBox mb(L"An error found", errText);
	mb.setIconError();
	mb.show();

	return false;
}

HWND Layout::create()
{
	for (auto& a : items)
	{
		a->create();
	}

	return nullptr; // 非CreateWindow所创，没有
}

Wnd::Wnd(HINSTANCE hIns)
	:hIns{ hIns }
{
	x = y = width = height = cwUseDefault;

	// 初始消息的绑定
	on(WndMsg::destroy, &Wnd::onDestroy);
	on(WndMsg::command, &Wnd::onCommand);
	on(WndMsg::notify, &Wnd::onNotify);
}

HWND Wnd::create()
{
	// hWnd将在消息 WM_NCCREATE 时得到，在CreateWindowEx这里得到hWnd太晚了，很多消息已经处理完毕
	CreateWindowEx(exStyle, clsName.c_str(), wndName.c_str(), style,
		x, y, width, height, parent, menu, hIns, param);
	return hWnd;
}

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

	if(hCtrl)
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