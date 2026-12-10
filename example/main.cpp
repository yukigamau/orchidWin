#include <Windows.h>
#include "check.h"
import orchidWin;
import std;
import MyApp;

using std::wstring;
using std::format;
using orchidWin::MsgBox, orchidWin::WinError;

int CALLBACK WinMain(
    _In_ HINSTANCE hIns,
    _In_opt_ HINSTANCE hPreIns,
    _In_ LPSTR lpCmdLine,
    _In_ int ncmdshow)
{
    orchidWin::openHD();

    //checkCommCtrl();

    Example::MyApp myApp;

    auto res = myApp.createMutex(L"Local\\IrisWin.Example.SingleInstance");

    //checkMutexRes(res);
    //checkHD(nullptr); // 由于没有创建窗口，应当是输出0的

    myApp.create();
    myApp.run();
}