
#include "Sync.h"
#include "../Hotkeys.h"

#undef max
#undef min

#include <algorithm>

extern bool customRocketEndPos;
bool customRocketEndPos = true;

bool syncing = false;
bool moveForward = false;
bool doubleSync = false;
extern bool addToRockets;
bool addToRockets;
bool getNextFmove(C_TFPlayer* pPlayer, float& nextFmove, std::vector<int>* ticks, std::vector<QAngle>* angles, std::vector<Vector>* Positions, int ticksToLand);
void getNextFmove2(C_TFPlayer* pPlayer, std::vector<Vector2D>* moves, std::vector<QAngle>* angles, std::vector<int>* endPosDists2, std::vector<Vector>* Positions2);
extern int hitWall;
int hitWall = 0;
constexpr float firedelay = 0.8f;
constexpr int firedelayticks = (int)(firedelay / 0.015f) + 1;

//Vector rocketSource2(Vector* angles, Vector* endPosp, const Vector* Position);
constexpr float latestDistance = 1100.f * (firedelay + (3 * 0.015f));

constexpr float latestDistanceTripleMaybe = 1100.f * (2 * firedelay + (3 * 0.015f));

Vector2D to2D(const Vector& vec);


enum syncType type = quint;
extern bool stopInAir;
bool stopInAir = false;
static int syncStartTick;
static int explodeTick;
static int latestTick;
static int firstBundleTicks;
static bool rocketShot = false;
static bool quint2ndBundle;
static std::vector<int>explodeTicks;
static int tickAtClosestDiff;
static std::vector<int> shotTicks;
extern Vector desiredRocketEndPos;
extern bool printOrigin;
void getOtherRocketsPos();
static float futureRocketDist;
void stop(C_TFPlayer* pPlayer, std::vector<Vector2D>* moves, std::vector<QAngle>* angles);
void processMovement(C_TFPlayer* pPlayer, std::vector<int>* endPosDists2, std::vector<QAngle>* angles, std::vector<Vector2D>* moves, std::vector<Vector>* Positions2);

bool getWishdirs(const Vector2D& startPos, const Vector2D& startVel, const int ticksToExplosion, std::vector<Vector2D>& wishdirs, int& ticksToWait);

