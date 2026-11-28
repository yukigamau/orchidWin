module;

#include <Windows.h>

export module orchidWin_dialogBoxCommand;

export namespace orchidWin
{
	enum class DialogBoxCommand
	{
		ok = IDOK,
		cancel = IDCANCEL,
		abort = IDABORT,
		retry = IDRETRY,
		ignore = IDIGNORE,
		yes = IDYES,
		no = IDNO,
		close = IDCLOSE,
		help = IDHELP,
		tryAgain = IDTRYAGAIN,
		cont = IDCONTINUE,
	};
}