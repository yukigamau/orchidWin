module;

#include <Windows.h>
#include <CommCtrl.h>

export module orchidWin.wnd;

import std;
import orchidWin_brush;
import orchidWin_clsStyle;
import orchidWin_cursor;
import orchidWin_hinstance;
import orchidWin_icon;
import orchidWin_messageBox;
import orchidWin.wndProc;

using std::wstring;
using std::format;
using orchidWin::ClsStyle, orchidWin::Cursor, orchidWin::MsgBox, orchidWin::StockBrush, orchidWin::WndProc;
using orchidWin::getHIns;

export namespace orchidWin
{
	// 窗口类
	class WndCls
	{
		ClsStyle style;
		WndProc lpfnWndProc;
		int cbClsExtra;
		int cbWndExtra;
		Icon icon;
		Cursor cursor;
		HBRUSH hbrBackground;
		wstring menuName;
		wstring className;

	public:
		WndCls(WndProc lpfnWndProc);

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

	enum class WndMsg
	{
		null = WM_NULL,
		create = WM_CREATE,
		destroy = WM_DESTROY,
		move = WM_MOVE,
		size = WM_SIZE,

		activate = WM_ACTIVATE,
		setFocus = WM_SETFOCUS,
		killFocus = WM_KILLFOCUS,
		enable = WM_ENABLE,
		setRedraw = WM_SETREDRAW,
		setText = WM_SETTEXT,
		getText = WM_GETTEXT,
		getTextLength = WM_GETTEXTLENGTH,
		paint = WM_PAINT,
		close = WM_CLOSE,

		queryEndSession = WM_QUERYENDSESSION,
		queryOpen = WM_QUERYOPEN,
		endSession = WM_ENDSESSION,

		quit = WM_QUIT,
		eraseBkgnd = WM_ERASEBKGND,
		sysColorChange = WM_SYSCOLORCHANGE,
		showWnd = WM_SHOWWINDOW,
		winIniChange = WM_WININICHANGE,

		settingChange = WM_SETTINGCHANGE,

		devModeChange = WM_DEVMODECHANGE,
		activateApp = WM_ACTIVATEAPP,
		fontChange = WM_FONTCHANGE,
		timeChange = WM_TIMECHANGE,
		cancelMode = WM_CANCELMODE,
		setCursor = WM_SETCURSOR,
		mouseActivate = WM_MOUSEACTIVATE,
		childActivate = WM_CHILDACTIVATE,
		queueSync = WM_QUEUESYNC,

		getMinMaxInfo = WM_GETMINMAXINFO,

		paintIcon = WM_PAINTICON,
		iconEraseBkgnd = WM_ICONERASEBKGND,
		nextDlgCtl = WM_NEXTDLGCTL,
		spoolerStatus = WM_SPOOLERSTATUS,
		drawItem = WM_DRAWITEM,
		measureItem = WM_MEASUREITEM,
		delItem = WM_DELETEITEM,
		vKeyToItem = WM_VKEYTOITEM,
		charToItem = WM_CHARTOITEM,
		setFont = WM_SETFONT,
		getFont = WM_GETFONT,
		setHotKey = WM_SETHOTKEY,
		getHotKey = WM_GETHOTKEY,
		queryDragIcon = WM_QUERYDRAGICON,
		compareItem = WM_COMPAREITEM,

		getObj = WM_GETOBJECT,

		compacting = WM_COMPACTING,
		commNotify = WM_COMMNOTIFY,
		wndPosChanging = WM_WINDOWPOSCHANGING,
		wndPosChanged = WM_WINDOWPOSCHANGED,

		power = WM_POWER,

		copyData = WM_COPYDATA,
		cancelJournal = WM_CANCELJOURNAL,

		notify = WM_NOTIFY,
		inputLangChangeRequest = WM_INPUTLANGCHANGEREQUEST,
		inputLangChange = WM_INPUTLANGCHANGE,
		tCard = WM_TCARD,
		help = WM_HELP,
		userChanged = WM_USERCHANGED,
		notifyFormat = WM_NOTIFYFORMAT,

		contextMenu = WM_CONTEXTMENU,
		styleChanging = WM_STYLECHANGING,
		styleChanged = WM_STYLECHANGED,
		displayChange = WM_DISPLAYCHANGE,
		getIcon = WM_GETICON,
		setIcon = WM_SETICON,
		
