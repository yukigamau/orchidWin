module;

#include <Windows.h>

export module orchidWin_wnd;

import std;
import orchidWin_clsStyle;
import orchidWin_cursor;
import orchidWin_hinstance;
import orchidWin_icon;
import orchidWin_messageBox;
using std::wstring;
using std::format;
using orchidWin::ClsStyle, orchidWin::Cursor, orchidWin::MsgBox;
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
		ATOM registerRaw() { RegisterClass(&get()); }
		bool registerWithCheck();
	};
}

using orchidWin::WndCls;

WndCls::WndCls(WNDPROC lpfnWndProc)
	:style{ ClsStyle::vRedraw | ClsStyle::hRedraw | ClsStyle::dblClks }, lpfnWndProc{ lpfnWndProc },
	cbClsExtra{ 0 }, cbWndExtra{ 0 }, icon{ L"" }, hbrBackground{ nullptr }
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

bool orchidWin::WndCls::registerWithCheck()
{
	ATOM res = registerRaw();
	if (res)
		return true;

	DWORD err = GetLastError();
	wstring errText = L"There is an error found by orchidWin library.\n";
	errText += format(L"Error code: {}\n", err);
	errText += L"Where: orchidWin::WndCls::registerWithCheck()";

	MsgBox mb(L"An error found", errText);
	mb.setIconError();
	mb.show();

	return false;
}