void sync(C_TFPlayer *pPlayer, CUserCmd* pCommand) {
	static std::vector<float>endPosDists;
	static int latestTickTriple;
	static trace_t myTrace;
	static bool waitingForGroundRocket = false;
	//static bool autoDetect = true;


	static int ticksAtGround = 3;
	static bool crouched;
	static int latestTick2;
	static int ticksToLand;
	static int shot1 = -1;
	//static bool stop = false;
	static std::vector<Vector2D>moves; // should be called wishvels
	static std::vector<QAngle> angles;
	static int moveCounter2 = -1;
	static bool landAtCrossHair = true;
	static int ticksToWalk = 0;
	static float lastMultiplier;
	static bool printLandingPos = false;
	static bool getLandingPos = false;
	if (getLandingPos && pPlayer->m_hGroundEntity() != NULL) {
		getLandingPos = false;
		return;
	}
	if ((!syncing && GetAsyncKeyState(hotKeys::syncKey) & 1 && pPlayer->m_hGroundEntity() == NULL) || getLandingPos) {
		
		
		angles.clear();
		moves.clear();
		Positions.clear();
		
		Vector desiredLandingPos;

		// after you selected the explode pos, click for landing pos
		if (getLandingPos) {
			if (pCommand->buttons & IN_ATTACK) {
				pCommand->buttons &= ~IN_ATTACK;
				desiredLandingPos = posAtCrosshair(pPlayer);
				getLandingPos = false;
			}
			else
				return;
		}
		// get the place where you want the rocket to explode
		else if (type == quint || landAtCrossHair) {
			/*Vector forward, start = pPlayer->m_vecOrigin() + I::GameMovement->GetPlayerViewOffset(true);
			Ray_t myRay;
			CTraceFilterWorldOnly filter;

			AngleVectors(pPlayer->EyeAngles(), &forward, NULL, NULL);
			trace_t myTrace;
			UTIL_TraceLine(start, start + forward * 9999, MASK_SOLID_BRUSHONLY, &filter, &myTrace);
			desiredRocketEndPos = myTrace.endpos;*/
			desiredRocketEndPos = posAtCrosshair(pPlayer);
			getLandingPos = true;
			return;
		}
		
		
		F::Prediction.Start(pPlayer, pCommand);
		if (type == quint) {
			if (stopInAir)
				stop(pPlayer, &moves, &angles);
			F::Prediction.GetEndPos(pPlayer, false, false, false, false, false);
		}
		else {
			/*Implementing stop in the air could be tricky when the desiredRocketEndPos is set as your final landing pos... If it is true that you can apply the same magnitude of acceleration backwards regardless of 
			* your viewangles, then this is possible.
			if (stopInAir) 
				stop(pPlayer, &moves, &angles);*/
			if (landAtCrossHair) {
				//QAngle myAngles = pPlayer->GetAbsAngles();
				//Vector unitsBack = 50 * Vector(cos(myAngles[YAW]), sin(myAngles[YAW]), 0);
				//unitsBack = Vector(0, 50, 0); // test with this for now.
				//strafeToPoint2(pPlayer, pCommand, &moves, desiredRocketEndPos - unitsBack);

				strafeToPoint2(pPlayer, pCommand, &moves, desiredLandingPos);

				print("DesiredLandingPos: %f %f %f\n", desiredLandingPos.x, desiredLandingPos.y, desiredLandingPos.z);
				printLandingPos = true;
				//desiredRocketEndPos = Positions[Positions.size() - 1];
			}
			else
				F::Prediction.GetEndPos(pPlayer, false, false, true, false, false); // the Positions vector that it edits doesn't include your initial position.
		}
		print("desiredRocketEndPos: %f %f %f\n", desiredRocketEndPos.x, desiredRocketEndPos.y, desiredRocketEndPos.z);
		moveCounter2 = 0;
		F::Prediction.Finish(pPlayer);
		hitWall = 0;
		syncStartTick = I::GlobalVars->tickcount;
		moveForward = false;
		Vector endPosLocal;
		//Vector myRocketSource = rocketSource2(&angles, &endPosLocal, &predictedLandingPos, false);
		//Vector vecSrc = rocketSource2(&angles, NULL, &Positions[0], false);
		//Vector vecSrc = rocketSource2(&angles, NULL, &Positions[0], false);

		// will auto-detect only work in the case that you move toward the rocket endpos???
		//if(dist(vecSrc, desiredRocketEndPos) > latestDistanceTripleMaybe && )


		for (auto position = Positions.begin(); position != Positions.end(); position++) {
			QAngle angle;
			Vector vecSrc = rocketSource(pPlayer, &angle, NULL, &(*position), false);
			endPosDists.push_back(vecSrc.DistTo(endPos));
			explodeTicks.push_back((int)(vecSrc.DistTo(endPos) / (1100.f * 0.015f)) + 1);
			angles.push_back(angle);
			//explodeTicks.push_back((int)(vecSrc.DistTo(desiredRocketEndPos) / (1100.f * 0.015f)) + 2);
		}
		ticksToLand = Positions.size();
		syncing = true;
		latestTick = 0;
		latestTickTriple = 0;
		while ((latestTick < endPosDists.size()) && endPosDists[latestTick] > latestDistance) {
			++latestTick;
			if (endPosDists[latestTickTriple] > latestDistanceTripleMaybe)
				++latestTickTriple;
		}
		int minExplodeTick = INT_MAX;

		// Trying to check for quint would require that you have aim at crosshair disabled, which would require you to enable/disable something anyway.
		// Could check that you're aiming at a different plane and automatically differentiate between aim at crosshair and aim at endpos...
		//if (type == autoDetect) {
		//	int shot1 = -1, shot2;
		//	for (int s = 0; s < latestTickTriple; ++s) {
		//		int expTick = tripleSync(pCommand, s + (int)(firedelay / 0.015f) + 1, endPosDists[s]);
		//		if (expTick != -1 && expTick < minExplodeTick) {
		//			shot1 = s;
		//			shot2 = tickAtClosestDiff;
		//			minExplodeTick = expTick;
		//		}
		//	}
		//
		//	if (shot1 != -1) {
		//		syncing = false;
		//		shotTicks.push_back(shot1+syncStartTick);
		//		shotTicks.push_back(shot2+syncStartTick);
		//		shotTicks.push_back(minExplodeTick+syncStartTick);
		//		endPosDists.clear();
		//		explodeTicks.clear();
		//		Positions.clear();
		//	}
		//	else 
		//		type = doubling;
		//	
		//}
	}
	//if (type == autoDetect) {
	//	for (int i = 0; i < shotTicks.size(); ++i)
	//		if (shotTicks[i] == I::GlobalVars->tickcount) {
	//			if (shotTicks.size() == 1)
	//				pCommand->buttons = (pCommand->buttons | 2 | 4);
	//			pCommand->buttons |= 1;
	//			shotTicks.erase(shotTicks.begin() + i);
	//		}
	//}
	if (syncing) {
		

		pCommand->buttons &= ~IN_DUCK;
		static int moveCounter = -1;
		static std::vector<float>fmoves;
		static std::vector<int>endPosDists2;
		int currentTick = I::GlobalVars->tickcount - syncStartTick;
		
		if (!waitingForGroundRocket /* && (I::GlobalVars->tickcount <= (syncStartTick + Positions.size())*/) {

			//print("Tick %d\nPredicted Time to Land == %f\nActual Time to Land == %f\n", I::GlobalVars->tickcount - syncStartTick, timeToLandFn(zVels[I::GlobalVars->tickcount - syncStartTick], Positions[I::GlobalVars->tickcount - syncStartTick].z, myTrace.endpos.z), timeToLandFn(g_pMoveData->m_vecVelocity.z, pPlayer->GetAbsOrigin().z, myTrace.endpos.z));
			constexpr float thresholdDiff = 1100.f * 0.015f;// being in this range doesn't necessarily mean the rocket will explode at the same tick.
			
			
			if (type != doubling) {
				static int tickAtPlatform;
				static float myAngle;
				static float rocketShotDist;
				static int rocketShotTick;


				static int shot2 = -1;


				static bool initialized = false;
				static int ticksToNextShot = firedelayticks;

				if (currentTick >= 0 && currentTick < Positions.size()) {
					myRocketSource = rocketSource(pPlayer, &(pCommand->viewangles), NULL, &Positions[currentTick], false);
					//if(currentTick -1 >= 0)
					//if(Positions[currentTick-1] != pPlayer->m_vecOrigin())
					//	print("mismatch: Positions[%d] == %f %f %f. pPlayer->m_vecOrigin() == %f %f %f;\n", currentTick, Positions[currentTick-1].x
						//	, Positions[currentTick-1].y, Positions[currentTick-1].z, pPlayer->m_vecOrigin().x, pPlayer->m_vecOrigin().y, pPlayer->m_vecOrigin().z);

				}
				//if (customRocketEndPos/* && !(pCommand->forwardmove == 0 && pCommand->sidemove == 0)*/) {
				//	int currentTick = I::GlobalVars->tickcount - syncStartTick;
				//	myGameMovement->mv->m_flForwardMove = pCommand->forwardmove;
				//	myGameMovement->mv->m_flSideMove = pCommand->sidemove;
				//	ProcessMovementWrapper();
				//	Vector rocketSource = rocketSource2(NULL, NULL, &(myGameMovement->mv->m_vecAbsOrigin), false);
				//	int otherTicks = dist(rocketSource, desiredRocketEndPos) / (1100.f * 0.015f) + 2;
				//	if (currentTick + 1 < explodeTicks.size() && (explodeTicks[currentTick + 1] != otherTicks)) {
				//		// ensure that you really are in range in case the other option doesn't work.
				//		pCommand->forwardmove = 0;
				//		pCommand->sidemove = 0;
				//		// this doesn't ensure anything...
				//	}

				//}
				//else {
				//	pCommand->forwardmove = 0;
				//	pCommand->sidemove = 0;
				//}

				//pCommand->forwardmove = 0;
				//pCommand->sidemove = 0;
				
				static std::vector<Vector> Positions2;
				static int endPosDistsCounter = 0;
				
				if (rocketShot) {
					if (I::GlobalVars->tickcount == tickAtClosestDiff + syncStartTick || I::GlobalVars->tickcount == shot1)/* with or without the -1 the last rocket is still always one tick too late*/ { // should it be equals within a range?
						getOtherRocketsPos(); // this correctly shows the position of the rockets one tick before the rocket you're about to shoot comes out.
						pCommand->buttons |= 1;//IN_ATTACK;
						if (type != quint)
							waitingForGroundRocket = true;

					}
					else if (quint2ndBundle && I::GlobalVars->tickcount > tickAtClosestDiff + syncStartTick) { // don't start decreasing firtBundleTicks till one tick after...
						//if(I::GlobalVars->tickcount > tickAtClosestDiff + syncStartTick +1)
							--firstBundleTicks;
						if (ticksToNextShot > 0)
							--ticksToNextShot;
						if (firstBundleTicks <= 0) {
							syncing = false;
							rocketShot = false;
							quint2ndBundle = false;
							initialized = false;
							ticksToNextShot = firedelayticks;
							endPosDists2.clear();
							endPosDists.clear();
							explodeTicks.clear();
						}
					}
					if (I::GlobalVars->tickcount == shot2) {
						getOtherRocketsPos();
						pCommand->buttons |= 1;
						waitingForGroundRocket = true;
					}
				}


				if (quint2ndBundle && pPlayer->m_vecVelocity() == Vector(0, 0, 0)) {
					tickAtPlatform = I::GlobalVars->tickcount;

					if (initialized == false) {
						Vector pos = pPlayer->m_vecOrigin();
						print("origin on landing: %f %f %f\n", pos.x, pos.y, pos.z);
						Positions.clear();
						endPosDists2.clear();
						Positions2.clear();
						angles.clear();
						fmoves.clear();
						moves.clear();
						Vector rocketOrigin;
						float fMove;
						float distance;
						//Vector myPos = pPlayer->m_vecOrigin();
						//float angle = atan2(desiredRocketEndPos.y - myPos.y, desiredRocketEndPos.x - myPos.x) * 180 / M_PI;
						//myAngle = angle;
						//while (angle > 180.f)
						//	angle -= 360.f;
						//while (angle < -180.f)
						//	angle += 360.f;
						//pCommand->viewangles[YAW] = angle;

						VectorAngles(desiredRocketEndPos - pPlayer->m_vecOrigin() + I::GameMovement->GetPlayerViewOffset(false), pCommand->viewangles);
						pCommand->forwardmove = 240.f;
						//endPosDists2.push_back((int)(rocketSource(pPlayer, NULL, NULL, &(pPlayer->m_vecOrigin()), false).DistTo(desiredRocketEndPos) / (1100.f * 0.015f)) + 2);
						F::Prediction.Start(pPlayer, pCommand);
						
						Positions2.push_back(pPlayer->m_vecOrigin());
						do {
							//Vector pos = F::Prediction.ProcessMovement(pPlayer);
							processMovement(pPlayer, &endPosDists2, &angles, &moves, &Positions2);
							if (hitWall == 1) {
								syncing = false;
								rocketShot = false;
								quint2ndBundle = false;
								initialized = false;
								ticksToNextShot = firedelayticks;
								endPosDists2.clear();
								explodeTicks.clear();
								hitWall = 0;
								return;
							}
							//QAngle angle;
							//Vector src = rocketSource(pPlayer, &angle, NULL, &pos, false);
							//endPosDists2.push_back((int)(src.DistTo(endPos) / (1100.f * 0.015f)) + 2);
							//fmoves.push_back(240.f);
							//angles.push_back(angle);

						} while (pPlayer->m_hGroundEntity());
						//endPosDists2.push_back((int)(rocketSource(pPlayer, NULL, NULL, &(F::Prediction.getOrigin()), false).DistTo(desiredRocketEndPos) / (1100.f * 0.015f)) + 2);
						/*Vector lastPos = F::Prediction.m_MoveData.GetAbsOrigin();
						Vector lastVel = F::Prediction.m_MoveData.m_vecVelocity;

						F::Prediction.GetEndPos(pPlayer, false, false, false, false);
						
						F::Prediction.m_MoveData.m_vecAbsOrigin = lastPos;
						F::Prediction.m_MoveData.m_vecVelocity = lastVel;
						F::Prediction.m_MoveData.m_flForwardMove = -240.f;
						VectorAngles(desiredRocketEndPos - lastPos + I::GameMovement->GetPlayerViewOffset(false), pCommand->viewangles);
						int ticksToLand = Positions.size();
						Positions.clear();
						while (getNextFmove(pPlayer, fMove, &endPosDists2, &angles, &Positions2, --ticksToLand))
							fmoves.push_back(fMove);
						fmoves.push_back(fMove);*/
						getNextFmove2(pPlayer, &moves, &angles, &endPosDists2, &Positions2);
						F::Prediction.m_MoveData.m_flForwardMove = 0.f;
						F::Prediction.m_MoveData.m_flSideMove = 0.f;
						while (F::Prediction.getVel().z != 0) {
							processMovement(pPlayer, &endPosDists2, &angles, &moves, &Positions2);
							//F::Prediction.ProcessMovement(pPlayer);
							//QAngle angle;
							//Vector rocketOrigin = rocketSource(pPlayer, &angle, NULL, &(F::Prediction.getOrigin()), false);
							//endPosDists2.push_back((int)(rocketOrigin.DistTo(endPos) / (1100.f * 0.015f)) + 2);
							//fmoves.push_back(0);
							//angles.push_back(angle);
						}
						F::Prediction.Finish(pPlayer);
						initialized = true;
					}
					for (int i = ticksToNextShot, k = firstBundleTicks - ticksToNextShot; i < endPosDists2.size() /* && k >= firedelayticks * 2*/; ++i, --k) {
						if (endPosDists2[i] /*+1*/== k) {
							for (int j = i + firedelayticks, tripleBundleTicks = k - firedelayticks; j < endPosDists2.size() /* && tripleBundleTicks >= firedelayticks*/; ++j, --tripleBundleTicks) // rest of the ticks
								if (endPosDists2[j]  /* + 1*/ == tripleBundleTicks) {
									shot1 = i + I::GlobalVars->tickcount;// -1 cuz the rocket comes out of the position from the next tick???
									shot2 = j + I::GlobalVars->tickcount;
									print("endPosDists2[i]+1 == %d. endPosDists2[j]+1 == %d. k == %d. tripleBundleTicks == %d\n", endPosDists2[i]+1, endPosDists2[j]+1, k, tripleBundleTicks);
									moveCounter = 0;
									quint2ndBundle = false;
									initialized = false;
									ticksToNextShot = firedelayticks;
									endPosDistsCounter = 0;
									explodeTicks.clear();
									goto breakOut;
									//return;
								}
						}
					}
					breakOut: 
					pCommand->forwardmove = 0;
					pCommand->sidemove = 0;


				}
				if (moveCounter >= 0 && moveCounter < moves.size()) {
					//if (customRocketEndPos) {
					//	int currentTick = I::GlobalVars->tickcount - tickAtPlatform;
					//	myGameMovement->mv->m_flForwardMove = pCommand->forwardmove;
					//	myGameMovement->mv->m_flSideMove = pCommand->sidemove;
					//	ProcessMovementWrapper();
					//	Vector rocketSource = rocketSource2(NULL, NULL, &(myGameMovement->mv->m_vecAbsOrigin));
					//	int otherTicks =  dist(rocketSource, desiredRocketEndPos) / (1100.f * 0.015f) + 2;
					//	if (currentTick +1< endPosDists2.size() && (endPosDists2[currentTick+1] != otherTicks)) {
					//		// ensure that you really are in range in case the other option doesn't work.
					//		pCommand->forwardmove = fmoves[moveCounter];
					//		pCommand->sidemove = 0;
					//		// this doesn't ensure anything...
					//	}
					//	++moveCounter;
					//}

					//else {

					/*if (endPosDistsCounter - 1 >= 0 && endPosDistsCounter - 1 < endPosDists2.size()) {
						int ticks = (int)(rocketSource(pPlayer, NULL, NULL, NULL, false).DistTo(endPos)/(1100.f*0.015f))+2;
						if (endPosDists2[endPosDistsCounter - 1] != ticks)
							print("tick %d: endPosDists2[%d]: %d. ticks: %d\n", I::GlobalVars->tickcount, endPosDistsCounter -1, endPosDists2[endPosDistsCounter - 1], ticks);
					}
					++endPosDistsCounter;*/
					if (moveCounter < Positions2.size()) {
						if (Positions2[moveCounter] != pPlayer->m_vecOrigin())
							print("mismatch: Positions2[%d] == %f %f %f. pPlayer->m_vecOrigin() == %f %f %f;\n ", moveCounter, Positions2[moveCounter].x
								, Positions2[moveCounter].y, Positions2[moveCounter].z, pPlayer->m_vecOrigin().x, pPlayer->m_vecOrigin().y, pPlayer->m_vecOrigin().z);
						//if(angles[moveCounter] != )
					}

					pCommand->viewangles = angles[moveCounter];
					pCommand->forwardmove = moves[moveCounter][0];
					pCommand->sidemove = moves[moveCounter++][1];
					//}
				}

				if (!rocketShot) {
					int t = currentTick
						+ (int)(firedelay / 0.015f) + 1;
					if (t > latestTick) {
						/*if (autoDetect) {

						}*/
						syncing = false;
						Positions.clear();

						/*free(positions2D);
						positions2D = NULL;*/
						endPosDists.clear();
						explodeTicks.clear();
						return;
					}

					futureRocketDist = myRocketSource.DistTo(endPos) - 1100.f * 0.015f * (t - currentTick-1); // -1 cuz of the shot tick??
					firstBundleTicks = ((int)(futureRocketDist / (1100.f * 0.015f)));
					for (; t < Positions.size() && t < latestTick; ++t, --firstBundleTicks) {


						 
						//print("futureRocketDist - endPosDists[t] == %f\n", rocketDist - endPosDists[t]);
						// if (futureRocketDist/(1100.f*0.015f)) is already an integer, then maybe only add one???
						

						/*if (autoDetect) {
							explodeTick = 1 + t + firstBundleTicks + syncStartTick;
							if (explodeTick < minExplodeTick && explodeTick < nextShot && explodeTick < landingTick) {
								minExplodeTick = explodeTick;
								shootAt = I::GlobalVars->tickcount + t;
							}

						}*/
						// if you shoot at tick t it will explode in endPosDists[t] / (1100.f * 0.015f))+1 plus the one tick it take for actually shooting the rocket...
						//if(t - I::GlobalVars->tickcount < endPosDists.size())
						if (firstBundleTicks == explodeTicks[t])//((int)(endPosDists[t] / (1100.f * 0.015f)))+2 /* + 1 commenting this off cuz the rocket seems to consistently be one tick off...*/)
						{
							print("firstBundleTicks = %d\n", firstBundleTicks);
							tickAtClosestDiff = t;
							pCommand->buttons |= 1;//IN_ATTACK;
							if (type == quint)
								quint2ndBundle = true;
							rocketShot = true;
							explodeTick = t + firstBundleTicks + syncStartTick;  //idk why you need -1 to get correct tick explode is called
							print("Predicted explode tick: %d\n", explodeTick);
							break;

						}

					}
				}
			}
			else
				if (!rocketShot) {
					//static int i = 0;
					//Vector myRocketSource = rocketSource2(&(pCommand->viewangles), NULL, endPosDists[i++]);

					//float timeToLand = ((-(g_pMoveData->m_vecVelocity.z) - sqrt(g_pMoveData->m_vecVelocity.z * g_pMoveData->m_vecVelocity.z - (2 * gravity * (/*playerPos.z*/pPlayer->GetAbsOrigin().z - predictedLandingPos.z)))) / gravity);
					//int ticksToExplode = (dist(endPosDists[i++], desiredRocketEndPos) / (1100.f * 0.015f)) + 1;

					if (ticksToLand < firedelayticks) {
						syncing = false;
						//i = 0;
						Positions.clear();
						endPosDists.clear();
						explodeTicks.clear();
						/*free(positions2D);
						positions2D = NULL;*/
					}
					int currentTick = I::GlobalVars->tickcount - syncStartTick;
					if (currentTick < explodeTicks.size()) {
						int ticksToExplode = explodeTicks[currentTick];
						if ((ticksToLand--)+3 < ticksToExplode) {// if the rocket will land later than you will
							pCommand->viewangles = angles[currentTick];
							pCommand->buttons |= 1;//IN_ATTACK;
							rocketShot = true;
							explodeTick = I::GlobalVars->tickcount + ticksToExplode; // again idk why you need -1...
							endPosDists.clear();
							explodeTicks.clear();
							//i = 0;
							waitingForGroundRocket = true;
						}
					}
					else {
						Positions.clear();
						/*free(positions2D);
						positions2D = NULL;*/
						syncing = false;
						explodeTicks.clear();
					}
					//++i;
				}

				else {
					syncing = false;
					Positions.clear();
					/*free(positions2D);
					positions2D = NULL;*/
					//zVels.clear();
					endPosDists.clear();
					explodeTicks.clear();

				}
				// maybe this shouldn't be inside this if statement...
				if (moveCounter2 >= 0 && moveCounter2 < moves.size()) {
				
					getMoves(pCommand->viewangles, pCommand->forwardmove, pCommand->sidemove, moves[moveCounter2++]);
						//getMoves(pCommand->viewangles, pCommand->forwardmove, pCommand->sidemove, moves[moveCounter2++]); 

				}
				else {
					pCommand->forwardmove = 0;
					pCommand->sidemove = 0;
				}
		}
		else {
		static int ticksToWait = -1;
		static int groundCounter = 0;
		static std::vector<Vector2D> wishvels;
			if (rocketShot) {
				
				
				if (pPlayer->m_hGroundEntity() != NULL && ticksToWait == -1) {
					if (getWishdirs(pPlayer->m_vecOrigin().AsVector2D(), pPlayer->m_vecVelocity().AsVector2D(), explodeTick - I::GlobalVars->tickcount, wishvels, ticksToWait) == false) {
						moveCounter = -1;
						fmoves.clear();
						addToRockets = true;
						rocketShot = false;
						waitingForGroundRocket = false;
						// Why copy all of this????
						syncing = false;
						Positions.clear();
						/*free(positions2D);
						positions2D = NULL;*/
						endPosDists.clear();
						endPosDists2.clear();
						explodeTicks.clear();
						wishvels.clear();
						ticksToWait = -1;
						return;
					}

				}
				
				if (ticksToWait != -1 && I::GlobalVars->tickcount > ticksToWait && groundCounter < wishvels.size())
					getMoves(pPlayer->GetAbsAngles(), pCommand->forwardmove, pCommand->sidemove, wishvels[groundCounter++]);
				else {
					pCommand->forwardmove = 0;
					pCommand->sidemove = 0;
				}
				constexpr float groundDelay = 0.015;
				/*if (I::GlobalVars->tickcount >= explodeTick - ticksToWalk){
					float multiplier = I::GlobalVars->tickcount < explodeTick - 1 ? 240 : lastMultiplier;
					Vector2D wishvel(desiredRocketEndPos.x - pPlayer->m_vecOrigin().x, desiredRocketEndPos.y-pPlayer->m_vecOrigin().y);
					getMoves(pCommand->viewangles, pCommand->forwardmove, pCommand->sidemove, multiplier * (wishvel / wishvel.Length()));
				}*/
				if(I::GlobalVars->tickcount > ticksToWait+wishvels.size()/*explodeTick*/) {// > or >=???
					moveCounter = -1;
					fmoves.clear();
					addToRockets = true;
					rocketShot = false;
					waitingForGroundRocket = false;
					// Why copy all of this????
					syncing = false;
					Positions.clear();
					/*free(positions2D);
					positions2D = NULL;*/
					endPosDists.clear();
					endPosDists2.clear();
					explodeTicks.clear();
					wishvels.clear();
					ticksToWait = -1;
					groundCounter = 0;
					print("actual jump pos: %f %f\n", pPlayer->m_vecOrigin().x, pPlayer->m_vecOrigin().y);
				} 


				//if (I::GlobalVars->tickcount >=	 explodeTick - 3 /*ticksAtGround/* - 1 for 1 tick to shoot ? And one tick to explode ? ? ? */ /* - groundDelay*/) { // assume it takes two ticks for a rocket to explode after shooting at the ground...
				if (I::GlobalVars->tickcount == explodeTick - 3){
					pCommand->viewangles.x = 89.f;
					
					pCommand->buttons = (pCommand->buttons | 1 | 2 | 4); // 1 to shoot, 2 to jump and 4 to crouch (0111 = 7)
					//moveCounter = -1;
					//fmoves.clear();
					//addToRockets = true;
					//rocketShot = false;
					//waitingForGroundRocket = false;
					//// Why copy all of this????
					//syncing = false;
					//Positions.clear();
					///*free(positions2D);
					//positions2D = NULL;*/
					//endPosDists.clear();
					//endPosDists2.clear();
					//explodeTicks.clear();


				}
			}
			else {
				syncing = false;
				Positions.clear();
				/*free(positions2D);
				positions2D = NULL;*/
				endPosDists.clear();
				endPosDists2.clear();
				explodeTicks.clear();
				ticksToWait = -1;
				groundCounter = 0;

			}
		}
		if (printLandingPos == true && pPlayer->m_hGroundEntity() != NULL) {
			print("Actual Landing Pos: %f %f %f\n", pPlayer->GetAbsOrigin().x, pPlayer->GetAbsOrigin().y, pPlayer->GetAbsOrigin().z);
			printLandingPos = false;
			print("Difference between landing tick and ticks to explode: %d\n", explodeTick - pPlayer->m_nTickBase());
		}


	}
}


