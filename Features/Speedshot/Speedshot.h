#pragma once
#include "../../SDK/SDK.h"
#include "../Prediction/Prediction.h"
#include "../rocketSource/rocketSource.h"
#include "../Strafe/Strafe.h"
extern std::vector<Vector>Positions;
extern Vector desiredRocketEndPos;
extern Vector myRocketSource, endPos;
extern bool speedShoting;
void  GetEndPos(C_TFPlayer* pPlayer, bool WhenStopped, bool speedShoting, bool desiredPosIsLandingPos);