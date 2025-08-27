#include "rocketOrigin.h"
using namespace Hooks;
//#define print(string, ...) I::Cvar->ConsolePrintf(string, __VA_ARGS__);
DWORD callHookAtE8(DWORD hookAt, DWORD newFunc);
extern bool printOrigin;
bool printOrigin = false;
extern Vector myRocketSource;

std::vector<std::pair<DWORD, int>> rockets;
int rocketsShot = 0;
extern bool syncing;
extern bool addToRockets;
extern Vector desiredRocketEndPos;
DWORD __cdecl rocketOrigin::Detour(DWORD a, Vector *origin, DWORD b, DWORD c, DWORD d) {
	
	//if (syncing || addToRockets) {
		if (rocketsShot == 0)
			print("-------------------------------------\n-------------------------------------\n");
		print("Rocket %d shot at tick %d: Actual rocket origin: %f %f %f. Ticks to call explode: %d. Explode called on tick: %d\n", ++rocketsShot, I::GlobalVars->tickcount, origin->x, origin->y, origin->z, (int)(origin->DistTo(desiredRocketEndPos)/(1100.f*0.015f))+2, I::GlobalVars->tickcount+ (int)(origin->DistTo(desiredRocketEndPos) / (1100.f * 0.015f)) +2);
		addToRockets = false;
		rockets.push_back(std::make_pair(original(a, origin, b, c, d), rocketsShot));
		return rockets.back().first;
		
	//}
	/*else
		return original(a, origin, b, c, d);*/
}
void rocketOrigin::Initialize() {
	original = (FN)callHookAtE8(g_Offsets.CreateProjectile, (DWORD)& Detour);
	//XASSERT(Func.Initialize((void*)(g_Offsets.CreateProjectile), &Detour)==FAILED_TO_INITIALIZE);
	
}

void __stdcall rocketEndPos::Detour(Vector* toPrint) {
		print("tick: %d: %f, %f, %f\n", I::GlobalVars->tickcount, toPrint->x, toPrint->y, toPrint->z);
}


void __declspec(naked) rocketEndPos::Trampoline() {
	
	__asm {
		pushad
		lea eax, [ebx+0xC]
		push eax
		call rocketEndPos::Detour
		popad
		jmp [retAddr]
	}
}

DWORD hookWithJump(DWORD hookAt, DWORD newFunc, int size);

void rocketEndPos::Initialize() {
	retAddr = hookWithJump(g_Offsets.rocketEndPos, (DWORD)Trampoline, 5);
}

void __fastcall rocketPos::Detour(DWORD entity, DWORD edx, Vector* pos) {
	for (int i = 0; i < rockets.size(); ++i) {
		if (rockets[i].first == entity)
			print("Rocket %d tick: %d: %f %f %f\n", i+1, I::GlobalVars->tickcount, pos->x, pos->y, pos->z);
	}
	original(entity, edx, pos);

}
void rocketPos::Initialize() {
	original = (FN)callHookAtE8(g_Offsets.rocketPos, (DWORD)Detour);
}

void __stdcall rocketEndPos2::Detour(DWORD rocket, float *pos) {
		for (std::vector<std::pair<DWORD, int>>::iterator iter = rockets.begin(); iter < rockets.end(); ++iter)
			if (iter->first == rocket) {
				print("Rocket %d calls explode at tick %d: %f %f %f\n", iter->second, I::GlobalVars->tickcount, *(pos+3), *(pos + 4), *(pos + 5));
				rockets.erase(iter);
				break;
			}
		if (rockets.size() == 0)
			rocketsShot = 0;
	
}
void __declspec (naked) rocketEndPos2::Trampoline() {
	__asm {
		push ecx
		push edx
		push ecx
		call rocketEndPos2::Detour
		pop ecx
		mov eax, [ecx]
		call dword ptr[eax+3BCh]
		jmp [retAddr]
	}
}
void rocketEndPos2::Initialize() {
	retAddr = hookWithJump(g_Offsets.rocketEndPos2, (DWORD)&Trampoline, 6);
}