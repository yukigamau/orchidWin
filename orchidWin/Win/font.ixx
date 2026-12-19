module;

#include <Windows.h>

export module orchidWin.font;

import orchidWin.hd;
import std;

using orchidWin::getDpi;
using std::wstring_view;

export namespace orchidWin
{
	class Font
	{
	public:
		enum class Ownership
		{
			borrowed,
			owned,
		};

		enum class Weight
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

		enum class Stock
		{
			oemFixed = OEM_FIXED_FONT,
			ansiFixed = ANSI_FIXED_FONT,
			systemFont = SYSTEM_FONT,
			deviceDefault = DEVICE_DEFAULT_FONT,
			systemFixed = SYSTEM_FIXED_FONT,
			defaultGUI = DEFAULT_GUI_FONT,
		};

	private:
		HFONT hFont = nullptr;
		Ownership ownership = Ownership::borrowed;
		LOGFONTW lf{};


	public:
		Font();
		explicit Font(HFONT hFont, Ownership ownership)
			: hFont{ hFont }, ownership{ ownership } {}
		~Font();

		Font(const Font&) = delete;
		Font& operator=(const Font&) = delete;
		Font(Font&& other) noexcept;
		Font& operator=(Font&& other) noexcept;

	public:
		bool create();

	public:
		/* 修改lf */

		void setHeight(int size, int dpi){ lf.lfHeight = -MulDiv(size, dpi, 72); }
		void setHeightRaw(int size) { lf.lfHeight = size; }
		// 一般建议用 0 开自动
		void setWidth(int width) { lf.lfWidth = width; }
		void setWeight(Weight weight) { lf.lfWeight = static_cast<int>(weight); }
		void setItalic(bool b) { lf.lfItalic = b; }
		void setUnderline(bool b) { lf.lfUnderline = b; }
		void setStrikeOut(bool b) { lf.lfStrikeOut = b; }
		void setCharSet(CharSet charSet) { lf.lfCharSet = static_cast<int>(charSet); }
		void setQuality(Quality quality) { lf.lfQuality = static_cast<int>(quality); }
		void setPitchAndFamily(Pitch pitch, Family family) { lf.lfPitchAndFamily = static_cast<int>(pitch) | static_cast<int>(family); }
		void setName(wstring_view name);

	public:
		HFONT get()const { return hFont; }
	};

	Font getStockFont(Font::Stock stock);
}

using orchidWin::Font;

orchidWin::Font::Font()
{
	setHeightRaw(-12);
	setWeight(Weight::normal);
	setCharSet(CharSet::default_);
	setQuality(Quality::clearType);
	setPitchAndFamily(Pitch::default_, Family::dontCare);
}

Font::~Font()
{
	if (hFont && ownership == Ownership::owned)
	{
		DeleteObject(hFont);
	}
}

Font::Font(Font&& other) noexcept
	: hFont{ std::exchange(other.hFont, nullptr) },
	  ownership{ std::exchange(other.ownership, Ownership::borrowed) },
	  lf{ other.lf }
{
}

Font& Font::operator=(Font&& other) noexcept
{
	if (this == &other)
		return *this;

	Font temp(std::move(other));
	std::swap(hFont, temp.hFont);
	std::swap(ownership, temp.ownership);
	std::swap(lf, temp.lf);
	return *this;
}

bool orchidWin::Font::create()
{
	HFONT temp = CreateFontIndirectW(&lf);
	if (!temp)
		return false;

	if (hFont && ownership == Ownership::owned && !DeleteObject(hFont))
	{
		DeleteObject(temp);
		return false;
	}

	hFont = temp;
	ownership = Ownership::owned;
	return true;
}

void orchidWin::Font::setName(wstring_view name)
{
	if (name.size() >= LF_FACESIZE)
		return;

	name.copy(lf.lfFaceName, name.size());
	lf.lfFaceName[name.size()] = L'\0';
}

Font orchidWin::getStockFont(Font::Stock stock)
{
	HFONT hFont = (HFONT)GetStockObject(static_cast<int>(stock));
	return Font(hFont, Font::Ownership::borrowed);
}
