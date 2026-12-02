module;

#include <Windows.h>
#include <CommCtrl.h>

export module orchidWin_wnd;

import std;
import orchidWin_brush;
import orchidWin_clsStyle;
import orchidWin_cursor;
import orchidWin_hinstance;
import orchidWin_icon;
import orchidWin_messageBox;
using std::wstring;
using std::format;
using orchidWin::ClsStyle, orchidWin::Cursor, orchidWin::MsgBox, orchidWin::StockBrush;
using orchidWin::getHIns;

export namespace orchidWin
{
	// 窗口类
	class WndCls
	{
		ClsStyle style;
		WNDPROC lpfnWndProc;
		int cbClsExtra;
		int cbWndExtra;
		Icon icon;
		Cursor cursor;
		HBRUSH hbrBackground;
		wstring menuName;
		wstring className;

	public:
		WndCls(WNDPROC lpfnWndProc);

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

	// 在Win32编程中，Wnd不一定是窗口，也可以是一个控件
	// 或者说Win32中，所见多为窗口
	// 默认为一个OVERLAPPEDWINDOW，默认大小、默认位置
	class Wnd
	{
		DWORD exStyle = 0;
		wstring clsName;
		wstring wndName;
		DWORD style = (DWORD)WndClsWnd::overLappedWin;
		int x = CW_USEDEFAULT;
		int y = CW_USEDEFAULT;
		int width = CW_USEDEFAULT;
		int height = CW_USEDEFAULT;
		HWND parent = nullptr;
		HMENU menu = nullptr;
		HINSTANCE hIns;
		LPVOID param = nullptr;

		HWND hWnd = nullptr;

	public:
		Wnd(HINSTANCE hIns) :hIns{ hIns } {}

	public:
		HWND create();

	public:
		void setExStyle(DWORD exStyle) { this->exStyle = exStyle; }
		void setclsName(const wstring& clsName) { this->clsName = clsName; }
		void setWndName(const wstring& wndName) { this->wndName = wndName; }
		void setStyle(DWORD style) { this->style = style; }
		void setX(int x) { this->x = x; }
		void setY(int y) { this->y = y; }
		void setPos(POINT pos) { x = pos.x, y = pos.y; }
		void setWidth(int width) { this->width = width; }
		void setHeight(int height) { this->height = height; }
		void setSize(SIZE size) { width = size.cx, height = size.cy; }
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
		auto getX()const { return x; }
		auto getY()const { return y; }
		auto getPos()const { return POINT{ x,y }; }
		auto getWidth()const { return width; }
		auto getHeight()const { return height; }
		auto getSizes()const { return SIZE{ width,height }; }
		auto getParent()const { return parent; }
		auto getMenu()const { return menu; }
		auto getHIns()const { return hIns; }
		auto getParam()const { return param; }
		auto getHWnd()const { return hWnd; }
	};
}

using orchidWin::Wnd, orchidWin::WndCls;

WndCls::WndCls(WNDPROC lpfnWndProc)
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

HWND Wnd::create()
{
	hWnd = CreateWindowEx(exStyle, clsName.c_str(), wndName.c_str(), style,
		x, y, width, height, parent, menu, hIns, param);
	return hWnd;
}