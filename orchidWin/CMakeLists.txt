# CMakeLists: orchidWin CMake

project ("orchidWin")
add_library (orchidWin)
target_sources (orchidWin
	PUBLIC
		FILE_SET CXX_MODULES FILES
			"orchidWin.ixx"
			# Win
			"Win/brush.ixx" 
			"Win/clsStyle.ixx" "Win/color.ixx" "Win/commCtrl.ixx" "Win/cursor.ixx"
			"Win/dialogBoxCommand.ixx" "Win/hd.ixx"
			"Win/hinstance.ixx" "Win/icon.ixx" "Win/msgBox.ixx"
			"Win/mutex.ixx" "Win/text.ixx" "Win/winerror.ixx" "Win/wnd.ixx"
			#
			"App.ixx"
 "Win/wndProc.ixx" "Win/wndMsg.ixx" "Win/font.ixx" "Win/layout.ixx" "Win/cmdShow.ixx")

target_compile_definitions (orchidWin
    PUBLIC WINVER=0x0A00 _WIN32_WINNT=0x0A00
    PRIVATE UNICODE _UNICODE
)
target_compile_features (orchidWin PRIVATE cxx_std_23)