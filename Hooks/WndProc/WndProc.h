#pragma once

#include "../../SDK/SDK.h"
#include "../../Imgui/imgui_impl_win32.h"
#include "../../Features/Sync/Sync.h"
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
extern float unitsBack;
extern unsigned int* keyToEdit;
extern bool showWindow;
extern enum syncType type;

namespace Hooks
{
	namespace WndProc
	{
		inline WNDPROC oWndProc = nullptr;
		inline HWND    hwGame = nullptr;
		
		LRESULT CALLBACK Detour(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

		void Initialize();
		void Uninitialize();
	}
}