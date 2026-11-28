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
    Example::MyApp myApp;

    using orchidWin::WinError;
    auto res = myApp.createMutex(L"Local\\IrisWin.Example.SingleInstance");

    checkMutexRes(res);

    return 0;
}