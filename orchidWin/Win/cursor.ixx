module;

#include <Windows.h>

export module orchidWin.cursor;

import std;
using std::wstring;

export namespace orchidWin
{
	class Cursor
	{
		LPWSTR name;
		HINSTANCE hIns;
		HCURSOR hCur = nullptr;

	public:
		Cursor(const LPWSTR& name = IDC_ARROW, HINSTANCE hIns = nullptr) :name{ name }, hIns{ hIns } {};

	public:
		static constexpr LPWSTR arrow		= IDC_ARROW;
		static constexpr LPWSTR ibeam		= IDC_IBEAM;
		static constexpr LPWSTR wait		= IDC_WAIT;
		static constexpr LPWSTR cross		= IDC_CROSS;
		static constexpr LPWSTR upArrow		= IDC_UPARROW;
		static constexpr LPWSTR size		= IDC_SIZE;
		static constexpr LPWSTR icon		= IDC_ICON;
		static constexpr LPWSTR sizenwse	= IDC_SIZENWSE;
		static constexpr LPWSTR sizenesw	= IDC_SIZENESW;
		static constexpr LPWSTR sizewe		= IDC_SIZEWE;
		static constexpr LPWSTR sizens		= IDC_SIZENS;
		static constexpr LPWSTR sizesAll	= IDC_SIZEALL;
		static constexpr LPWSTR no			= IDC_NO;
		static constexpr LPWSTR hand		= IDC_HAND;
		static constexpr LPWSTR appStarting	= IDC_APPSTARTING;
		static constexpr LPWSTR help		= IDC_HELP;
		static constexpr LPWSTR pin			= IDC_PIN;
		static constexpr LPWSTR person		= IDC_PERSON;
	
	public:
		HCURSOR get();
		void set(const LPWSTR& name) { this->name = name; hCur = LoadCursor(hIns, name); }
		void setHIns(HINSTANCE hIns) { this->hIns = hIns; }
		void set(const LPWSTR& name, HINSTANCE hIns);
	};
}

using orchidWin::Cursor;

HCURSOR orchidWin::Cursor::get()
{
	if (hCur)
		return hCur;
	else
		return hCur = LoadCursor(hIns, name);
}

void Cursor::set(const LPWSTR& name, HINSTANCE hIns)
{
	setHIns(hIns);
	set(name);
}