float floatNegative(float x) { // if the float is already negative, leave it. Else make it negative
	unsigned int* y = (unsigned int*)&x;
	unsigned int ret = (*y | (1 << 31));
	return *(float*)&ret;
}
float timeToLandFn(float zVel, float zPosStart, float zPosEnd) {
	return (((-zVel) + sqrt(zVel * zVel - (2 * 800.f * floatNegative(zPosStart - zPosEnd)))) / 800.f);
}

bool getNextFmove(C_TFPlayer *pPlayer, float& nextFmove, std::vector<int>* ticks, std::vector<QAngle> *angles, std::vector<Vector> *Positions, int ticksToLand) {

	// Should you assume a flat surface????? Probably
	Vector lastPos = F::Prediction.getOrigin();
	Vector lastVel = F::Prediction.getVel();
	QAngle angle;
	VectorAngles(desiredRocketEndPos-(lastPos + I::GameMovement->GetPlayerViewOffset(false)), angle);
	F::Prediction.m_MoveData.m_vecViewAngles = angle;
	F::Prediction.m_MoveData.m_vecAbsViewAngles = angle;
	angles->push_back(angle);
	F::Prediction.ProcessMovement(pPlayer);
	Vector pos = F::Prediction.getOrigin();
	Vector vel = F::Prediction.getVel();
	
	float deltax = pos.x - desiredRocketEndPos.x;
	float deltay = pos.y - desiredRocketEndPos.y;
	float distance = sqrt(deltax * deltax + deltay * deltay);
	float HorzSpeed = sqrt(vel.x* vel.x + vel.y* vel.y);
	float timeToHorzPos = distance / HorzSpeed;
	float timeToLand = TICKS_TO_TIME(ticksToLand);
	
	if (timeToHorzPos < timeToLand) {
		// you will go too far. Slow down
		if (ticks) {
			Vector rocketOrigin = rocketSource(pPlayer, &angle, NULL, &(F::Prediction.getOrigin()), false); // to get exact rocket origin, you would need the origin of the rocket the next tick... But you don't
			// know what your fmove next tick will be...???
			ticks->push_back((int)(rocketOrigin.DistTo(endPos) / (1100.f * 0.015f)) + 2);
			Positions->push_back(F::Prediction.m_MoveData.GetAbsOrigin());
		}
		
		nextFmove = -240.f;
		return true;
	}
	else if (timeToHorzPos > timeToLand) {

		float desiredSpeed = distance / (timeToLand+0.015f);
		Vector forward;
		AngleVectors(angle, &forward);
		forward[2] = 0; //...
		VectorNormalize(forward);
		//float d = sqrt(forward[1] * forward[1] + forward[0] * forward[0]) * I::Cvar->FindVar("sv_accel")->GetFloat()* 0.15f; //0.015f * accel;
		float d = sqrt(forward[1] * forward[1] + forward[0] * forward[0]) * 0.15f;
		float a = d * d * (forward[0] * forward[0] + forward[1] * forward[1]);
		float b = -2 * d * ((lastVel[0] * forward[0]) + (lastVel[1] * forward[1]));
		float c = lastVel[0] * lastVel[0] + lastVel[1] * lastVel[1] - (desiredSpeed * desiredSpeed);

		float e = ((-b + sqrt(b * b - 4 * a * c)) / (2 * a));
		float f = ((-b - sqrt(b * b - 4 * a * c)) / (2 * a));
		nextFmove = sqrt(e);
		nextFmove = -sqrt(f);

		float wishdir1 = nextFmove * forward[0], wishdir2 = nextFmove * forward[1];
		float wishspeed = sqrt(wishdir1 * wishdir1 * wishdir2 * wishdir2);
		wishdir1 = wishdir1 / wishspeed; wishdir2 = wishdir2 / wishspeed;
		float accelspeed = 0.15 * wishspeed;
		float wishspd = wishspeed > 30.f ? 30.f : wishspeed;
		float currentSpeed = lastVel[0] * wishdir1 + lastVel[1] * wishdir2;
		float addspeed = wishspd - currentSpeed;
		if (accelspeed > addspeed)
			accelspeed = addspeed;
		float newVel0 = lastVel[0] + accelspeed * wishdir1;
		float newVel1 = lastVel[1] + accelspeed * wishdir2;


		if (ticks) {
			F::Prediction.m_MoveData.m_vecAbsOrigin = lastPos;
			F::Prediction.m_MoveData.m_vecVelocity = lastVel;
			F::Prediction.m_MoveData.m_flForwardMove = nextFmove;
			F::Prediction.ProcessMovement(pPlayer);
			Vector rocketOrigin = rocketSource(pPlayer, NULL, NULL, &(F::Prediction.getOrigin()), false);
			ticks->push_back((int)(rocketOrigin.DistTo(endPos) / (1100.f * 0.015f)) + 2);
			Positions->push_back(F::Prediction.m_MoveData.GetAbsOrigin());
		}
		//F::Prediction.ProcessMovement(pPlayer);
		return false;
	}
	else
	{
		nextFmove = -240.f;
		return false;
	}
}


