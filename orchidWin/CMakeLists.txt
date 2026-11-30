# CMakeLists: orchidWin CMake

project ("orchidWin")
add_library (orchidWin)
target_sources (orchidWin
	PUBLIC
		FILE_SET CXX_MODULES FILES
			"orchidWin.ixx"
			# Win
			"Win/clsStyle.ixx" "Win/cursor.ixx"
			"Win/dialogBoxCommand.ixx" "Win/hd.ixx"
			"Win/hinstance.ixx" "Win/icon.ixx" "Win/messageBox.ixx"
			"Win/mutex.ixx" "Win/text.ixx" "Win/winerror.ixx" "Win/wnd.ixx"
			#
			"App.ixx"
 "Win/brush.ixx" "Win/color.ixx")

target_compile_definitions (orchidWin PRIVATE UNICODE _UNICODE)
target_compile_features (orchidWin PRIVATE cxx_std_23)