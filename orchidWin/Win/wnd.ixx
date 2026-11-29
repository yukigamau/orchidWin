module;

#include <Windows.h>

export module orchidWin_wnd;

import std;
import orchidWin_clsStyle;
import orchidWin_cursor;
import orchidWin_hinstance;
import orchidWin_icon;
using std::wstring;
using orchidWin::ClsStyle, orchidWin::Cursor;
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
	};
}

using orchidWin::WndCls;

WndCls::WndCls(WNDPROC lpfnWndProc)
	:style{ ClsStyle::vRedraw | ClsStyle::hRedraw | ClsStyle::dblClks }, lpfnWndProc{ lpfnWndProc },
	cbClsExtra{ 0 }, cbWndExtra{ 0 }, icon{ L"" }, hbrBackground{ nullptr }
{

}