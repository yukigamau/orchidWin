#include <Windows.h>
import orchidWin;
import std;
import MyApp;

using std::wstring;
using orchidWin::MsgBox;

int CALLBACK WinMain(
    _In_ HINSTANCE hIns,
    _In_opt_ HINSTANCE hPreIns,
    _In_ LPSTR lpCmdLine,
    _In_ int ncmdshow)
{
    Example::MyApp myApp;

    using orchidWin::WinError;
    auto res = myApp.createMutex(L"Local\\IrisWin.Example.SingleInstance");

    switch (res)
    {
    case WinError::success:
        do
        {
            wstring title = L"创建命名互斥体返回值";
            wstring text = L"创建命名互斥体成功";
            MsgBox mb(title, text);
            mb.setIconInformation();
            mb.show();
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

    return 0;
}