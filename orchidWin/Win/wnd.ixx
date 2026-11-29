module;

#include <Windows.h>

export module orchidWin_wnd;

import std;
using std::wstring;

export namespace orchidWin
{
	// 窗口类
	class WndCls
	{
		UINT style;
		WNDPROC lpfnWndProc;
		int cbClsExtra;
		int cbWndExtra;
		HANDLE hIns;
		HICON hIcon;
		HCURSOR hCursor;
		HBRUSH hbrBackground;
		wstring menuName;
		wstring classNames;
	};
}