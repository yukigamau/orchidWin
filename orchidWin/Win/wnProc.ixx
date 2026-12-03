module;

#include <Windows.h>

export module orchidWin.wndProc;

export namespace orchidWin
{
	// LRESULT proc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	using WndProc = WNDPROC;
}