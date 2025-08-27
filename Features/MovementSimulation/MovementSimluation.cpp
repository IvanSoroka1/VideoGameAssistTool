#include "MovementSimulation.h"
//we'll use this to set current player's command, without it CGameMovement::CheckInterval will try to access a nullptr
static CUserCmd DummyCmd = {};


static CViewVectors g_DefaultViewVectors(
    Vector(0, 0, 64),			//VEC_VIEW (m_vView)

    Vector(-16, -16, 0),		//VEC_HULL_MIN (m_vHullMin)
    Vector(16, 16, 72),		//VEC_HULL_MAX (m_vHullMax)

    Vector(-16, -16, 0),		//VEC_DUCK_HULL_MIN (m_vDuckHullMin)
    Vector(16, 16, 36),		//VEC_DUCK_HULL_MAX	(m_vDuckHullMax)
    Vector(0, 0, 28),			//VEC_DUCK_VIEW		(m_vDuckView)

    Vector(-10, -10, -10),		//VEC_OBS_HULL_MIN	(m_vObsHullMin)
    Vector(10, 10, 10),		//VEC_OBS_HULL_MAX	(m_vObsHullMax)

    Vector(0, 0, 14)			//VEC_DEAD_VIEWHEIGHT (m_vDeadViewHeight)
);


#define VEC_HULL_MIN_SCALED( player )			( g_DefaultViewVectors.m_vHullMin * player->GetModelScale() )
#define VEC_HULL_MAX_SCALED( player )			( g_DefaultViewVectors.m_vHullMax * player->GetModelScale() )

#define VEC_DUCK_HULL_MIN_SCALED( player )		( g_DefaultViewVectors.m_vDuckHullMin * player->GetModelScale() )
#define VEC_DUCK_HULL_MAX_SCALED( player )		( g_DefaultViewVectors.m_vDuckHullMax * player->GetModelScale() )

//since we're going to call game functions some entity data will be modified (we'll modify it too), we'll have to restore it after running
class CPlayerDataBackup
{
private:
    Vector m_vecOrigin = {};
    Vector m_vecVelocity = {};
    Vector m_vecBaseVelocity = {};
    Vector m_vecViewOffset = {};
    C_BaseEntity* m_hGroundEntity = nullptr;
    int m_fFlags = 0;
    float m_flDucktime = 0.0f;
    float m_flDuckJumpTime = 0.0f;
    bool m_bDucked = false;
    bool m_bDucking = false;
    bool m_bInDuckJump = false;
    float m_flModelScale = 0.0f;

public:
    inline void Store(C_TFPlayer* pPlayer)
    {
        m_vecOrigin = pPlayer->m_vecOrigin();
        m_vecVelocity = pPlayer->m_vecVelocity();
        m_vecBaseVelocity = pPlayer->m_vecBaseVelocity();
        m_vecViewOffset = pPlayer->m_vecViewOffset();
        m_hGroundEntity = pPlayer->m_hGroundEntity();
        m_fFlags = pPlayer->m_fFlags().GetFlags();
        m_flDucktime = pPlayer->m_flDucktime();
        m_flDuckJumpTime = pPlayer->m_flDuckJumpTime();
        m_bDucked = pPlayer->m_bDucked();
        m_bDucking = pPlayer->m_bDucking();
        m_bInDuckJump = pPlayer->m_bInDuckJump();
        m_flModelScale = pPlayer->m_flModelScale();
    }

    inline void Restore(C_TFPlayer* pPlayer)
    {
        pPlayer->m_vecOrigin() = m_vecOrigin;
        pPlayer->m_vecVelocity() = m_vecVelocity;
        pPlayer->m_vecBaseVelocity() = m_vecBaseVelocity;
        pPlayer->m_vecViewOffset() = m_vecViewOffset;
        pPlayer->m_hGroundEntity() = m_hGroundEntity;
        pPlayer->m_fFlags() = m_fFlags;
        pPlayer->m_flDucktime() = m_flDucktime;
        pPlayer->m_flDuckJumpTime() = m_flDuckJumpTime;
        pPlayer->m_bDucked() = m_bDucked;
        pPlayer->m_bDucking() = m_bDucking;
        pPlayer->m_bInDuckJump() = m_bInDuckJump;
        pPlayer->m_flModelScale() = m_flModelScale;
    }
};

static CPlayerDataBackup PlayerDataBackup = {};

void CMovementSimulation::SetupMoveData(C_TFPlayer* pPlayer, CMoveData* pMoveData)
{
    if (!pPlayer || !pMoveData)
        return;

    pMoveData->m_bFirstRunOfFunctions = false;
    pMoveData->m_bGameCodeMovedPlayer = false;
    pMoveData->m_nPlayerHandle = pPlayer->GetRefEHandle();
    pMoveData->m_vecVelocity = pPlayer->m_vecVelocity();
    pMoveData->m_vecAbsOrigin = pPlayer->m_vecOrigin() + Vector(0, 0, 20.f);
    //pMoveData->m_vecAbsOrigin = pPlayer->GetAbsOrigin();

    //need a better way to determine angles probably
    //pMoveData->m_vecViewAngles = { 0.0f, VelocityToAngles(pMoveData->m_vecVelocity).y, 0.0f };

    //Vector vForward = {}, vRight = {};
   // AngleVectors(pMoveData->m_vecViewAngles, &vForward, &vRight, nullptr);
    pMoveData->m_flForwardMove = 0.f;
    pMoveData->m_flSideMove = 0.f;
    //pMoveData->m_flForwardMove = (pMoveData->m_vecVelocity.y - vRight.y / vRight.x * pMoveData->m_vecVelocity.x) / (vForward.y - vRight.y / vRight.x * vForward.x);
    //pMoveData->m_flSideMove = (pMoveData->m_vecVelocity.x - vForward.x * pMoveData->m_flForwardMove) / vRight.x;
}

