#pragma once

#include "../../SDK/SDK.h"

class CFeatures_Prediction
{
public:
	void Start(C_TFPlayer* pLocal, CUserCmd* cmd);
	void Finish(C_TFPlayer* pLocal);
	void GetEndPos(C_TFPlayer*, bool WhenStopped, bool speedShoting, bool desiredPosIsLandingPos, bool ducked = true, bool clear = true);
	Vector ProcessMovement(C_TFPlayer*);
	const Vector& getOrigin() {
		return m_MoveData.GetAbsOrigin();
	}
	Vector getVel() {
		return m_MoveData.m_vecVelocity;
	}
private:
	int GetTickbase(C_TFPlayer* pLocal, CUserCmd* pCmd);

private:
	float m_flOldCurTime = 0.0f;
	float m_flOldFrameTime = 0.0f;

	int m_nOldTickCount = 0;

	bool m_bOldInPrediction = false;
	bool m_bOldFirstTimePredicted = false;

	CUtlFlags<int> m_nOldFlags = { };
public:
	CMoveData m_MoveData = { };
};

namespace F { inline CFeatures_Prediction Prediction; }