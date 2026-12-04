module;

#include <Windows.h>

export module orchidWin_clsStyle;

export namespace orchidWin
{
	class ClsStyle
	{
		UINT style;

	public:
		static constexpr UINT vRedraw			= CS_VREDRAW;
		static constexpr UINT hRedraw			= CS_HREDRAW;
		static constexpr UINT dblClks			= CS_DBLCLKS;
		static constexpr UINT ownDC				= CS_OWNDC;
		static constexpr UINT classDC			= CS_CLASSDC;
		static constexpr UINT parentDC			= CS_PARENTDC;
		static constexpr UINT noClose			= CS_NOCLOSE;
		static constexpr UINT saveBits			= CS_SAVEBITS;
		static constexpr UINT byteAlignClient	= CS_BYTEALIGNCLIENT;
		static constexpr UINT byteAlignWindow	= CS_BYTEALIGNWINDOW;
		static constexpr UINT globalClass		= CS_GLOBALCLASS;
		static constexpr UINT ime				= CS_IME;
		static constexpr UINT dropShadow		= CS_DROPSHADOW;

	public:
		ClsStyle(UINT style = vRedraw | hRedraw | dblClks) :style{ style } {}

	public:
		void setStyle(UINT set) { style = set; }
		void addStyle(UINT add) { style |= add; }
		void removeStyle(UINT move) { style &= (~move); }

		bool ifHave(UINT style)const { return this->style & style; }

	public:
		UINT get()const { return style; }
	};
}
