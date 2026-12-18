module;

#include <Windows.h>

export module orchidWin.cmdShow;

export namespace orchidWin
{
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
}