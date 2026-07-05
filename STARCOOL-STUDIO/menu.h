#pragma once
#include <Windows.h>
#include <iostream>
#include <map>
#include <vector>
#include "imgui/imgui.h"
#include "imgui/imgui_impl_win32.h"
#include "imgui/imgui_impl_dx11.h"
#include "imgui/imgui_internal.h"
#include "imgui/color.h"

inline ImFont* ico_subtab;
inline ImFont* tab_text1;
inline ImFont* ico = nullptr;
inline ImFont* tab_text2;
inline ImFont* ico_2 = nullptr;
inline ImFont* ico_minimize = nullptr;
inline ImFont* tab_textA;
inline ImFont* tab_text3;
inline ImFont* ico_logo;
inline ImFont* chinesefont;

inline float dpi_scale = 1.0f;

namespace Gui
{
	inline int tabs = 0;
	inline int sub_tabs = 0;
	inline static float tab_alpha = 0.f;
	inline static float tab_add;
	inline static int active_tab = 0;
}

namespace Menu
{
	inline bool ShowMenu = { true };

	void start();
	void draw_esp();
}

