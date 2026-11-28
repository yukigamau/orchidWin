module;

#include <Windows.h>

export module orchidWin_winerror;

export namespace orchidWin
{
	enum class WinError
	{
		success = ERROR_SUCCESS,
		invalid_handle=ERROR_INVALID_HANDLE,
		already_exists = ERROR_ALREADY_EXISTS,
	};
}