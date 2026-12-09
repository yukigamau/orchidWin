module;

#include <Windows.h>

export module orchidWin.layout;

import std;

using std::unique_ptr, std::vector;
using std::move;

export namespace orchidWin
{
	struct Thick
	{
		int left = 0;
		int right = 0;
		int top = 0;
		int bottom = 0;
	};

	class Layout
	{
	protected:
		vector<unique_ptr<Layout>> items;
		Thick margin;	// 外边距
		Thick padding;	// 内边距
		RECT frame{};	// 最终内容框
		SIZE desired{};	// measure 的结果

	public:
		virtual ~Layout() = default;

	public:
		void pushBack(unique_ptr<Layout> item) { items.push_back(move(item)); }
		void popBack() { items.pop_back(); }
		auto& operator[](size_t idx) { return items[idx]; }
		void insert(size_t idx, unique_ptr<Layout> item) { items.insert(items.begin() + idx, move(item)); }
		auto begin() { return items.begin(); }
		auto begin()const { return items.begin(); }
		auto end() { return items.end(); }
		auto end()const { return items.end(); }
		auto& front() { return items.front(); }
		auto& back() { return items.back(); }
		auto size()const { return items.size(); }

	public:
		void setMargin(const Thick& margin)noexcept { this->margin = margin; }
		void setPadding(const Thick& padding)noexcept { this->padding = padding; }
		void setFrame(const RECT& frame)noexcept { this->frame = frame; }
		void setDesired(const SIZE& size)noexcept { this->desired = desired; }

	public:
		Thick getMargin()const { return margin; }
		Thick getPadding()const { return padding; }
		RECT getFrame()const { return frame; }
		SIZE getDesired()const { return desired; }

	public:
		virtual HWND create();
	};

	constexpr int cwUseDefault = CW_USEDEFAULT;
}

using orchidWin::Layout;

HWND Layout::create()
{
	return nullptr;
}