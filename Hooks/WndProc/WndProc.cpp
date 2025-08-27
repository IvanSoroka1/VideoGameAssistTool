#include "WndProc.h"

using namespace Hooks;
extern int aimCorrect;
LRESULT CALLBACK WndProc::Detour(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if (keyToEdit && uMsg == WM_KEYDOWN && wParam != VK_INSERT) {
		*keyToEdit = wParam;
		keyToEdit = nullptr;
	}
	if (uMsg == WM_KEYDOWN && wParam == VK_INSERT)
		showWindow = !showWindow;
	if (uMsg == WM_MOUSEWHEEL) {
		if (wParam & MK_SHIFT)
			type = (syncType)((type + 1) % syncTypeSize);
		else {
			int zDelta = GET_WHEEL_DELTA_WPARAM(wParam);
			unitsBack += zDelta / 120.f;
		}
	}

	if (uMsg == WM_KEYDOWN && wParam == VK_CONTROL)
		aimCorrect = (aimCorrect + 1)%3;
	if (showWindow)
		if (ImGui_ImplWin32_WndProcHandler(hwnd, uMsg, wParam, lParam))
			return true;
	return CallWindowProcW(oWndProc, hwnd, uMsg, wParam, lParam);
}

void WndProc::Initialize()
{
	while (!hwGame) 
	{
		hwGame = FindWindowW(L"Valve001", nullptr);
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}

	oWndProc = reinterpret_cast<WNDPROC>(SetWindowLongW(hwGame, GWL_WNDPROC, reinterpret_cast<LONG>(Detour)));
}

void WndProc::Uninitialize()
{
	if (oWndProc)
		SetWindowLongW(hwGame, GWL_WNDPROC, reinterpret_cast<LONG>(oWndProc));
}