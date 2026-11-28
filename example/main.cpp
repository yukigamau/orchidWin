#include <Windows.h>
import orchidWin;
import MyApp;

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
        } while (0);
        break;

    case WinError::already_exists:
        do
        {
        } while (0);
        break;

    case WinError::invalid_handle:
        do
        {
        } while (0);
        break;

    default:
        do
        {
        } while (0);
    }

    return 0;
}