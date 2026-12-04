module;

#include <windows.h>

export module orchidWin_icon;

import std;
import orchidWin_hinstance;

using std::wstring;
using orchidWin::getHIns;

export namespace orchidWin
{
	class Icon
	{
		wstring name;

	public:
		Icon(const wstring& name = L"") :name{name} {}

	public:
		HICON get() { return LoadIcon(getHIns(), name.c_str()); }
	};
}