
#include "GetEndPos.h"
#include "../MovementSimulation/MovementSimulation.h"
std::vector<Vector>Positions;
Vector desiredRocketEndPos;
Vector predictedLandingPos;
CUSTOMVERTEX* positions2D;
float unitsBack = 20.f;
CMovementSimulation a;



void  GetEndPos(C_TFPlayer* pPlayer, bool WhenStopped, bool speedShoting, bool desiredPosIsLandingPos) {

	
	a.Initialize(pPlayer);
	Vector m_vecVelocity = a.GetVel();
	if (WhenStopped) {
		
		Vector vel = a.GetVel();
		while (vel.z != 0 && vel.y != 0 && vel.x != 0) {

			a.RunTick();
			Positions.push_back(a.GetOrigin());
			vel = a.GetVel();
		}
		//Positions.push_back(a.GetOrigin());
	}
	else {
		Vector vel = a.GetVel();
		while (vel.z != 0) {
			a.RunTick();
			//I::GameMovement->ProcessMovement(pPlayer, &m_MoveData);
			Positions.push_back(a.GetOrigin());
			vel = a.GetVel();
		}
		//Positions.push_back(a.GetOrigin());
	}
	a.Restore();


	//print("Positions 2 size: %d\n+tickcount == %d\nPredicted landing pos: ", Positions.size(), Positions.size() + gpGlobals->tickcount);

	if (Positions.size() >= 1) {
		//printVector(Positions[Positions.size() - 1]);
		predictedLandingPos = Positions[Positions.size() - 1];
	}

	if (speedShoting) {
		float horzVelAng = atan2(m_vecVelocity.y, m_vecVelocity.x);
		desiredRocketEndPos = Vector(predictedLandingPos.x - (cos(horzVelAng) * unitsBack), predictedLandingPos.y - (sin(horzVelAng) * unitsBack), predictedLandingPos.z);
	}
	else if (desiredPosIsLandingPos)
		desiredRocketEndPos = predictedLandingPos;
	if (positions2D != NULL)
		free(positions2D);
	positions2D = (CUSTOMVERTEX*)malloc(Positions.size() * sizeof(CUSTOMVERTEX));
}

void CFeatures_Prediction::GetEndPos(C_TFPlayer* pPlayer, bool WhenStopped, bool speedShoting, bool desiredPosIsLandingPos, bool ducked, bool clear) {
	if (clear)
		Positions.clear();
	if (ducked) {
		m_MoveData.m_nButtons |= IN_DUCK;
		m_MoveData.m_nOldButtons &= ~IN_DUCK;
	}
	else
		m_MoveData.m_nButtons &= ~IN_DUCK;// haven't tested this...
	Vector m_vecVelocity = m_MoveData.m_vecVelocity;
	if (WhenStopped) {
		while (m_MoveData.m_vecVelocity.z != 0 && m_MoveData.m_vecVelocity.y != 0 && m_MoveData.m_vecVelocity.x != 0) {
			I::GameMovement->ProcessMovement(pPlayer, &m_MoveData);
			Positions.push_back(m_MoveData.GetAbsOrigin());
		}
	}
	else {
		while (m_MoveData.m_vecVelocity.z != 0) {
			I::GameMovement->ProcessMovement(pPlayer, &m_MoveData);
			Positions.push_back(m_MoveData.GetAbsOrigin());
		}

	}
	//walkToSpeed();


	if (Positions.size() >= 1) {
		//printVector(Positions[Positions.size() - 1]);
		predictedLandingPos = Positions[Positions.size() - 1];
	}

	if (speedShoting) {
		float horzVelAng = atan2(m_vecVelocity.y, m_vecVelocity.x);
		desiredRocketEndPos = Vector(predictedLandingPos.x - (cos(horzVelAng) * unitsBack), predictedLandingPos.y - (sin(horzVelAng) * unitsBack), predictedLandingPos.z);
	}
	else if (desiredPosIsLandingPos)
		desiredRocketEndPos = predictedLandingPos;
	/*if (positions2D != NULL)
		free(positions2D);
	positions2D = (CUSTOMVERTEX*)malloc(Positions.size() * sizeof(CUSTOMVERTEX));*/
}

