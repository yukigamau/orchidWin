#include "check.h"

import orchidWin;

using orchidWin::CommCtrlCode, orchidWin::DialogBoxCommand, orchidWin::MsgBox, orchidWin::WinError;
using orchidWin::enableCommCtrl;
using std::wstring;
using std::format;

void checkCommCtrl()
{
	if (enableCommCtrl(CommCtrlCode::standard))
	{
		MsgBox mb(L"启用现代控件", L"成功，但是实际上CommCtrlCode::standard往往由清单文件自动开启");
		mb.show();
	}
	else
	{
		DWORD err = GetLastError();
		MsgBox mb(L"启用现代控件", format(L"启用失败，错误代码：{}", err));
		mb.show();
	}
}

void checkDialogBoxCommand(DialogBoxCommand dbc)
{
	wstring msgBoxTitle = L"对话框返回值";

	if (dbc == DialogBoxCommand::yes)
	{
		MsgBox mb(msgBoxTitle, L"你选择的是IDYES");
		mb.show();
	}
	else if (dbc == DialogBoxCommand::ok)
	{
		MsgBox mb(msgBoxTitle, L"你选择的是IDOK");
		mb.setBtnYesNo();
		mb.show();
	}
	else
	{
		MsgBox mb(msgBoxTitle, L"你选择的是其他ID");
		mb.show();
	}
}

void checkMutexRes(orchidWin::WinError res)
{
	switch (res)
	{
	case WinError::success:
		do
		{
			wstring title = L"创建命名互斥体返回值";
			wstring text = L"创建命名互斥体成功";
			MsgBox mb(title, text);
			mb.setIconInformation();
			auto res = mb.show();
			checkDialogBoxCommand(res);
		} while (0);
		break;

	case WinError::already_exists:
		do
		{
			wstring title = L"创建命名互斥体返回值";
			wstring text = L"创建命名互斥体失败，已存在同名命名互斥体体";
			MsgBox mb(title, text);
			mb.setIconError();
			mb.show();
		} while (0);
		break;

	case WinError::invalid_handle:
		do
		{
			wstring title = L"创建命名互斥体返回值";
			wstring text = L"创建命名互斥体失败，命名互斥体不合法，请检查是否有其他类型的资源占用此名";
			MsgBox mb(title, text);
			mb.setIconWarning();
			mb.show();
		} while (0);
		break;

	default:
		do
		{
			wstring title = L"创建命名互斥体返回值";
			wstring text = L"创建命名互斥体失败，出现未知错误";
			MsgBox mb(title, text);
			mb.setIconQuestion();
			mb.show();
		} while (0);
	}
}

void checkHD(HWND hWnd)
{
	using namespace orchidWin;

	int dpi = getDpi(hWnd);
	wstring title = L"检查高清适配";
	wstring text = format(L"当前DPI：{}", dpi);
	MsgBox mb(title, text);
	mb.show();
}