		ncCreate = WM_NCCREATE,
		ncDestroy = WM_NCDESTROY,
		ncCalSize = WM_NCCALCSIZE,
		ncHitTest = WM_NCHITTEST,
		ncPaint = WM_NCPAINT,
		ncActivate = WM_NCACTIVATE,
		getDlgCode = WM_GETDLGCODE,
		
		syncPaint = WM_SYNCPAINT,
		
		ncMouseMove = WM_NCMOUSEMOVE,
		ncLBtnDown = WM_NCLBUTTONDOWN,
		ncLBtnUp = WM_NCLBUTTONUP,
		ncLBtnDblClk = WM_NCLBUTTONDBLCLK,
		ncRBtnDown = WM_NCRBUTTONDOWN,
		ncRBtnUp = WM_NCRBUTTONUP,
		ncRBtnDblClk = WM_NCRBUTTONDBLCLK,
		ncMBtnDown = WM_NCMBUTTONDOWN,
		ncMBtnUp = WM_NCMBUTTONUP,
		ncMBtnDblClk = WM_NCMBUTTONDBLCLK,
		
		ncXBtnDown = WM_NCXBUTTONDOWN,
		ncXBtnUp = WM_NCXBUTTONUP,
		ncXbtnDblClk = WM_NCXBUTTONDBLCLK,
		
		inputDeviceChange = WM_INPUT_DEVICE_CHANGE,
		
		input = WM_INPUT,
		
		keyFirst = WM_KEYFIRST,
		keyDown = WM_KEYDOWN,
		keyup = WM_KEYUP,
		char_ = WM_CHAR,
		deadChar = WM_DEADCHAR,
		sysKeyDown = WM_SYSKEYDOWN,
		sysKeyUp = WM_SYSKEYUP,
		sysChar = WM_SYSCHAR,
		sysDeadChar = WM_SYSDEADCHAR,
		
		uniChar = WM_UNICHAR,
		keyLast = WM_KEYLAST,
		
		imeStartComposition = WM_IME_STARTCOMPOSITION,
		imeEndComposition = WM_IME_ENDCOMPOSITION,
		imeComposition = WM_IME_COMPOSITION,
		imeKeyLast = WM_IME_KEYLAST,
		
		initDialog = WM_INITDIALOG,
		command = WM_COMMAND,
		sysCommand = WM_SYSCOMMAND,
		timer = WM_TIMER,
		hScroll = WM_HSCROLL,
		vScroll = WM_VSCROLL,
		initMenu = WM_INITMENU,
		initMenuPopup = WM_INITMENUPOPUP,
		
		gesture = WM_GESTURE,
		gestureNotify = WM_GESTURENOTIFY,
		
		menuSelect = WM_MENUSELECT,
		menuChar = WM_MENUCHAR,
		enterIdle = WM_ENTERIDLE,
		
		menuRBtnUp = WM_MENURBUTTONUP,
		menuDrag = WM_MENUDRAG,
		menuGetObj = WM_MENUGETOBJECT,
		uninitMenuPopup = WM_UNINITMENUPOPUP,
		menuCommand = WM_MENUCOMMAND,
		
		changeUIState = WM_CHANGEUISTATE,
		updateUIState = WM_UPDATEUISTATE,
		queryUIState = WM_QUERYUISTATE,
		
		ctlColorMsgBox = WM_CTLCOLORMSGBOX,
		ctlColorEdit = WM_CTLCOLOREDIT,
		ctlColorListBox = WM_CTLCOLORLISTBOX,
		ctlColorBtn = WM_CTLCOLORBTN,
		ctlColorDlg = WM_CTLCOLORDLG,
		ctlColorScrollBar = WM_CTLCOLORSCROLLBAR,
		ctlColorStatic = WM_CTLCOLORSTATIC,
		mn_getHMenu = MN_GETHMENU,
		
		mouseFirst = WM_MOUSEFIRST,
		mouseMove = WM_MOUSEMOVE,
		lBtnDown = WM_LBUTTONDOWN,
		lBtnUp = WM_LBUTTONUP,
		lBtnDblClk = WM_LBUTTONDBLCLK,
		rBtnDown = WM_RBUTTONDOWN,
		rBtnUp = WM_RBUTTONUP,
		rBtnDblClk = WM_RBUTTONDBLCLK,
		mBtnDown = WM_MBUTTONDOWN,
		mBtnUp = WM_MBUTTONUP,
		mBtnDblClk = WM_MBUTTONDBLCLK,

