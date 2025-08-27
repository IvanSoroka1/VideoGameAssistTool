#pragma once
#include "../../SDK/SDK.h"
void getMoves(const QAngle &angles, float& forwardmove, float& sidemove, const Vector2D& wishdir);
void strafeToPoint2(C_TFPlayer* pPlayer, CUserCmd* cmd,/* std::vector<Vector2D> *moves,*/std::vector<Vector2D>* wishvels, const Vector &endPos, bool speedShoting = false, bool ducked = false);
Vector posAtCrosshair(C_TFPlayer* pPlayer, bool ducked = true);
float walkToSpeed(const Vector& initialVel, const Vector& desiredVel, Vector& desiredLandPos, int& n/*float initalSpeed, float desiredSpeed*/);