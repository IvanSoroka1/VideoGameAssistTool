#include "Speedshot.h"
#include "../Hotkeys.h"
#include "../../SDK/hl2_src/public/mathlib/mathlib.h"
#include "../../Util/Hook/MinHook/trampoline.h"
#include "../MovementSimulation/MovementSimulation.h"

bool speedShoting = false;
Vector myRocketSource, endPos;


extern CMovementSimulation a;
void speedShot(C_TFPlayer* pPlayer, CUserCmd* pCommand) {
	
	static int speedShotStartTick = -1;
	static int ticksToLand = -1;
	static bool nextTick = false;
	static bool printPredictedPos = true;
	static int ticksToLand2 = -1;
	static bool myBool = false;
	int currentTick = Positions.size() - ticksToLand2--;
	if (!(currentTick >= 0 && currentTick < Positions.size()) && GetAsyncKeyState('T') & 1) {
		GetEndPos(pPlayer, false, true, false);
		ticksToLand2 = Positions.size();
		myBool = false;
	}
	
		
	//if ( currentTick >= 0 && currentTick < Positions.size()) {
	//	pCommand->forwardmove = 0;
	//	pCommand->sidemove = 0;

	//	if (pCommand->buttons & 1 && !myBool) {
	//		myBool = true;
	//		a.Initialize(pPlayer);
	//		a.RunTick();
	//		Vector vecSrc, angOut;
	//		GetProjectileFireSetupRebuilt(pPlayer, a.GetOrigin()+Vector(0.f, 0.f, 45.f), Vector(23.5f, 0.f, 8.f), pCommand->viewangles, vecSrc, angOut, false);
	//			
	//			Ray_t myRay;
	//			CTraceFilterWorldOnly filter;
	//			trace_t myTrace;

	//			//CTraceFilterSimple traceFilter()
	//			UTIL_TraceLine(a.GetOrigin() + Vector(0.f, 0.f, 45.f), vecSrc, MASK_SOLID_BRUSHONLY, &filter, &myTrace);
	//			vecSrc = myTrace.endpos;

	//			Vector end = vecSrc + 9999 * angOut;
	//			myRay.Init(vecSrc, end);
	//			I::EngineTrace->TraceRay(myRay, MASK_SOLID, &filter, &myTrace);
	//			if(Positions.size()-1 >= 0)
	//				I::Cvar->ConsolePrintf("%f %f %f\n%f %f %f\nPredicted explode tick: %d\nDistance: %f\n\n", vecSrc.x, vecSrc.y, vecSrc.z, myTrace.endpos.x, myTrace.endpos.y, myTrace.endpos.z, pPlayer->m_nTickBase() + 1 + (int)(vecSrc.DistTo(myTrace.endpos) / (1100.f * 0.015f)), myTrace.endpos.DistTo(Positions[Positions.size()-1]));
	//			a.Restore();
	//	}
	//	/*I::Cvar->ConsolePrintf("%f, %f, %f\n%f %f %f\n%f %f %f\n\n", Positions[currentTick].x, Positions[currentTick].y, Positions[currentTick].z, pPlayer->GetAbsOrigin().x,
	//		pPlayer->GetAbsOrigin().y, pPlayer->GetAbsOrigin().z, pPlayer->m_vecOrigin().x, pPlayer->m_vecOrigin().y, pPlayer->m_vecOrigin().z);*/
	//}
	static int moveCounter = -1;
	static bool landAtCrosshair = true;
	static std::vector<Vector2D> moves;
	if (!speedShoting && GetAsyncKeyState(hotKeys::SpeedShotKey) & 1 && pPlayer->m_hGroundEntity() == NULL) {
		F::Prediction.Start(pPlayer, pCommand);
		if(!landAtCrosshair)
			F::Prediction.GetEndPos(pPlayer, false, true, false);
		else {

			strafeToPoint2(pPlayer, pCommand, &moves, posAtCrosshair(pPlayer), true, true);
			//desiredRocketEndPos = Positions.back();
			moveCounter = 0;
		}
		F::Prediction.Finish(pPlayer);
		speedShoting = true;
		ticksToLand = Positions.size();
	}
	static int ticksToExplode = -1;
	if (speedShoting) {
		Vector angOut;
		int currentTick = Positions.size() - ticksToLand;
		myRocketSource = rocketSource(pPlayer, &(pCommand->viewangles), &angOut, &Positions.at(currentTick), true);

		if (moveCounter >= 0 && moveCounter < moves.size())
			getMoves(pCommand->viewangles, pCommand->forwardmove, pCommand->sidemove, moves[moveCounter++]);
		else {
			pCommand->forwardmove = 0; // Cancel all movement...
			pCommand->sidemove = 0;
		}
		pCommand->buttons |= IN_DUCK;
		pCommand->buttons |= 4; // IN_DUCK == 4...
		//int currentTick = gpGlobals->tickcount - speedShotStartTick;// *(int*)((DWORD)pPlayer+4428)
		

		if (currentTick < Positions.size()) {
			Vector pos = pPlayer->m_vecOrigin();
			if (currentTick - 1 >= 0) {
				extern ClientFrameStage_t g_CurFrameStage;
				if (Positions[currentTick - 1] != pos) {
					I::Cvar->ConsolePrintf("mismatch %f %f %f|%f %f %f| FrameStage == %d\n\n", Positions[currentTick - 1].x, Positions[currentTick - 1].y, Positions[currentTick - 1].z,
						pos.x, pos.y, pos.z, g_CurFrameStage);
					//pPlayer->RestoreData("PreEntityPacketReceived", 0xFFFFFFFF, 2);
					/*if (Positions[0] != pPlayer->m_vecOrigin())
						I::Cvar->ConsolePrintf("Still mismatch %f %f %f|%f %f %f\n\n", Positions[0].x, Positions[0].y, Positions[0].z,
							pPlayer->m_vecOrigin().x, pPlayer->m_vecOrigin().y, pPlayer->m_vecOrigin().z);
					else
						I::Cvar->ConsolePrintf("no more mismatch\n");*/
				}
				else
					I::Cvar->ConsolePrintf("%f %f %f|%f %f %f| FrameStage == %d\n\n", Positions[currentTick - 1].x, Positions[currentTick - 1].y, Positions[currentTick - 1].z,
						pos.x, pos.y, pos.z, g_CurFrameStage);

			}
			//if (currentTick - 1 >= 0 && currentTick -1 < Positions.size() && Positions[currentTick-1] != pPlayer->m_vecOrigin())
				
			Vector endPosLocal;
			
			QAngle angStanding;
			Vector angOutStanding;

				//Vector myRocketSourceStanding = rocketSource(pPlayer, &angStanding, &angOutStanding, &Positions[currentTick], false);
				//int ticksToExplode = (int)(dist(myRocketSource, endPosLocal) / (1100.f*0.015f))+1;


				//int ticksToExplodeStanding = (int)(myRocketSourceStanding.DistTo(endPos) / (1100.f * 0.015f)) + 1;
				
				ticksToExplode = (int)(myRocketSource.DistTo(endPos) / (1100.f * 0.015f)) + 2;

				/*if (ticksToExplodeStanding != ticksToExplode)
					I::Cvar->ConsolePrintf("ticksToExplodeStanding = %d\nticksToExplode = %d\n\n", ticksToExplodeStanding, ticksToExplode);*/

					/*if (ticksToLand == ticksToExplode + 2)
						I::Cvar->ConsolePrintf("z\n\n");
					if (ticksToLand == ticksToExplode && (ticksToExplode+1 > 3))
						I::Cvar->ConsolePrintf("x\n\n");
					else if(ticksToLand == ticksToExplode && ticksToExplode+1 <= 3)
						I::Cvar->ConsolePrintf("y\n\n");*/
						// land one tick before rocket reaches endPos for explosion???
						// +1 tick to shoot, + 1 tick to explode?
				if (ticksToLand == ticksToExplode/*(timeToLand - (timeToExplode)) <0.01f*/) {//Equal exactly????? Im guessing they don't have to be equal exactly. I think the rocket should explode once your
					//pPlayer->m_flNextAttack();
					pCommand->buttons |= 1;

					speedShoting = false;
					Vector a = Positions[currentTick] + Vector(0.f, 0.f, 45.f);
					I::Cvar->ConsolePrintf("%f, %f, %f\n%f %f %f\n%f, %f, %f\n%f %f %f\n%f %f %f\n", myRocketSource.x, myRocketSource.y, myRocketSource.z, pCommand->viewangles.x, pCommand->viewangles.y, pCommand->viewangles.z,
						desiredRocketEndPos.x, desiredRocketEndPos.y, desiredRocketEndPos.z, endPos.x, endPos.y, endPos.z, a.x, a.y, a.z);
					
					/*Ray_t myRay;
					CTraceFilterWorldOnly filter;
					trace_t myTrace;
					Vector end = myRocketSource + 9999 * angOut;
					myRay.Init(myRocketSource, end);
					I::EngineTrace->TraceRay(myRay, 0x46004003, &filter, &myTrace);
					endPos = myTrace.endpos;*/
				}
				/*else if (ticksToLand == (ticksToExplodeStanding + 1))
					I::Cvar->ConsolePrintf("x\n\n");*/
				else if (ticksToLand == ticksToExplode-1 && Positions.size() >= 1) {
					Vector predictedLandingPos = Positions[Positions.size()-1];
					Vector m_vecVelocity = pPlayer->m_vecVelocity();
					float horzVelAng = atan2(m_vecVelocity.y, m_vecVelocity.x);
					extern float unitsBack;
					for (int i = -10; i <= 10; ++i) {
						float unitsBack2 = unitsBack + 5.f*i;
						
						desiredRocketEndPos = Vector(predictedLandingPos.x - (cos(horzVelAng) * unitsBack2), predictedLandingPos.y - (sin(horzVelAng) * unitsBack2), predictedLandingPos.z);
						myRocketSource = rocketSource(pPlayer, &(pCommand->viewangles), &angOut, &Positions[currentTick], true);
						ticksToExplode = (int)(myRocketSource.DistTo(endPos) / (1100.f * 0.015f)) + 2;
						if (ticksToLand == ticksToExplode) {
							I::Cvar->ConsolePrintf("units Back: %f\n", unitsBack2);
							pCommand->buttons |= 1;
							speedShoting = false;
							break;
						}
					}
					desiredRocketEndPos = Vector(predictedLandingPos.x - (cos(horzVelAng) * unitsBack), predictedLandingPos.y - (sin(horzVelAng) * unitsBack), predictedLandingPos.z);
					
				}
				--ticksToLand;

		}
		else {
			speedShoting = false;
			//Positions.clear();
			/*free(positions2D);
			positions2D = NULL;*/
		}
		
		/*z vel is 0 and your horizontal velocity isn't fully slowed down by friction yet. Although maybe you don't get nearly as much speed as when the rocket
explodes on the tick you land. (Failed speedshots with a big red damage bar...)*/
	}
	else if(ticksToExplode-- > 0)
		pCommand->buttons |= IN_DUCK;
}

