
#include "hitWall.h"

using namespace Hooks;

void __declspec (naked) HitWall::Detour() {
	__asm{
		mov hitWall, 1
		jmp [retAddr]
	}
}

void HitWall::Initialize() {
	
	DWORD FullWalkMove = *(DWORD*)(*(DWORD*)(g_Offsets.CTFGameMovement) + 0x5C);
	retAddr = hookWithJump(FullWalkMove + 0x861, (DWORD)Detour, 6);
}
	