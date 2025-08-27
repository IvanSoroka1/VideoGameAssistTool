#include "rocketSource.h"

void GetProjectileFireSetupRebuilt(C_TFPlayer* player, const Vector& shootPos, Vector offset, const QAngle& ang_in, Vector& pos_out, Vector* ang_out, bool pipes)
{
	static auto cl_flipviewmodels{ I::Cvar->FindVar("cl_flipviewmodels") };

	if (!cl_flipviewmodels)
	{
		return;
	}
	if (cl_flipviewmodels->GetBool())
	{
		offset.y *= -1.0f;
	}

	Vector forward{}, right{}, up{};
	AngleVectors(ang_in, &forward, &right, &up);

	//Vector viewOffset1 = player->GetViewOffset();
	//Vector viewOffset = I::GameMovement->GetPlayerViewOffset(false);

	//auto shoot_pos = pos + Vector(0.f, 0.f, 65.f); // 65???

	//auto shoot_pos_crouched = pos + Vector(0.f, 0.f, 45.f); //+ Vector(0.f, 0.f 20.f)


	pos_out = shootPos + (forward * offset.x) + (right * offset.y) + (up * offset.z);

	//ang_out = forward;

	auto end_pos{ shootPos + (forward * 2000.0f) };

	CTraceFilterWorldOnly filter;
	trace_t tr;
	UTIL_TraceLine(shootPos, end_pos, MASK_SOLID, &filter, &tr);

	if (tr.fraction > 0.1)
		*ang_out = tr.endpos - pos_out;
	else
		*ang_out = end_pos - pos_out;
	


	//VectorAngles(end_pos - pos_out, ang_out);

}

Vector rocketSource(C_TFPlayer* pPlayer, QAngle* angles, Vector* angOut, const Vector* Position, bool crouched) {
	if (!Position)
		Position = &(pPlayer->m_vecOrigin()); // should be the origin predicted one tick in advance...

	//Vector vecShootPos = *Position + Vector(0.f, 0.f, 65.f);//pPlayer->GetViewOffset();
	Vector vecShootPos;

	Vector	vecOffset(23.5, 12.f, -3.f);
	//Vector	vecOffset(23.5, 0.f, -3.f);
	if (crouched)
	{
		vecShootPos = *Position + Vector(0.f, 0.f, 45.f);
		vecOffset.z = 8.0f;
	}
	else
		vecShootPos = *Position + I::GameMovement->GetPlayerViewOffset(false);
	QAngle myAngles;
	VectorAngles(desiredRocketEndPos - vecShootPos, myAngles);
	if (angles)
		*angles = myAngles;
	Vector vecSrc, angleOut;
	//GetProjectileFireSetupRebuilt(pPlayer, shootPosCrouched, vecOffset, *angles, vecSrc, *angOut , false);
	GetProjectileFireSetupRebuilt(pPlayer, vecShootPos, vecOffset, myAngles, vecSrc, &angleOut, false);
	/*
	QAngle angForward;
	IClientEntity* myWeapon = I::ClientEntityList->GetClientEntityFromHandle(pPlayer->m_hActiveWeapon());
	typedef void(__thiscall* GetProjectileFireSetupFn)(IClientEntity*, C_TFPlayer*, Vector, Vector*, QAngle*, bool, float);
	GetProjectileFireSetupFn GetProjectileFireSetup = *(GetProjectileFireSetupFn*)(*(DWORD*)myWeapon + 0x63C);
	GetProjectileFireSetup(myWeapon, pPlayer, vecOffset, &vecSrc, &angForward, 0, 2000.f);*/
	Ray_t myRay;
	CTraceFilterWorldOnly filter;
	trace_t myTrace;

	//CTraceFilterSimple traceFilter()
	UTIL_TraceLine(vecShootPos, vecSrc, MASK_SOLID_BRUSHONLY, &filter, &myTrace);
	vecSrc = myTrace.endpos;

	Vector end = vecSrc + 9999 * angleOut;
	myRay.Init(vecSrc, end);
	I::EngineTrace->TraceRay(myRay, MASK_SOLID, &filter, &myTrace);
	endPos = myTrace.endpos;
	if (angOut)
		*angOut = angleOut;
	return vecSrc;
}