#define a forward[0]
#define b right[0]
#define c forward[1]
#define d right[1]
void getNextFmove2(C_TFPlayer* pPlayer, std::vector<Vector2D>* moves, std::vector<QAngle> *angles, std::vector<int> *endPosDists2, std::vector<Vector> *Positions2) {
	Vector lastPos = F::Prediction.m_MoveData.GetAbsOrigin();
	Vector lastVel = F::Prediction.m_MoveData.m_vecVelocity;

	/*F::Prediction.GetEndPos(pPlayer, false, false, false, false);

	F::Prediction.m_MoveData.m_vecAbsOrigin = lastPos;
	F::Prediction.m_MoveData.m_vecVelocity = lastVel;
	int ticksToLand = Positions.size();
	Positions.clear();*/
	//float timeToLand = sqrt(abs(desiredRocketEndPos.z - lastPos.z) / 12.f);
	float timeToLand = (-lastVel.z - sqrt(lastVel.z * lastVel.z - 4.f * -400.f * abs(desiredRocketEndPos.z - lastPos.z))) / (2.f * -400.f);
	Vector forward, right, up;
	Vector vel;
	Vector2D move;
	float deltax, deltay; //timeToLand;
	do { // while your speed hasn't changed direction
	
		vel = F::Prediction.getVel();
		lastPos = F::Prediction.m_MoveData.m_vecAbsOrigin;
		float e = -sqrt((240 * 240) / (vel[0] * vel[0] + vel[1] * vel[1]));
		VectorAngles(desiredRocketEndPos - F::Prediction.m_MoveData.m_vecAbsOrigin + I::GameMovement->GetPlayerViewOffset(false), F::Prediction.m_MoveData.m_vecViewAngles);
		AngleVectors(F::Prediction.m_MoveData.m_vecViewAngles, &forward, &right, &up);
		angles->push_back(F::Prediction.m_MoveData.m_vecViewAngles);
		forward[2] = 0;
		right[2] = 0;
		VectorNormalize(forward);
		VectorNormalize(right);
		// a = forward[0]; b = right[0]; c = forward[1]; d = right[1]
		//float determinant = forward[0] * right[1] - right[0] * forward[1];
		float determinant = a * d - b * c;

		if (determinant != 0) {
			//move[0] = (e / determinant) * (right[1] * vel[0] - forward[1] * vel[1]);
			//move[1] = (e / determinant) * (-right[0] * vel[0] + forward[0] * vel[1]);
			move[0] = (e / determinant) * (d * vel[0] - b * vel[1]);
			move[1] = (e / determinant) * (-c * vel[0] + a * vel[1]);
		}
		else
			; // idk
		//  CGameMovement::CheckParameters will multiply these moves by a ratio in case that it is greater than 240*240 which it usually is

		//VectorAngles(desiredRocketEndPos - F::Prediction.m_MoveData.m_vecAbsOrigin + I::GameMovement->GetPlayerViewOffset(false), F::Prediction.m_MoveData.m_vecViewAngles);
		//AngleVectors(F::Prediction.m_MoveData.m_vecViewAngles, &forward);

		//float angle = -F::Prediction.m_MoveData.m_vecViewAngles[YAW];
		////acos(vel[0])
		//Vector2D move = Vector2D(vel[0] * cos(angle) - vel[1] * sin(angle), vel[0] * sin(angle) + vel[1] * cos(angle));
		//move.NormalizeInPlace();
		//move *= -240.f;
		//lastVel = F::Prediction.getVel();
		F::Prediction.m_MoveData.m_flForwardMove = move[0];
		F::Prediction.m_MoveData.m_flSideMove = move[1];
		F::Prediction.ProcessMovement(pPlayer);
		deltax = abs(F::Prediction.m_MoveData.m_vecAbsOrigin.x - desiredRocketEndPos.x);
		deltay = abs(F::Prediction.m_MoveData.m_vecAbsOrigin.y - desiredRocketEndPos.y);
		//float deltay = F::Prediction.m_MoveData.m_vecAbsOrigin.y - desiredRocketEndPos.y;
		//float distance = sqrt(deltax * deltax + deltay * deltay);
		//float HorzSpeed = sqrt(vel.x * vel.x + vel.y * vel.y);
		float timeToXPos = deltax / F::Prediction.m_MoveData.m_vecVelocity.x;
		//float timeToHorzPos = distance / HorzSpeed;
		//timeToLand = TICKS_TO_TIME(ticksToLand--);
		if (timeToXPos > timeToLand-0.015f)
			break;
		timeToLand -= 0.015;
		Positions2->push_back(F::Prediction.getOrigin());
		moves->push_back(move);
		angles->push_back(F::Prediction.m_MoveData.m_vecViewAngles);
		Vector rocketOrigin = rocketSource(pPlayer, NULL, NULL, &F::Prediction.m_MoveData.m_vecAbsOrigin, false);
		endPosDists2->push_back(((int)(rocketOrigin.DistTo(endPos) / (1100.f * 0.015f)) + 1));
		//Vector src = rocketSource(pPlayer, NULL, NULL, &F::Prediction.getOrigin(), false);
		//endPosDists->push_back((int)(src.DistTo(endPos)/(1100.f*0.015f))+2);
	} while (true);
	//move *= -1;
	float oldDeltax = abs(lastPos.x - desiredRocketEndPos.x);
	float desiredXVel = oldDeltax / timeToLand;
	//float desiredSpeed = horzDist / timeToLand;
	float oldDeltay = abs(lastPos.y - desiredRocketEndPos.y);
	float desiredYVel = oldDeltay /timeToLand;
	Vector wishdir = Vector((forward[0] * move[0] + right[0] * move[1]), (forward[1] * move[0] + right[1] * move[1]), 0);
	float multiplier = (desiredXVel-vel.x) / (0.15 * wishdir[0]);
	float multiplier2 = (desiredYVel-vel.y) / (0.15 * wishdir[1]);
	move *= multiplier;


	float wishspeed = VectorNormalize(wishdir);
	float wishspd = wishspeed;
	if (wishspd > 30)
		wishspd = 30;

	float currentspeed = vel.Dot(wishdir);
	float addspeed = wishspd - currentspeed;
	float accelspeed = 0.15 * wishspeed;
	if (accelspeed > addspeed)
		print("wrong\n");
	F::Prediction.m_MoveData.m_vecVelocity = vel;
	F::Prediction.m_MoveData.m_vecAbsOrigin = lastPos;
	//Vector vel = F::Prediction.getVel();
	//float angle = -F::Prediction.m_MoveData.m_vecViewAngles[YAW];
	//Vector2D move = Vector2D(vel[0] * cos(angle) - vel[1] * sin(angle), vel[0] * sin(angle) + vel[1] * cos(angle));
	//move.NormalizeInPlace();
	//move *= cbrt(((vel[1] - vel[0]) / ((move[0] * move[0] + move[1] * move[1]) * (move[0] - move[1]))));
	F::Prediction.m_MoveData.m_flForwardMove = move[0];
	F::Prediction.m_MoveData.m_flSideMove = move[1];
	F::Prediction.ProcessMovement(pPlayer);
	Positions2->push_back(F::Prediction.getOrigin());
	moves->push_back(move);
	angles->push_back(F::Prediction.m_MoveData.m_vecViewAngles);
	Vector rocketOrigin = rocketSource(pPlayer, NULL, NULL, &F::Prediction.m_MoveData.m_vecAbsOrigin, false);
	endPosDists2->push_back(((int)(rocketOrigin.DistTo(endPos) / (1100.f * 0.015f)) + 1));
	F::Prediction.m_MoveData.m_flForwardMove = 0;
	F::Prediction.m_MoveData.m_flSideMove = 0;
	//Vector src = rocketSource(pPlayer, NULL, NULL, &F::Prediction.getOrigin(), false);
	//endPosDists->push_back((int)(src.DistTo(endPos) / (1100.f * 0.015f)) + 2);

}