		mouseWheel=WM_MOUSEWHEEL,

		xBtnDown=WM_XBUTTONDOWN,
		xBtnUp=WM_XBUTTONUP,
		xBtnDblClk=WM_XBUTTONDBLCLK,

		mouseHWheel=WM_MOUSEHWHEEL,

		mouseLast=WM_MOUSELAST,

		parentNotify = WM_PARENTNOTIFY,
		enterMenuLoop = WM_ENTERMENULOOP,
		exitMenuLoop = WM_EXITMENULOOP,

		nextMenu = WM_NEXTMENU,
		sizing = WM_SIZING,
		captureChanged = WM_CAPTURECHANGED,
		moving = WM_MOVING,

		powerBroadcast = WM_POWERBROADCAST,

		deviceChange=WM_DEVICECHANGE,

		mdiCreate = WM_MDICREATE,
		mdiDestroy = WM_MDIDESTROY,
		mdiActivate = WM_MDIACTIVATE,
		mdiRestore = WM_MDIRESTORE,
		mdiNext = WM_MDINEXT,
		mdiMaximize = WM_MDIMAXIMIZE,
		mdiTile = WM_MDITILE,
		mdiCascade = WM_MDICASCADE,
		mdiIconArrange = WM_MDIICONARRANGE,
		mdiGetActive = WM_MDIGETACTIVE,

		mdiSetMenu = WM_MDISETMENU,
		enterSizeMove = WM_ENTERSIZEMOVE,
		exitSizeMove = WM_EXITSIZEMOVE,
		dropFiles = WM_DROPFILES,
		mdiRefreshMenu = WM_MDIREFRESHMENU,

		pointerDeviceChange = WM_POINTERDEVICECHANGE,
		pointerDeviceInRange = WM_POINTERDEVICEINRANGE,
		pointerDeviceOutOfRange = WM_POINTERDEVICEOUTOFRANGE,

		stopInertia = WM_STOPINERTIA,
		endInertia = WM_ENDINERTIA,

		touch = WM_TOUCH,

		ncPointerUpdate = WM_NCPOINTERUPDATE,
		ncPointerDown = WM_NCPOINTERDOWN,
		ncPointerUp = WM_NCPOINTERUP,
		pointerUpdate = WM_POINTERUPDATE,
		pointerDown = WM_POINTERDOWN,
		pointerUp = WM_POINTERUP,
		pointerEnter = WM_POINTERENTER,
		pointerLeave = WM_POINTERLEAVE,
		pointerActivate = WM_POINTERACTIVATE,
		pointerCaptureChanged = WM_POINTERCAPTURECHANGED,
		touchHitTesting = WM_TOUCHHITTESTING,
		pointerWheel = WM_POINTERWHEEL,
		pointerHWheel = WM_POINTERHWHEEL,
		dm_pointerHitTest = DM_POINTERHITTEST,
		pointerRoutedTo = WM_POINTERROUTEDTO,
		pointerRoutedAway = WM_POINTERROUTEDAWAY,
		pointerRoutedReleased = WM_POINTERROUTEDRELEASED,

		imeSetContext = WM_IME_SETCONTEXT,
		imeNotify = WM_IME_NOTIFY,
		imeControl = WM_IME_CONTROL,
		imeCompositionFull = WM_IME_COMPOSITIONFULL,
		imeSelect = WM_IME_SELECT,
		imeChar = WM_IME_CHAR,

		imeRequest = WM_IME_REQUEST,

		imeKeyDown = WM_IME_KEYDOWN,
		imeKeyUp = WM_IME_KEYUP,

		mouseHover = WM_MOUSEHOVER,
		mouseLeave = WM_MOUSELEAVE,

		ncMouseHover = WM_NCMOUSEHOVER,
		ncMouseLeave = WM_NCMOUSELEAVE,

		wtsSessionChange = WM_WTSSESSION_CHANGE,

		tabletFirst = WM_TABLET_FIRST,
		tabletLast = WM_TABLET_LAST,

		dpiChanged = WM_DPICHANGED,

		dpiChangedBeforeParent = WM_DPICHANGED_BEFOREPARENT,
		dpiChangedAfterParent = WM_DPICHANGED_AFTERPARENT,
		getDpiScaledSize = WM_GETDPISCALEDSIZE,

