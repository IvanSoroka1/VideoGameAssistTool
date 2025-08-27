#pragma once
#include "../../SDK/SDK.h"

class CMovementSimulation
{
private:
    C_TFPlayer* m_pPlayer = nullptr;
    CMoveData m_MoveData = {};

private:
    void SetupMoveData(C_TFPlayer* pPlayer, CMoveData* pMoveData);

private:
    bool m_bOldInPrediction = false;
    bool m_bOldFirstTimePredicted = false;
    float m_flOldFrametime = 0.0f;

public:
    bool Initialize(C_TFPlayer* pPlayer);
    void Restore();
    void RunTick();

    inline const Vector& GetOrigin() { return m_MoveData.GetAbsOrigin(); }
    inline const Vector& GetVel() { return m_MoveData.m_vecVelocity; }
};