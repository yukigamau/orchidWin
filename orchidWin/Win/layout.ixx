module;

#include <Windows.h>

export module orchidWin.layout;

import std;

using std::shared_ptr, std::vector;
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

	// 收缩
	RECT deflate(RECT r, const Thick& t)noexcept
	{
		return RECT
		{
			r.left + t.left,
			r.top + t.top,
			r.right - t.right,
			r.bottom - t.bottom
		};
	}

	class Layout
	{
	protected:
		// 控件生命周期由控件的创建者处理
		vector<vector<shared_ptr<Layout>>> items;
		Thick margin;	// 外边距
		Thick padding;	// 内边距
		RECT frame{};	// arrange 的最终矩形
		SIZE preferredSize{};	// 用户指定的期望尺寸
		SIZE desired{};	// measure 的结果
		int gap = 0;

		bool autoLayout = true;

		// 非自动布局时用
		POINT pos{};

	public:
		virtual ~Layout() = default;

	public:
		// Layout* vec
		void pushBack(vector<shared_ptr<Layout>> item) { items.push_back(item); }
		void pushBack(shared_ptr<Layout> item);
		void popBack() { items.pop_back(); }
		auto& operator[](size_t idx) { return items[idx]; }
		void insert(size_t idx, vector<shared_ptr<Layout>> item) { items.insert(items.begin() + idx, item); }
		void insert(size_t row, size_t col, shared_ptr<Layout> item);
		void erase(size_t row) { items.erase(items.begin() + row); }
		void erase(size_t row, size_t col) { items[row].erase(items[row].begin() + col); }
		auto begin() { return items.begin(); }
		auto begin()const { return items.begin(); }
		auto end() { return items.end(); }
		auto end()const { return items.end(); }
		auto& front() { return items.front(); }
		auto& back() { return items.back(); }
		auto rowSize()const { return items.size(); }
		int colSize()const;

	public:
		void setMargin(const Thick& margin)noexcept { this->margin = margin; }
		void setPadding(const Thick& padding)noexcept { this->padding = padding; }
		void setFrame(const RECT& frame)noexcept { this->frame = frame; }
		void setPreferredSize(const SIZE& size)noexcept { this->preferredSize = size; }
		// 兼容旧接口，实际设置的是用户期望尺寸
		void setDesired(const SIZE& size)noexcept { setPreferredSize(size); }
		void setAutoLayout(bool style)noexcept { this->autoLayout = style; }
		void setGap(int gap)noexcept { this->gap = gap; }
		void setPos(POINT pos)noexcept { this->pos = pos; }
		void setX(int x)noexcept { pos.x = x; }
		void setY(int y)noexcept { pos.y = y; }

	public:
		Thick getMargin()const { return margin; }
		Thick getPadding()const { return padding; }
		RECT getFrame()const { return frame; }
		SIZE getPreferredSize()const { return preferredSize; }
		SIZE getDesired()const { return desired; }
		bool getAutoLayout()const { return autoLayout; }
		int getGap()const { return gap; }
		POINT getPos()const { return pos; }
		int getX()const { return pos.x; }
		int getY()const { return pos.y; }

	public:
		// 内容的自然尺寸，不包含 padding；派生控件可按内容重写
		virtual SIZE sizeHint(SIZE available)const;
		SIZE measureFree(SIZE available);
		SIZE measureTable(SIZE available);
		virtual SIZE measure(SIZE available);
		void arrangeFree();
		void arrangeTable(RECT content);
		virtual RECT arrangeSelf(RECT finalRect);
		virtual void arrange(RECT finalRect);
		virtual HWND create(HWND parent);
	};

	constexpr int cwUseDefault = CW_USEDEFAULT;
}

using orchidWin::Layout;

void orchidWin::Layout::pushBack(shared_ptr<Layout> item)
{
	if(items.empty())
		items.push_back(vector<shared_ptr<Layout>>{item});
	else
		items.back().push_back(item);
}

inline void orchidWin::Layout::insert(size_t row, size_t col, shared_ptr<Layout> item)
{
	items[row].insert(items[row].begin() + col, item);
}

int orchidWin::Layout::colSize() const
{
	int max = 0;
	for (auto& a : items)
	{
		int size = a.size();
		if (size > max)
			max = size;
	}
	return max;
}

SIZE orchidWin::Layout::measureFree(SIZE available)
{
	int w = 0, h = 0;
	for(auto&r:items)
		for (auto& it : r)
		{
			if (!it)
				continue;

			const Thick m = it->getMargin();
			const SIZE cs = it->measure(available);
			w = max(w, int(cs.cx) + m.left + m.right);
			h = max(h, int(cs.cy) + m.top + m.bottom);
		}

	return { w,h };
}

