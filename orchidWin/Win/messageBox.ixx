module;

#include <Windows.h>

export module orchidWin_messageBox;

import std;
using std::wstring;

export namespace orchidWin
{
	// MessageBox是一个函数，无法使用这个名字当类名
	export class MsgBox
	{
		HWND hWnd;
		wstring title;
		wstring text;
		UINT type;

	public:
		// 默认非阻塞，无父窗口，只有一个确定按钮，无图标
		MsgBox(const wstring& title, const wstring& text);

	public:
		void setIconNull() { type = 0; }
		void setIconExclamation() { type |= MB_ICONEXCLAMATION; }
		void setIconWarning() { type |= MB_ICONWARNING; }
		void setIconInformation() { type |= MB_ICONINFORMATION; }
		void setIconAsterisk() { type |= MB_ICONASTERISK; }
		void setIconQuestion() { type |= MB_ICONQUESTION; }
		void setIconStop() { type |= MB_ICONSTOP; }
		void setIconError() { type |= MB_ICONERROR; }
		void setIconHand() { type |= MB_ICONHAND; }

	public:
		int show();
	};
}

using orchidWin::MsgBox;

orchidWin::MsgBox::MsgBox(const wstring& title, const wstring& text)
	:hWnd{ nullptr }, title{ title }, text{ text }, type{ 0 }
{

}

int orchidWin::MsgBox::show()
{
	return MessageBox(hWnd, text.c_str(), title.c_str(), type);
}