void stop(C_TFPlayer* pPlayer, std::vector<Vector2D> *moves, std::vector<QAngle> *angles) {
	//F::Prediction.getVel().x; 
	angles->clear();
	moves->clear();
	Vector forward, right, up;
	float inverse[2][2];
	Vector vel, lastPos;
	Vector2D move;
	do { // while your speed hasn't changed direction
		vel = F::Prediction.getVel();
		lastPos = F::Prediction.m_MoveData.m_vecAbsOrigin;
		float e = -sqrt((240 * 240) / (vel[0] * vel[0] + vel[1] * vel[1]));
		VectorAngles(desiredRocketEndPos - F::Prediction.m_MoveData.m_vecAbsOrigin + I::GameMovement->GetPlayerViewOffset(false), F::Prediction.m_MoveData.m_vecViewAngles);
		AngleVectors(F::Prediction.m_MoveData.m_vecViewAngles, &forward, &right, &up);
		angles->push_back(F::Prediction.m_MoveData.m_vecViewAngles);
		forward[2] = 0;
		right[2] = 0;
		VectorNormalize(forward);
		VectorNormalize(right);
		// a = forward[0]; b = right[0]; c = forward[1]; d = right[1]
		//float determinant = forward[0] * right[1] - right[0] * forward[1];
		float determinant = a * d - b * c;
		
		if (determinant != 0) {
			//move[0] = (e / determinant) * (right[1] * vel[0] - forward[1] * vel[1]);
			//move[1] = (e / determinant) * (-right[0] * vel[0] + forward[0] * vel[1]);
			move[0] = (e / determinant) * (d * vel[0] - b * vel[1]);
			move[1] = (e / determinant) * (-c * vel[0] + a * vel[1]);
		}
		else
			; // idk
		//  CGameMovement::CheckParameters will multiply these moves by a ratio in case that it is greater than 240*240 which it usually is
		
		//VectorAngles(desiredRocketEndPos - F::Prediction.m_MoveData.m_vecAbsOrigin + I::GameMovement->GetPlayerViewOffset(false), F::Prediction.m_MoveData.m_vecViewAngles);
		//AngleVectors(F::Prediction.m_MoveData.m_vecViewAngles, &forward);
		
		//float angle = -F::Prediction.m_MoveData.m_vecViewAngles[YAW];
		////acos(vel[0])
		//Vector2D move = Vector2D(vel[0] * cos(angle) - vel[1] * sin(angle), vel[0] * sin(angle) + vel[1] * cos(angle));
		//move.NormalizeInPlace();
		//move *= -240.f;
		//lastVel = F::Prediction.getVel();
		F::Prediction.m_MoveData.m_flForwardMove = move[0];
		F::Prediction.m_MoveData.m_flSideMove = move[1];
		F::Prediction.ProcessMovement(pPlayer);
		if (*(int*)(&vel.x) >> 31 != *(int*)(&F::Prediction.m_MoveData.m_vecVelocity.x) >> 31)
			break;
		if (*(int*)(&vel.y) >> 31 != *(int*)(&F::Prediction.m_MoveData.m_vecVelocity.y) >> 31)
			break;
		Positions.push_back(F::Prediction.getOrigin());
		moves->push_back(move);
		//angles->push_back(F::Prediction.m_MoveData.m_vecViewAngles);
		//Vector src = rocketSource(pPlayer, NULL, NULL, &F::Prediction.getOrigin(), false);
		//endPosDists->push_back((int)(src.DistTo(endPos)/(1100.f*0.015f))+2);
	} while (true);
	//move *= -1;
	
	/*float temp = (forward[0] * move[0] + right[0] * move[1]);
	float temp2 = (forward[1] * move[0] + right[1] * move[1]);
	float multiplier = -sqrt(vel[0]/ (0.15 * temp * sqrt(temp * temp + temp2 * temp2)));
	float multiplier2 = -sqrt(vel[1]/ (0.15 * temp2 * sqrt(temp * temp + temp2 * temp2)));*/
	Vector wishdir = Vector((forward[0] * move[0] + right[0] * move[1]), (forward[1] * move[0] + right[1] * move[1]), 0);
	float multiplier = vel[0] / (0.15 * wishdir[0]);
	float multiplier2 = vel[1] / (0.15 * wishdir[1]);
	move *= -multiplier;

	
	float wishspeed = VectorNormalize(wishdir);
	float wishspd = wishspeed;
	if (wishspd > 30)
		wishspd = 30;
	
	float currentspeed = vel.Dot(wishdir);
	float addspeed = wishspd - currentspeed;
	float accelspeed = 0.15 * wishspeed;
	if (accelspeed > addspeed)
		print("wrong\n");
	F::Prediction.m_MoveData.m_vecVelocity = vel;
	F::Prediction.m_MoveData.m_vecAbsOrigin = lastPos;
	//Vector vel = F::Prediction.getVel();
	//float angle = -F::Prediction.m_MoveData.m_vecViewAngles[YAW];
	//Vector2D move = Vector2D(vel[0] * cos(angle) - vel[1] * sin(angle), vel[0] * sin(angle) + vel[1] * cos(angle));
	//move.NormalizeInPlace();
	//move *= cbrt(((vel[1] - vel[0]) / ((move[0] * move[0] + move[1] * move[1]) * (move[0] - move[1]))));
	F::Prediction.m_MoveData.m_flForwardMove = move[0];
	F::Prediction.m_MoveData.m_flSideMove = move[1];
	F::Prediction.ProcessMovement(pPlayer);
	Positions.push_back(F::Prediction.getOrigin());
	moves->push_back(move);
	F::Prediction.m_MoveData.m_flForwardMove = 0;
	F::Prediction.m_MoveData.m_flSideMove = 0;
	//Vector src = rocketSource(pPlayer, NULL, NULL, &F::Prediction.getOrigin(), false);
	//endPosDists->push_back((int)(src.DistTo(endPos) / (1100.f * 0.015f)) + 2);
	
}

