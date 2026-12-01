module;

#include <Windows.h>
#include <CommCtrl.h>

#pragma comment(lib, "Comctl32.lib")

export module orchidWin_commCtrl;

export namespace orchidWin
{
	enum class CommCtrlCode: DWORD
	{
		listView = ICC_LISTVIEW_CLASSES,
		treeView = ICC_TREEVIEW_CLASSES,
		bar = ICC_BAR_CLASSES,
		tab = ICC_TAB_CLASSES,
		upDown = ICC_UPDOWN_CLASS,
		progress = ICC_PROGRESS_CLASS,
		hotKey = ICC_HOTKEY_CLASS,
		animate = ICC_ANIMATE_CLASS,
		win95 = ICC_WIN95_CLASSES,
		date = ICC_DATE_CLASSES,
		userEx = ICC_USEREX_CLASSES,
		cool = ICC_COOL_CLASSES,
		internet = ICC_INTERNET_CLASSES,
		pageScroller = ICC_PAGESCROLLER_CLASS,
		nativeFntCtl = ICC_NATIVEFNTCTL_CLASS,
		standard = ICC_STANDARD_CLASSES,
		link = ICC_LINK_CLASS,
	};

	bool enableCommCtrl(CommCtrlCode code)
	{
		INITCOMMONCONTROLSEX icex;
		icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
		icex.dwICC = DWORD(code); // 按需指定
		return InitCommonControlsEx(&icex);
	}
}