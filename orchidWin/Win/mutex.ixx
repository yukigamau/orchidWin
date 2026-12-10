// 命名互斥锁的处理
module;
#include <Windows.h>
export module orchidWin_mutex;
import std;

import orchidWin.winerror;

export namespace orchidWin
{
	class NamedMutex
	{
		std::wstring name;
		HANDLE handle = nullptr;

	public:
		~NamedMutex();

	public:
		WinError create(const std::wstring& name)noexcept;
	};
}

orchidWin::NamedMutex::~NamedMutex()
{
	if (handle)
		CloseHandle(handle);
}

orchidWin::WinError orchidWin::NamedMutex::create(const std::wstring& name)noexcept
{
	this->name = name;

	handle = CreateMutexW(
		nullptr,
		FALSE,
		name.c_str()
	);

	DWORD error = GetLastError();
	return WinError(error);
}