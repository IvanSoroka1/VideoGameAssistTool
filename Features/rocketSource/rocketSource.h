#pragma once
#include "../../SDK/SDK.h"
Vector rocketSource(C_TFPlayer* pPlayer, QAngle* angles, Vector* angOut, const Vector* Position, bool crouched);
extern Vector desiredRocketEndPos, endPos;