		cut = WM_CUT,
		copy = WM_COPY,
		paste = WM_PASTE,
		clear = WM_CLEAR,
		undo = WM_UNDO,
		renderFormat = WM_RENDERFORMAT,
		renderAllFormats = WM_RENDERALLFORMATS,
		destroyClipboard = WM_DESTROYCLIPBOARD,
		drawClipboard = WM_DRAWCLIPBOARD,
		paintClipboard = WM_PAINTCLIPBOARD,
		vScrollClipboard = WM_VSCROLLCLIPBOARD,
		sizeClipboard = WM_SIZECLIPBOARD,
		askCbFormatName = WM_ASKCBFORMATNAME,
		changeCbChain = WM_CHANGECBCHAIN,
		hScrollClipboard = WM_HSCROLLCLIPBOARD,
		queryNewPalette = WM_QUERYNEWPALETTE,
		paletteIsChanging = WM_PALETTEISCHANGING,
		paletteChanged = WM_PALETTECHANGED,
		hotKey = WM_HOTKEY,

		print = WM_PRINT,
		printClient = WM_PRINTCLIENT,

		appCommand = WM_APPCOMMAND,

		themeChanged = WM_THEMECHANGED,

		clipboardUpdate = WM_CLIPBOARDUPDATE,

		dwmCompositionChanged = WM_DWMCOMPOSITIONCHANGED,
		dwmNcRenderingChanged = WM_DWMNCRENDERINGCHANGED,
		dwmColorizationColorChanged = WM_DWMCOLORIZATIONCOLORCHANGED,
		dwmWndMaxChange = WM_DWMWINDOWMAXIMIZEDCHANGE,

		dwmSendIconicThumbnail = WM_DWMSENDICONICTHUMBNAIL,
		dwmSendIconicLivePreviewBitmap = WM_DWMSENDICONICLIVEPREVIEWBITMAP,

		getTitleBarInfoEx = WM_GETTITLEBARINFOEX,

		handheldFirst = WM_HANDHELDFIRST,
		handheldLast = WM_HANDHELDLAST,

		afxFirst = WM_AFXFIRST,
		afxLast = WM_AFXLAST,

		penWinFirst = WM_PENWINFIRST,
		penWinLast = WM_PENWINLAST,

		app = WM_APP,

		user = WM_USER,
	};

	// 在Win32编程中，Wnd不一定是窗口，也可以是一个控件
	// 或者说Win32中，所见多为窗口
	// 默认为一个OVERLAPPEDWINDOW，默认大小、默认位置
	class Wnd
	{
	protected:
		DWORD exStyle = 0;
		wstring clsName;
		wstring wndName;
		DWORD style = (DWORD)WndClsWnd::overLappedWin;
		int x = cwUseDefault;
		int y = cwUseDefault;
		int width = cwUseDefault;
		int height = cwUseDefault;
		HWND parent = nullptr;
		HMENU menu = nullptr;
		HINSTANCE hIns;
		LPVOID param = this;

		HWND hWnd = nullptr;

	public:
		static constexpr int cwUseDefault = CW_USEDEFAULT;

	public:
		Wnd(HINSTANCE hIns) :hIns{ hIns } {}

	public:
		HWND create();
		bool show(CmdShow cs)noexcept { return ShowWindow(hWnd, (int)cs); }
		bool show(int nCmdShow)noexcept { return ShowWindow(hWnd, nCmdShow); }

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

	public:
		static LRESULT proc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

	public:
		LRESULT onCreate(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	};
}

using orchidWin::Wnd, orchidWin::WndCls;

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

HWND Wnd::create()
{
	// hWnd将在消息 WM_NCCREATE 时得到，在CreateWindowEx这里得到hWnd太晚了，很多消息已经处理完毕
	CreateWindowEx(exStyle, clsName.c_str(), wndName.c_str(), style,
		x, y, width, height, parent, menu, hIns, param);
	return hWnd;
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

LRESULT orchidWin::Wnd::proc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	Wnd* self = getSelf(hWnd, uMsg, lParam);

	switch (uMsg)
	{
	case WM_CREATE:
		return self->onCreate(hWnd, uMsg, wParam, lParam);

	case WM_DESTROY:
		PostQuitMessage(0);
		break;

	default:
		return DefWindowProc(hWnd, uMsg, wParam, lParam);
	}
}