bool CMovementSimulation::Initialize(C_TFPlayer* pPlayer)
{
    if (/*!I::TFGameMovement ||*/ !pPlayer || pPlayer->deadflag())
        return false;

    //set player
    m_pPlayer = pPlayer;

    //set current command
    //m_pPlayer->SetCurrentCommand(&DummyCmd);
    pPlayer->m_pCurrentCommand() = &DummyCmd;

    //store player's data
    PlayerDataBackup.Store(m_pPlayer);

    //store vars
    m_bOldInPrediction = I::ClientPrediction->m_bInPrediction;
    m_bOldFirstTimePredicted = I::ClientPrediction->m_bFirstTimePredicted;
    m_flOldFrametime = I::GlobalVars->frametime;

    //the hacks that make it work
    //{
    //    if (pPlayer->m_fFlags().GetFlags() & FL_DUCKING)
    //    {
    //        pPlayer->m_fFlags().SetFlag(pPlayer->m_fFlags().GetFlags() & ~FL_DUCKING); //breaks origin's z if FL_DUCKING is not removed
    //        pPlayer->m_bDucked() = true; //(mins/maxs will be fine when ducking as long as m_bDucked is true)
    //        pPlayer->m_flDucktime() = 0.0f;
    //        pPlayer->m_flDuckJumpTime() = 0.0f;
    //        pPlayer->m_bDucking() = false;
    //        pPlayer->m_bInDuckJump() = false;
    //    }

    //    //if (pPlayer != H::EH->GetLocal())
    //    //    pPlayer->m_hGroundEntity() = nullptr; //without this nonlocal players get snapped to the floor

    //    //pPlayer->m_flModelScale() -= 0.03125f; //fixes issues with corners

    //    //if (pPlayer->m_fFlags() & FL_ONGROUND)
    //    //    pPlayer->m_vecOrigin().z += 0.03125f; //to prevent getting stuck in the ground

    //    //for some reason if xy vel is zero it doesn't predict
    //    if (fabsf(pPlayer->m_vecVelocity().x) < 0.01f)
    //        pPlayer->m_vecVelocity().x = 0.015f;

    //    if (fabsf(pPlayer->m_vecVelocity().y) < 0.01f)
    //        pPlayer->m_vecVelocity().y = 0.015f;
    //}
    //Vector hullSizeNormal = VEC_HULL_MAX_SCALED(pPlayer) - VEC_HULL_MIN_SCALED(player);
    //Vector hullSizeCrouch = VEC_DUCK_HULL_MAX_SCALED(player) - VEC_DUCK_HULL_MIN_SCALED(player);
    //Vector viewDelta = (hullSizeNormal - hullSizeCrouch);
    //Vector out;
    //VectorAdd(m_MoveData.GetAbsOrigin(), viewDelta, out);
    //m_MoveData.SetAbsOrigin(out);
    //setup move data
    SetupMoveData(m_pPlayer, &m_MoveData);

    return true;
}

void CMovementSimulation::Restore()
{
    if (!m_pPlayer)
        return;

    //m_pPlayer->SetCurrentCommand(nullptr);
    m_pPlayer->m_pCurrentCommand() = nullptr;

    PlayerDataBackup.Restore(m_pPlayer);

    I::ClientPrediction->m_bInPrediction = m_bOldInPrediction;
    I::ClientPrediction->m_bFirstTimePredicted = m_bOldFirstTimePredicted;
    I::GlobalVars->frametime = m_flOldFrametime;

    m_pPlayer = nullptr;

    memset(&m_MoveData, 0, sizeof(CMoveData));
    memset(&PlayerDataBackup, 0, sizeof(CPlayerDataBackup));
}

void CMovementSimulation::RunTick()
{
    /*if (!I::TFGameMovement || !m_pPlayer)
        return;*/

    //make sure frametime and prediction vars are right
    I::ClientPrediction->m_bInPrediction = true;
    I::ClientPrediction->m_bFirstTimePredicted = false;
    I::GlobalVars->frametime = I::ClientPrediction->m_bEnginePaused ? 0.0f : TICK_INTERVAL;

    //call CTFGameMovement::ProcessMovement
    /*reinterpret_cast<void(__thiscall*)(void*, C_BasePlayer*, CMoveData*)>(Signatures::CTFGameMovement_ProcessMovement)(
        I::TFGameMovement, m_pPlayer, &m_MoveData
        );*/
    I::GameMovement->ProcessMovement(m_pPlayer, &m_MoveData);
}