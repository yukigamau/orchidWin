module;

#include <Windows.h>

export module orchidWin.wndMsg;

import std;

using std::uint32_t, std::uint64_t;

export namespace orchidWin
{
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

		mouseWheel = WM_MOUSEWHEEL,

		xBtnDown = WM_XBUTTONDOWN,
		xBtnUp = WM_XBUTTONUP,
		xBtnDblClk = WM_XBUTTONDBLCLK,

		mouseHWheel = WM_MOUSEHWHEEL,

		mouseLast = WM_MOUSELAST,

		parentNotify = WM_PARENTNOTIFY,
		enterMenuLoop = WM_ENTERMENULOOP,
		exitMenuLoop = WM_EXITMENULOOP,

		nextMenu = WM_NEXTMENU,
		sizing = WM_SIZING,
		captureChanged = WM_CAPTURECHANGED,
		moving = WM_MOVING,

		powerBroadcast = WM_POWERBROADCAST,

		deviceChange = WM_DEVICECHANGE,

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

	LRESULT onDefault(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		return DefWindowProc(hWnd, uMsg, wParam, lParam);
	}

	namespace command
	{
		enum class Button
		{
			clicked = BN_CLICKED,
			paint = BN_PAINT,
			hilite = BN_HILITE,
			unhilite = BN_UNHILITE,
			disable = BN_DISABLE,
			dblClk = BN_DBLCLK,
			pushed = BN_PUSHED,
			unpushed = BN_UNPUSHED,
			setFocus = BN_SETFOCUS,
			killFocus = BN_KILLFOCUS,
		};
	}

	using CmdWithCode = std::uint64_t;
	CmdWithCode makeCmdWithCode(int id, int code)noexcept
	{
		return (std::uint64_t(id) << 32) | std::uint32_t(code);
	}
	CmdWithCode makeCmdWithCode(int id, UINT code)noexcept
	{
		return (std::uint64_t(id) << 32) | std::uint64_t(code);
	}
}