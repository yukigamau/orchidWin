module;

#include <Windows.h>

export module orchidWin.font;

import orchidWin.hd;
import std;

using orchidWin::getDpi;
using std::wstring;

export namespace orchidWin
{
	enum class FontWight
	{
		dontCare = FW_DONTCARE,
		thin = FW_THIN,
		extraLight = FW_EXTRALIGHT,
		light = FW_LIGHT,
		normal = FW_NORMAL,
		medium = FW_MEDIUM,
		semiBold = FW_SEMIBOLD,
		bold = FW_BOLD,
		extraBold = FW_EXTRABOLD,
		heavy = FW_HEAVY,
	};

	enum class CharSet
	{
		ansi = ANSI_CHARSET,
		default_ = DEFAULT_CHARSET,
		symbol = SYMBOL_CHARSET,
		shiftJis = SHIFTJIS_CHARSET,
		hangeul = HANGEUL_CHARSET,
		gb2312 = GB2312_CHARSET,
		chineseBig5 = CHINESEBIG5_CHARSET,
		oem = OEM_CHARSET,

		johab = JOHAB_CHARSET,
		hebrew = HEBREW_CHARSET,
		arabic = ARABIC_CHARSET,
		greek = GREEK_CHARSET,
		turkish = TURKISH_CHARSET,
		vietnamese = VIETNAMESE_CHARSET,
		thai = THAI_CHARSET,
		eastEurope = EASTEUROPE_CHARSET,
		russian = RUSSIAN_CHARSET,

		mac = MAC_CHARSET,
		baltic = BALTIC_CHARSET,
	};

	enum class Quality
	{
		default_ = DEFAULT_QUALITY,
		draft = DRAFT_QUALITY,
		proof = PROOF_QUALITY,
		nonantialiased = NONANTIALIASED_QUALITY,
		antialiased = ANTIALIASED_QUALITY,
		clearType = CLEARTYPE_QUALITY,
		clearTypeNatural = CLEARTYPE_NATURAL_QUALITY,
	};

	enum class Pitch
	{
		default_ = DEFAULT_PITCH,
		fixed = FIXED_PITCH,
		variable = VARIABLE_PITCH,
	};

	enum class Family
	{
		dontCare = FF_DONTCARE,
		roman = FF_ROMAN,
		swiss = FF_SWISS,
		modern = FF_MODERN,
		script = FF_SCRIPT,
		decorative = FF_DECORATIVE,
	};

	class Font
	{
		HFONT hFont = nullptr;
		bool stock = false; // 库存字体不可 DeleteObject
		LOGFONT lf = { 0 };

	public:
		Font() = default;
		Font(HFONT hFont, bool stock = false) :hFont{ hFont }, stock{ stock } {}
		~Font();

	public:
		bool create();

	public:
		/* 修改lf */

		void setHeight(int size){ lf.lfHeight = -MulDiv(size, getDpi(nullptr), 72); }
		// 一般建议用 0 开自动
		void setWidth(int width) { lf.lfWidth = width; }
		void setWeight(FontWight weight) { lf.lfWeight = static_cast<int>(weight); }
		void setItalic(bool b) { lf.lfItalic = b; }
		void setUnderline(bool b) { lf.lfUnderline = b; }
		void setStrikeOut(bool b) { lf.lfStrikeOut = b; }
		void setCharSet(CharSet charSet) { lf.lfCharSet = static_cast<int>(charSet); }
		void setQuality(Quality quality) { lf.lfQuality = static_cast<int>(quality); }
		void setPitchAndFamily(Pitch pitch, Family family) { lf.lfPitchAndFamily = static_cast<int>(pitch) | static_cast<int>(family); }
		void setName(wstring name) { wcscpy_s(lf.lfFaceName, name.c_str()); }

	public:
		HFONT get()const { return hFont; }
	};

	enum class FontStock
	{
		oemFixed = OEM_FIXED_FONT,
		ansiFixed = ANSI_FIXED_FONT,
		systemFont = SYSTEM_FONT,
		deviceDefault = DEVICE_DEFAULT_FONT,
		systemFied = SYSTEM_FIXED_FONT,
		defaultGUI = DEFAULT_GUI_FONT,
	};

	const Font getStockFont(FontStock stock);
}

using orchidWin::Font;

Font::~Font()
{
	if (hFont && !stock)
	{
		DeleteObject(hFont);
	}
}

bool orchidWin::Font::create()
{
	hFont=CreateFontIndirect(&lf);
	return hFont != nullptr;
}

const Font orchidWin::getStockFont(FontStock stock)
{
	HFONT hFont = (HFONT)GetStockObject(static_cast<int>(stock));
	return Font(hFont, true);
}