void getOtherRocketsPos() {
	extern std::vector<std::pair<DWORD, int>> rockets;
	//constexpr int rocketPosOffset = 0x340;
	constexpr int rocketPosOffset = 0x2B8;
	// another offset??? 0x2B8
	if (rockets.size() > 0) {
		std::vector<std::pair<DWORD, int>>::iterator iter = rockets.begin();
		Vector* pos;
		print("----------------------------------------\n")
		for (; iter < rockets.end() - 1; ++iter) {
		//for (; iter < rockets.begin()+1; ++iter) {
			pos = (Vector*)(iter->first + rocketPosOffset); // location one tick behind
			print("Rocket %d at tick %d: %f %f %f. Ticks to call explode: %d. Explode called on %d\n", iter->second, I::GlobalVars->tickcount, pos->x, pos->y, pos->z, (int)(pos->DistTo(desiredRocketEndPos) / (1100.f * 0.015f)) + 1, I::GlobalVars->tickcount + (int)(pos->DistTo(desiredRocketEndPos) / (1100.f * 0.015f)) + 1);
			
		}
		pos = (Vector*)(iter->first + rocketPosOffset);
		print("Rocket %d at tick %d: %f %f %f. Ticks to call explode: %d. Explode called on %d\n", iter->second, I::GlobalVars->tickcount, pos->x, pos->y, pos->z, (int)(pos->DistTo(desiredRocketEndPos) / (1100.f * 0.015f)) + 1, I::GlobalVars->tickcount + (int)(pos->DistTo(desiredRocketEndPos) / (1100.f * 0.015f)) + 1);
		//print("----------------------------------\n");
	}
}

