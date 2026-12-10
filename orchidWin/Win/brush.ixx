module;

#include <Windows.h>

export module orchidWin.brush;

import orchidWin_color;
using orchidWin::Color, orchidWin::SysColor;

export namespace orchidWin
{
	class Brush
	{
	protected:
		HBRUSH brush = nullptr;
		
	public:
		virtual ~Brush() = default;

	public:
		virtual HBRUSH create() = 0;
		HBRUSH get();
		void delWithoutDC() { DeleteObject(brush); brush = nullptr; }
		void del(HDC hdc, HBRUSH old);
	};

	class SolidBrush : public Brush
	{
		COLORREF color;

	public:
		SolidBrush(Color color) :color{ color.get() } {}
		SolidBrush(COLORREF color) :color{ color } {}

	public:
		HBRUSH create()override { return (brush = CreateSolidBrush(color)); }

		// 如果更改颜色失败，将得到false，原因为旧有仍在
		bool changeColor(Color color) { return changeColor(color.get()); }
		bool changeColor(COLORREF color);
		Color getColor()const { return Color{ color }; }
	};

	class HatchBrush : public Brush
	{
		int style;
		COLORREF color;
		HBRUSH brush = nullptr;

	public:
		// Hatch Style
		static constexpr int horizontal = 0;
		static constexpr int vertical = 1;
		static constexpr int fDiagonal = 2;
		static constexpr int bDiagonal = 3;
		static constexpr int cross = 4;
		static constexpr int diagCross = 5;
		static constexpr int apiMax = 12;

	public:
		HatchBrush(int style, Color color) :style{ style }, color{ color.get() } {}

	public:
		HBRUSH create()override { return brush = CreateHatchBrush(style, color); }
	};

	class PatternBrush : public Brush
	{
		HBITMAP bitmap;

	public:
		PatternBrush(HBITMAP bitmap) :bitmap{ bitmap } {}

	public:
		HBRUSH create()override { return brush = CreatePatternBrush(bitmap); }
	};

	class StockBrush
	{
	public:
		static constexpr HBRUSH white()  { return (HBRUSH)GetStockObject(WHITE_BRUSH); }
		static constexpr HBRUSH ltGray() { return (HBRUSH)GetStockObject(LTGRAY_BRUSH); }
		static constexpr HBRUSH gray()   { return (HBRUSH)GetStockObject(GRAY_BRUSH); }
		static constexpr HBRUSH dkGray() { return (HBRUSH)GetStockObject(DKGRAY_BRUSH); }
		static constexpr HBRUSH black()  { return (HBRUSH)GetStockObject(BLACK_BRUSH); }
		static constexpr HBRUSH null()   { return (HBRUSH)GetStockObject(NULL_BRUSH); }
		static constexpr HBRUSH hollow() { return (HBRUSH)GetStockObject(HOLLOW_BRUSH); }
	};

	class SysColorBrush
	{
	public:
		HBRUSH get(SysColor sys) { return GetSysColorBrush(int(sys)); }
	};
}

using orchidWin::Brush, orchidWin::HatchBrush, orchidWin::PatternBrush, orchidWin::SolidBrush;

HBRUSH Brush::get()
{
	if (brush)
		return brush;
	else
		return create();
}

void orchidWin::Brush::del(HDC hdc, HBRUSH old)
{
	SelectObject(hdc, old);
	delWithoutDC();
}

bool SolidBrush::changeColor(COLORREF color)
{
	if (brush)
		return false;
	else
	{
		this->color = color;
		return true;
	}
}
