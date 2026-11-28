#include <Windows.h>
import orchidWin;
import std;
import MyApp;

#include "check.h"

using std::wstring;
using orchidWin::MsgBox;

int CALLBACK WinMain(
    _In_ HINSTANCE hIns,
    _In_opt_ HINSTANCE hPreIns,
    _In_ LPSTR lpCmdLine,
    _In_ int ncmdshow)
{
    orchidWin::openHD();

    Example::MyApp myApp;

    using orchidWin::WinError;
    auto res = myApp.createMutex(L"Local\\IrisWin.Example.SingleInstance");

    checkMutexRes(res);
    checkHD(nullptr); // 由于没有创建窗口，应当是输出0的

    return 0;
}