void processMovement(C_TFPlayer *pPlayer, std::vector<int> *endPosDists2, std::vector<QAngle> *angles, std::vector<Vector2D> *moves, std::vector<Vector> *Positions2) {
	Vector pos = F::Prediction.ProcessMovement(pPlayer);
	QAngle angle;
	Vector src = rocketSource(pPlayer, &angle, NULL, &pos, false);
	endPosDists2->push_back((int)(src.DistTo(endPos) / (1100.f * 0.015f)) + 1);
	angles->push_back(angle);
	F::Prediction.m_MoveData.m_vecViewAngles = angle;
	F::Prediction.m_MoveData.m_vecAbsViewAngles = angle;
	moves->push_back(Vector2D(F::Prediction.m_MoveData.m_flForwardMove, F::Prediction.m_MoveData.m_flSideMove));
	Positions2->push_back(F::Prediction.m_MoveData.GetAbsOrigin());

}

//constexpr float rocketSpeed = 1100.f;
//
//
//// test if your position in 0.8 seconds is before or at the same distance as the rocket from the currentPos
//// test that the rocket for the pos in 0.8 will explode in >= 0.8 seconds
//// even if this passes it doesn't necessarily mean you will be able to get a perfect triple I don't think...
//bool testCanTriple(const Vector &currentPos, const Vector &posIn0Point8) {
//	float currentDist = currentPos.distTo(desiredRocketEndPos);
//	float nextDist = posIn0Point8.distTo(desiredRocketEndPos);
//	return nextDist >= currentDist && nextDist / rocketSpeed >= 0.8;
//}
//
//// given a landing explosion time and the starting pos and speed from the point where you are gliding in the correct direction
//// get the landing pos and landing speed.
//void getLandingPosAndSpeed() {
//
//}
//