SIZE orchidWin::Layout::measureTable(SIZE available)
{
	const size_t R = rowSize();
	const size_t C = colSize();
	
	if (R == 0 || C == 0)
		return{ 0,0 };

	vector<int> colW(C, 0), rowH(R, 0);

	for (size_t r = 0; r < R; r++)
	{
		for (size_t c = 0; c < items[r].size(); c++)
		{
			auto& it = items[r][c];
			if (!it)
				continue;

			const Thick m = it->getMargin();
			const SIZE cs = it->measure(available);

			colW[c] = max(colW[c], int(cs.cx) + m.left + m.right);
			rowH[r] = max(rowH[r], int(cs.cy) + m.top + m.bottom);
		}
	}

	int w = 0, h = 0;
	for (int cw : colW)
		w += cw;
	for (int rh : rowH)
		h += rh;
	w += gap * int(C - 1);
	h += gap * int(R - 1);

	return { w,h };
}

SIZE orchidWin::Layout::sizeHint(SIZE available) const
{
	// preferredSize 表示包括 padding 在内的期望尺寸；
	// CW_USEDEFAULT 等非正尺寸不参与自然尺寸计算。
	return
	{
		preferredSize.cx > 0 ? max(0L, preferredSize.cx - padding.left - padding.right) : 0L,
		preferredSize.cy > 0 ? max(0L, preferredSize.cy - padding.top - padding.bottom) : 0L
	};
}

SIZE orchidWin::Layout::measure(SIZE available)
{
	const SIZE inner
	{
		max(0L, available.cx - padding.left - padding.right),
		max(0L, available.cy - padding.top - padding.bottom)
	};

	SIZE content;
	if (items.empty())
		content = sizeHint(inner);		// 叶子
	else if (autoLayout)
		content = measureTable(inner);	// 自动表布局
	else
		content = measureFree(inner);	// 手动模式，只量，不排

	desired =
	{
		max(max(0L, preferredSize.cx), content.cx + padding.left + padding.right),
		max(max(0L, preferredSize.cy), content.cy + padding.top + padding.bottom)
	};

	return desired;
}

void orchidWin::Layout::arrangeFree()
{
	for (auto& row : items)
	{
		for(auto&it:row)
			if (it)
			{
				RECT r
				{
					it->getX(),
					it->getY(),
					it->getX() + it->desired.cx,
					it->getY() + it->desired.cy
				};
				it->arrange(r);
			}
	}
}

void orchidWin::Layout::arrangeTable(RECT content)
{
	const size_t R = items.size();
	const size_t C = colSize();
	if (R == 0 || C == 0)
		return;

	vector<int> colW(C, 0), rowH(R, 0);

	// 用meausre存下来的desired定轨道
	for (size_t r = 0; r < R; r++)
	{
		for (size_t c = 0; c < items[r].size(); c++)
		{
			auto& it = items[r][c];
			if (!it)
				continue;

			const Thick m = it->getMargin();
			colW[c] = max(colW[c], int(it->getDesired().cx) + m.left + m.right);
			rowH[r] = max(rowH[r], int(it->getDesired().cy) + m.top + m.bottom);
		}
	}

	// 行、列均按自然尺寸比例分摊对应方向的多余空间
	auto distributeExtra = [this](vector<int>& sizes, int available)
	{
		int baseSum = 0;
		for (int size : sizes)
			baseSum += size;

		const int natural = baseSum + gap * int(sizes.size() - 1);
		const int extra = available - natural;
		if (extra <= 0 || baseSum <= 0)
			return;

		int assigned = 0;
		for (int& size : sizes)
		{
			if (size == 0)
				continue;

			const int add = int(static_cast<long long>(extra) * size / baseSum);
			size += add;
			assigned += add;
		}

		// 余数补到最后一个非空轨道
		for (size_t i = sizes.size(); i-- > 0;)
			if (sizes[i] > 0)
			{
				sizes[i] += extra - assigned;
				break;
			}
	};

	distributeExtra(colW, content.right - content.left);
	distributeExtra(rowH, content.bottom - content.top);

	// 前缀坐标
	vector<int> colX(C), rowY(R);

	int x = content.left;
	for (size_t c = 0; c < C; c++)
	{
		colX[c] = x;
		x += colW[c] + gap;
	}

	int y = content.top;
	for (size_t r = 0; r < R; r++)
	{
		rowY[r] = y;
		y += rowH[r] + gap;
	}

	// 摆
	for (size_t r = 0; r < R; r++)
	{
		for (size_t c = 0; c < items[r].size(); c++)
		{
			auto& it = items[r][c];
			if (!it)
				continue;

			RECT cell
			{
				colX[c],rowY[r],
				colX[c] + colW[c],rowY[r] + rowH[r]
			};

			it->arrange(deflate(cell, it->getMargin()));
		}
	}
}

RECT orchidWin::Layout::arrangeSelf(RECT finalRect)
{
	frame = finalRect;
	return deflate(frame, padding);
}

void orchidWin::Layout::arrange(RECT finalRect)
{
	const RECT content = arrangeSelf(finalRect);
	if (autoLayout)
		arrangeTable(content);
	else
		arrangeFree();
}

HWND Layout::create(HWND parent)
{
	for (auto& it : items)
		for (auto& item : it)
			if (item)
				item->create(parent);
	return nullptr;
}