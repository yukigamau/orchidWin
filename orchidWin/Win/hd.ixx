module;

#include <Windows.h>

export module orchidWin_hd;

export namespace orchidWin
{
    constexpr int N_DEFAULT_DPI = 96;
    constexpr double LF_DEFAULT_DPI = 96.0;

	// 可以使用此函数，但是一般建议使用manifest.xml声明高清化
	bool openHD(){ return SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2); }

    int getDeviceCaps(HWND hWnd);
	UINT getDpi(HWND hWnd) { return GetDpiForWindow(hWnd); }
	UINT getDpiCompat(HWND hWnd);
	double getDpiScale(HWND hWnd) { return getDpi(hWnd) / LF_DEFAULT_DPI; }
	int mulDiv(int size, HWND hWnd) { return MulDiv(size, getDpi(hWnd), N_DEFAULT_DPI); }
	int mulDiv(int size, int dpi) { return MulDiv(size, dpi, N_DEFAULT_DPI); }
}

int orchidWin::getDeviceCaps(HWND hWnd)
{
    HDC hdc = GetDC(hWnd);
    int dpi = GetDeviceCaps(hdc, LOGPIXELSX);
    ReleaseDC(hWnd, hdc);
    return dpi;
}

#pragma region getDpiCompat
typedef UINT(WINAPI* PFN_GetDpiForWindow)(HWND);

PFN_GetDpiForWindow getPGetDpiForWindow()
{
    HMODULE hUser32 = GetModuleHandleW(L"user32.dll");
    if (!hUser32) return nullptr;
    return (PFN_GetDpiForWindow)GetProcAddress(hUser32, "GetDpiForWindow");
}

UINT orchidWin::getDpiCompat(HWND hWnd)
{
    // 只查一次，之后复用；C++11 保证局部 static 初始化线程安全
    static PFN_GetDpiForWindow pGetDpiForWindow = getPGetDpiForWindow();

    if (pGetDpiForWindow)
    {
        UINT dpi = pGetDpiForWindow(hWnd);
        if (dpi != 0) return dpi;   // 0 表示失败，继续走回退
    }

    // 老系统（或新系统上调用失败）回退：取系统 DPI
    int dpi = getDeviceCaps(hWnd);
    if (dpi)
        return dpi;

    return 0;                      // 最后确定失败
}

#pragma endregion