bool getWishdirs(const Vector2D &startPos, const Vector2D &startVel,const int ticksToExplosion, std::vector<Vector2D> &wishvels, int &ticksToWait) { // reach endpos with any vel (meaning going in any direction)
	Vector2D lastVel = startVel, lastPos = startPos;
	Vector2D endPos2D = desiredRocketEndPos.AsVector2D();
	float lastDistf = Vector2D(endPos2D - lastPos).Length();
	
	Vector2D nextPossibleStartVel, nextPossibleStartPos;

	int iterations = 0;
	constexpr int maxIterations = 100;

	float speed, friction, newSpeed, frictionMultiplier;

	bool rightDirection = false;
	while (iterations < maxIterations) {
		
		

		/*Vector2D wishdir = endPos2D - (lastPos + lastVel);
		wishdir *= (1 / wishdir.Length());
		wishdirs.push_back(wishdir);
		*/

		// copied from calcEquation
		speed = sqrtf(lastVel.x * lastVel.x + lastVel.y * lastVel.y);

		if (speed > 0.1) {
			friction = 0.06f * std::max(100.f, speed);

			newSpeed = std::max(speed - friction, 0.f);

			frictionMultiplier = newSpeed / speed;

			lastVel.x *= frictionMultiplier;
			lastVel.y *= frictionMultiplier;
		}
		else
			newSpeed = speed;

		nextPossibleStartVel = lastVel;
		nextPossibleStartPos = startPos + lastVel*0.015f;
		float lastDistf = -1.f;
		bool fromZero = false;
		Vector2D wishdir, wishvel;
		do {
			// try to move in rightdirection (similar to what you do in StrafeToPoint2 in Strafe.cpp)
			// take the projection of vel onto difference and subtract lastVel from that to get the distance of the orthogonal vector
			
			if (rightDirection) {
				if (lastVel.Length() != 0)
					wishdir = Vector2D(lastVel.x, lastVel.y) / lastVel.Length();
				else {
					wishdir = (endPos2D - lastPos);
					wishdir /= wishdir.Length();
				}
				wishvel = wishdir * 240.f;

			}
			else {
				Vector2D difference = endPos2D - lastPos;
				wishvel = ((lastVel.Dot(difference) / (difference.Length() * difference.Length())) * difference - lastVel) / 0.15f;
				// should check that the projection is going in the right direction or no?
				if (40.f < wishvel.Length() && wishvel.Length() < (36.f / 0.15f)) {
					rightDirection = true;
					wishdir = wishvel / wishvel.Length();

					float shouldBeZero = difference.Dot(wishdir);

					float currentspeed = lastVel.Dot(wishdir);
					float speed = lastVel.Length();
					float accel = (wishvel.Length() < 40) ? (std::max(100.f, speed) * 4 / wishvel.Length() + 1) : 10;
					float actualAccelspeed = std::min(std::max(wishvel.Length() - currentspeed, 0.f), 0.015f * accel * wishvel.Length());
					
				}
				else {
					Vector2D wishdir1 = Vector2D(-lastVel.y, lastVel.x) / lastVel.Length();
					Vector2D wishdir2 = -wishdir1;
					// if the formula cos(theta) between the vector wishdir1 and difference is smaller for wishdir1 then the same formula for wishdir2
					// then the angle is smaller (look at graph of cos(theta)...)
					// assume theta will not go over 90 (otherwise righdirection = true)
					//if (wishdir1.Dot(difference) / (wishdir1.Length()*difference.Length()) > wishdir2.Dot(difference) / (wishdir2.Length()*difference.Length()))
					if (wishdir1.Dot(difference) > wishdir2.Dot(difference))
						wishdir = wishdir1;
					else
						wishdir = wishdir2;
					wishvel = wishdir * 240.f;
				}
			}
			wishvels.push_back(wishvel);

			/*wishdir = endPos2D - (lastPos + lastVel);
			wishdir *= (1 / wishdir.Length());
			wishdirs.push_back(wishdir);*/

			//float accel (wishspeeds[i] < 40) ? (std::max(100.f, speed) * 4 / wishspeeds[i] + 1) : 10;
			float currentspeed = lastVel.x * wishdir.x + lastVel.y * wishdir.y;
			float accel = (wishvel.Length() < 40) ? (std::max(100.f, speed) * 4 / wishvel.Length() + 1) : 10;
			float accelspeed = std::min(std::max(wishvel.Length() - currentspeed, 0.f), 0.015f * accel * wishvel.Length());
			//float accelspeed = std::min(std::max(240.f - currentspeed, 0.f),36.f);// std::min(std::max(wishspeeds[i] - currentspeed, 0.f), accel * 0.015f * wishspeeds[i]);

			lastVel.x += accelspeed * wishdir.x;
			lastVel.y += accelspeed * wishdir.y;

			newSpeed = lastVel.Length();

			if (newSpeed > 240) {
				lastVel.x *= (240 / newSpeed);
				lastVel.y *= (240 / newSpeed);
			}
			constexpr float frametime = 0.015f;
			lastPos.x += frametime * lastVel.x;
			lastPos.y += frametime * lastVel.y;
			// --------------
			if (rightDirection) {
				float xScale = (endPos2D.x - lastPos.x) / lastVel.x;
				float yScale = (endPos2D.y - lastPos.y) / lastVel.y;
				float putBreakPointHere = 23.2;
			}
			//lastDist = Vector2D(endPos2D - (lastPos + lastVel)).Length();
			//float currentDistf = lastDist.Length();
			float currentDist = Vector2D(endPos2D - lastPos).Length();
			constexpr float distThreshold = 20.f;
			// if(currentDist > lastDistf)
			if (currentDist < distThreshold)
				break;
			//lastDistf = currentDist;
			if (wishvels.size() >= ticksToExplosion-iterations) {
				print("Failed to walk to endPos\n")
				wishvels.clear();
				return false; // then it's "impossible" to get close enough in time.
			}
			
			

			// copied from calcEquation
			float speed = sqrtf(lastVel.x * lastVel.x + lastVel.y * lastVel.y);

			if (speed > 0.1) {
				friction = 0.06f * std::max(100.f, speed);

				newSpeed = std::max(speed - friction, 0.f);

				frictionMultiplier = newSpeed / speed;

				lastVel.x *= frictionMultiplier;
				lastVel.y *= frictionMultiplier;
			}

			
			
		} while (true);
		if (fromZero) {
			ticksToWait = I::GlobalVars->tickcount + ticksToExplosion - wishvels.size();
			return ticksToWait >= 0; // if you wishvels.size() is greater than ticksToExplostion than you failed.
		}
		if (wishvels.size() < ticksToExplosion- iterations) {
			lastVel = nextPossibleStartVel;// then just let friction move you "randomly" for one tick and try again...
			// if the last speed becomes 0 then it doesn't become necessary to repeat the calculation...
			fromZero = (lastVel.LengthSqr() == 0);
			lastPos = nextPossibleStartPos;
			rightDirection = false;
			wishvels.clear();
		}
		else if (wishvels.size() == ticksToExplosion-iterations) {
			ticksToWait = I::GlobalVars->tickcount + iterations;
			print("Predicted pos to jump from: %f %f\n", lastPos.x, lastPos.y);
			return true;
		}
		
		++iterations;
	}
	return false;
}

