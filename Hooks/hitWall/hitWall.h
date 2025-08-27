#pragma once


//#include "../../SDK/Interfaces/Interfaces.h"
//#include "../../Util/Offsets/Offsets.h"

#include "../../SDK/SDK.h"
namespace Hooks {
	namespace HitWall {
		inline int retAddr;
		void Detour();
		void Initialize();
	}
}
extern int hitWall;
DWORD hookWithJump(DWORD hookAt, DWORD newFunc, int size);