module;

#include <Windows.h>

export module orchidWin_color;

export namespace orchidWin
{
	class Color
	{
		COLORREF color;

	public:
		// 默认为白色
		Color(COLORREF color = RGB(255, 255, 255)) :color{ color } {}

	public:
		int getR()const { return GetRValue(color); }
		void setR(int r) { color = RGB(r, getG(), getB()); }
		int getG()const { return GetGValue(color); }
		void setG(int g) { color = RGB(getR(), g, getB()); }
		int getB()const { return GetBValue(color); }
		void setB(int b) { color = RGB(getR(), getG(), b); }

		COLORREF get()const { return color; }
		void set(COLORREF color) { this->color = color; }
	};

    enum class SysColor : int
    {
        scrollBar                  = COLOR_SCROLLBAR,              // 0
        background                 = COLOR_BACKGROUND,             // 1
        activeCaption              = COLOR_ACTIVECAPTION,          // 2
        inactiveCaption            = COLOR_INACTIVECAPTION,        // 3
        menu                       = COLOR_MENU,                   // 4
        window                     = COLOR_WINDOW,                 // 5
        windowFrame                = COLOR_WINDOWFRAME,            // 6
        menuText                   = COLOR_MENUTEXT,               // 7
        windowText                 = COLOR_WINDOWTEXT,             // 8
        captionText                = COLOR_CAPTIONTEXT,            // 9
        activeBorder               = COLOR_ACTIVEBORDER,           // 10
        inactiveBorder             = COLOR_INACTIVEBORDER,         // 11
        appWorkspace               = COLOR_APPWORKSPACE,           // 12
        highlight                  = COLOR_HIGHLIGHT,              // 13
        highlightText              = COLOR_HIGHLIGHTTEXT,          // 14
        btnFace                    = COLOR_BTNFACE,                // 15
        btnShadow                  = COLOR_BTNSHADOW,              // 16
        grayText                   = COLOR_GRAYTEXT,               // 17
        btnText                    = COLOR_BTNTEXT,                // 18
        inactiveCaptionText        = COLOR_INACTIVECAPTIONTEXT,    // 19
        btnHighlight               = COLOR_BTNHIGHLIGHT,           // 20
    
        _3dDkShadow                = COLOR_3DDKSHADOW,             // 21
        _3dLight                   = COLOR_3DLIGHT,                // 22
        infoText                   = COLOR_INFOTEXT,               // 23
        infoBk                     = COLOR_INFOBK,                 // 24
    
        hotLight                   = COLOR_HOTLIGHT,               // 26（25 空缺）
        gradientActiveCaption      = COLOR_GRADIENTACTIVECAPTION,  // 27
        gradientInactiveCaption    = COLOR_GRADIENTINACTIVECAPTION,// 28
    
        menuHilight                = COLOR_MENUHILIGHT,            // 29
        menuBar                    = COLOR_MENUBAR,                // 30
    
        // —— 别名，值与原项相同 ——
        desktop                    = COLOR_DESKTOP,                // = background (1)
        _3dFace                    = COLOR_3DFACE,                // = btnFace (15)
        _3dShadow                  = COLOR_3DSHADOW,              // = btnShadow (16)
        _3dHighlight               = COLOR_3DHIGHLIGHT,           // = btnHighlight (20)
        _3dHilight                 = COLOR_3DHILIGHT,             // = btnHighlight (20)
        btnHilight                 = COLOR_BTNHILIGHT             // = btnHighlight (20)
    };
}