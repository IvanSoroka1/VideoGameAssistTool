#pragma once
#include "../../SDK/SDK.h"

namespace Hooks {
	namespace rocketOrigin {
		inline Hook::CFunction Func;
		using FN = DWORD(__cdecl*)(DWORD, Vector*, DWORD, DWORD, DWORD);
		inline FN original;
		void Initialize();
		
		DWORD __cdecl Detour(DWORD a, Vector* origin, DWORD b,  DWORD c, DWORD d);
	}
	namespace rocketEndPos {
		void Initialize();
		void Trampoline();
		void __stdcall Detour(Vector*);
		inline DWORD retAddr;
	}
	namespace rocketPos {
		void __fastcall Detour(DWORD entity, DWORD edx, Vector* pos);
		using FN = void(__fastcall*)(DWORD, DWORD, Vector*);
		inline FN original;
		void Initialize();
	}
	namespace rocketEndPos2 {
		inline DWORD retAddr;
		void __stdcall Detour(DWORD rocket, float *pos);
		void Trampoline();
		void Initialize();
	}
}