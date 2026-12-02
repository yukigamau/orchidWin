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

	// 在Win32编程中，Window不一定是窗口，也可以是一个控件
	// 或者说Win32中，所见多为窗口
	class Window
	{
		DWORD exStyle = 0;
		wstring clsName;
		wstring wndName;
		DWORD style;
		int x;
		int y;
		int width;
		int height;
		HWND parent;
		HMENU menu;
		HINSTANCE hIns;
		LPVOID param;

	public:
		static constexpr DWORD exDlgModalFrame			= WS_EX_DLGMODALFRAME;
		static constexpr DWORD exNoParentNotify			= WS_EX_NOPARENTNOTIFY;
		static constexpr DWORD exTopMost				= WS_EX_TOPMOST;
		static constexpr DWORD exAcceptFiles			= WS_EX_ACCEPTFILES;
		static constexpr DWORD exTransparent			= WS_EX_TRANSPARENT;
		static constexpr DWORD exMdiChild				= WS_EX_MDICHILD;
		static constexpr DWORD exToolWindow				= WS_EX_TOOLWINDOW;
		static constexpr DWORD exWindowEdge				= WS_EX_WINDOWEDGE;
		static constexpr DWORD exClientEdge				= WS_EX_CLIENTEDGE;
		static constexpr DWORD exContextHelp			= WS_EX_CONTEXTHELP;
		static constexpr DWORD exRight					= WS_EX_RIGHT;
		static constexpr DWORD exLeft					= WS_EX_LEFT;
		static constexpr DWORD exRTLReading				= WS_EX_RTLREADING;
		static constexpr DWORD exLTRReading				= WS_EX_LTRREADING;
		static constexpr DWORD exLeftScrollBar			= WS_EX_LEFTSCROLLBAR;
		static constexpr DWORD exRightScrollBar			= WS_EX_RIGHTSCROLLBAR;
		static constexpr DWORD exControlParent			= WS_EX_CONTROLPARENT;
		static constexpr DWORD exStaticEdge				= WS_EX_STATICEDGE;
		static constexpr DWORD exAppWindow				= WS_EX_APPWINDOW;
		static constexpr DWORD exOverLappedWindow		= WS_EX_OVERLAPPEDWINDOW;
		static constexpr DWORD exPaletteWindow			= WS_EX_PALETTEWINDOW;
		static constexpr DWORD exLayered				= WS_EX_LAYERED;
		static constexpr DWORD exNoInheritLayout		= WS_EX_NOINHERITLAYOUT;
		static constexpr DWORD exNoRedirectionBitmap	= WS_EX_NOREDIRECTIONBITMAP;
		static constexpr DWORD exLayoutRTL				= WS_EX_LAYOUTRTL;
		static constexpr DWORD exComposited				= WS_EX_COMPOSITED;
		static constexpr DWORD exNoActivate				= WS_EX_NOACTIVATE;

	public:
		static constexpr wchar_t clsButton[]		= WC_BUTTON;
		static constexpr wchar_t clsComboBox[]		= WC_COMBOBOX;
		static constexpr wchar_t clsEdit[]			= WC_EDIT;
		static constexpr wchar_t clsListBox[]		= WC_LISTBOX;
		static constexpr wchar_t clsMdiClient[]		= L"MDIClient";
		static constexpr wchar_t clsScrollBar[]		= WC_SCROLLBAR;
		static constexpr wchar_t clsStatic[]		= WC_STATIC;

		static constexpr wchar_t clscAnimate[]		= ANIMATE_CLASS;
		static constexpr wchar_t clscDateTimePick[]	= DATETIMEPICK_CLASS;
		static constexpr wchar_t clscHotKey[]		= HOTKEY_CLASS;
		static constexpr wchar_t clscLink[]			= WC_LINK;
		static constexpr wchar_t clscMonthCal[]		= MONTHCAL_CLASS;
		static constexpr wchar_t clscProgress[]		= PROGRESS_CLASS;
		static constexpr wchar_t clscRebarName[]	= REBARCLASSNAME;
		static constexpr wchar_t clscStatusName[]	= STATUSCLASSNAME;
		static constexpr wchar_t clscToolBarName[]	= TOOLBARCLASSNAME;
		// 随 ICC_BAR_CLASSES、ICC_TAB_CLASSES 等标志一起被自动注册
		static constexpr wchar_t clscToolTips[]		= TOOLTIPS_CLASS;
		static constexpr wchar_t clscTrackBar[]		= TRACKBAR_CLASS;
		static constexpr wchar_t clscUpDown[]		= UPDOWN_CLASS;
		// 由 ICC_LISTVIEW_CLASSES 一并注册
		static constexpr wchar_t clscHeader[]		= WC_HEADER;
		static constexpr wchar_t clscListView[]		= WC_LISTVIEW;
		static constexpr wchar_t clscTabCtrl[]		= WC_TABCONTROL;
		static constexpr wchar_t clscTreeView[]		= WC_TREEVIEW;
		static constexpr wchar_t clscIPAddr[]		= WC_IPADDRESS;
		static constexpr wchar_t clscPageScroller[] = WC_PAGESCROLLER;

	public:
		static constexpr DWORD wsOverLapped		= WS_OVERLAPPED;
		static constexpr DWORD wsPopup			= WS_POPUP;
		static constexpr DWORD wsChild			= WS_CHILD;
		static constexpr DWORD wsMinimize		= WS_MINIMIZE;
		static constexpr DWORD wsVisible		= WS_VISIBLE;
		static constexpr DWORD wsDisabled		= WS_DISABLED;
		static constexpr DWORD wsClipSiblings	= WS_CLIPSIBLINGS;
		static constexpr DWORD wsClipChildren	= WS_CLIPCHILDREN;
		static constexpr DWORD wsMaximize		= WS_MAXIMIZE;
		static constexpr DWORD wsCaption		= WS_CAPTION;
		static constexpr DWORD wsBorder			= WS_BORDER;
		static constexpr DWORD wsDlgFrame		= WS_DLGFRAME;
		static constexpr DWORD wsVScroll		= WS_VSCROLL;
		static constexpr DWORD wsHScroll		= WS_HSCROLL;
		static constexpr DWORD wsSysMenu		= WS_SYSMENU;
		static constexpr DWORD wsThickFrame		= WS_THICKFRAME;
		static constexpr DWORD wsGroup			= WS_GROUP;
		static constexpr DWORD wsTabStop		= WS_TABSTOP;
		static constexpr DWORD wsMinimizeBox	= WS_MINIMIZEBOX;
		static constexpr DWORD wsMaximizeBox	= WS_MAXIMIZEBOX;
		static constexpr DWORD wsTiled			= WS_TILED;
		static constexpr DWORD wsIconic			= WS_ICONIC;
		static constexpr DWORD wsSizeBox		= WS_SIZEBOX;
		static constexpr DWORD wsTiledWindow	= WS_TILEDWINDOW;
	};
}

using orchidWin::WndCls;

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
