#pragma once
#include "../../SDK/SDK.h"
#include "d3d9.h"
#include "../../Features/Sync/Sync.h"
struct CUSTOMVERTEX {
	float x, y, z;
	DWORD color;
};
extern CUSTOMVERTEX *positions2D;
extern std::vector<Vector>Positions;
extern Vector myRocketSource, endPos;
extern bool speedShoting;
extern enum syncType type;
extern bool customRocketEndPos;
extern bool showWindow;
extern bool stopInAir;
namespace Hooks {
	namespace EndScene{
		HRESULT __stdcall Detour(IDirect3DDevice9* vDevice);
		inline Hook::CTable Table;
		using FN = HRESULT(__stdcall*)(IDirect3DDevice9*);
		constexpr uint32 Index = 42u;
		void Initialize();
	}
}