#include "Strafe.h"
// since wishdir is a unit vector, magnitude of acceleration is equal to accelspeed...
// get the maximum positive change in velocity (or max positive acceleration).
#include "../Prediction/Prediction.h"
#undef min
#undef max
#include <algorithm>
#define a forward[0]
#define b right[0]
#define c forward[1]
#define d right[1]
int getTicksToStopFromFriction(C_TFPlayer* pPlayer, float currentWalkSpeed);
extern std::vector<Vector> Positions;
void strafe(C_TFPlayer* pPlayer, float *forwardmove, float *sidemove) {


	if ((GetAsyncKeyState('Q') & 1) == 0)
		return;
	static int rightOrLeft = 1;

	Vector wishdir = Vector(rightOrLeft * -pPlayer->m_vecVelocity().y, rightOrLeft * pPlayer->m_vecVelocity().x, 0);
	rightOrLeft *= -1;
	wishdir *= (30 * 30) / wishdir.Length();
	Vector forward, right, up;
	AngleVectors(pPlayer->EyeAngles(), &forward, &right, &up);
	forward[2] = 0;
	right[2] = 0;
	VectorNormalize(forward);
	VectorNormalize(right);
	float determinant = a * d - b * c;
	//Vector2D move;
	if (determinant != 0) {
		//move[0] = (e / determinant) * (right[1] * vel[0] - forward[1] * vel[1]);
		//move[1] = (e / determinant) * (-right[0] * vel[0] + forward[0] * vel[1]);
		*forwardmove = (1.f/determinant) * (d * wishdir[0] - b * wishdir[1]);
		*sidemove = (1.f/determinant) * (-c * wishdir[0] + a * wishdir[1]);
		print("%f %f %f\n", pPlayer->m_vecVelocity().x, pPlayer->m_vecVelocity().y, pPlayer->m_vecVelocity().z);
	}
}


void strafe4(C_TFPlayer* pPlayer, float* forwardmove, float* sidemove) {
	if ((GetAsyncKeyState('Q') & 1) == 0)
		return;
	Vector vel = pPlayer->m_vecVelocity();
	vel.z = 0;
	float b2 = vel.Length();
	float a2 = acos(-vel.x / vel.Length());
	float x = 3.14159;
	float firstDerivative;
	float secondDerivative;
	int iterations = 0;
	while (abs(firstDerivative = -b2 * cos(a2 - 2 * x) + 30 * cos(x)) > 0.05 && ++iterations)
		x -= (firstDerivative / (secondDerivative = -2 * (b2 * sin(a2 - 2 * x) + 15 * sin(x))));
	if ((secondDerivative = -2 * (b2 * sin(a2 - 2 * x) + 15 * sin(x))) > 0)
		x += 3.14159;

	float angle = x - a2;
	Vector wishvel = Vector(cos(angle), sin(angle), 0);
	wishvel *= (30 / 0.15);
	Vector forward, right, up;
	AngleVectors(pPlayer->EyeAngles(), &forward, &right, &up);
	forward[2] = 0;
	right[2] = 0;
	VectorNormalize(forward);
	VectorNormalize(right);
	float determinant = a * d - b * c;
	//Vector2D move;
	if (determinant != 0) {
		//move[0] = (e / determinant) * (right[1] * vel[0] - forward[1] * vel[1]);
		//move[1] = (e / determinant) * (-right[0] * vel[0] + forward[0] * vel[1]);
		*forwardmove = (1.f / determinant) * (d * wishvel[0] - b * wishvel[1]);
		*sidemove = (1.f / determinant) * (-c * wishvel[0] + a * wishvel[1]);
		Vector wishdir2 = Vector(*forwardmove * forward[0] + *sidemove * right[0],
			*forwardmove * forward[1] + *sidemove * right[1], 0);
		VectorNormalize(wishdir2);
		float currentspeed = pPlayer->m_vecVelocity().Dot(wishdir2);
		print("%f %f %f\ncurrenespeed = %f\n", pPlayer->m_vecVelocity().x, pPlayer->m_vecVelocity().y, pPlayer->m_vecVelocity().z, currentspeed);
	}

}

//old void strafe2(C_TFPlayer* pPlayer, float* forwardmove, float* sidemove) {
//	
//	if ((GetAsyncKeyState('Q') & 1) == 0)
//		return;
//	Vector forward;
//	Vector vel = pPlayer->m_vecVelocity();
//	vel.z = 0;
//	float b2 = /*pPlayer->EyeAngles()[YAW]*(3.14159/180) - */atan(vel.y / vel.x);
//	float x = 3.14159 / 2;
//	float a2 = vel.Length();
//	float firstDerivative, secondDerivative;
//	int iterations = 0;
//	while (firstDerivative = (30 - a2 * cos(x)) * sin(b2 - x) + a2 * sin(x) * cos(b2 - x) > 0.05 && ++iterations)
//		x -= firstDerivative / (secondDerivative = 2 * (a2 * sin(x) * sin(b2 - x) + (a2 * cos(x) - 15) * cos(b2 - x)));
//	if (2 * (a2 * sin(x) * sin(b2 - x) + (a2 * cos(x) - 15) * cos(b2 - x)) > 0)
//		x += 3.14159;
//	/*if (2 * (a2 * sin(x) * sin(b2 - x) + (a2 * cos(x) - 15) * cos(b2 - x)) > 0) {
//		x = 0;
//		while (abs(firstDerivative = ((30 - a2 * cos(x)) * sin(b2 - x) + a2 * sin(x) * cos(b2 - x))) > 0.05 && ++iterations)
//			x += firstDerivative / (secondDerivative = 2 * (a2 * sin(x) * sin(b2 - x) + (a2 * cos(x) - 15) * cos(b2 - x)));
//	}*/
//	firstDerivative = (30 - a2 * cos(x)) * sin(b2 - x) + a2 * sin(x) * cos(b2 - x);
//	secondDerivative = 2 * (a2 * sin(x) * sin(b2 - x) + (a2 * cos(x) - 15) * cos(b2 - x));
//
//
//	/*while(abs(firstDerivative = (30 * sin(b2 - x) - a2 * sin(b2 - 2 * x))) > 0.05 && ++iterations)
//		x -= firstDerivative / (secondDerivative = (2 * a2 * cos(b2 - 2 * x) - 30 * cos(b2 - x)));*/
//
//	Vector wishvel = Vector(cos(x), sin(x), 0);
//	wishvel *= (30 / 0.15);
//	Vector right, up;
//	AngleVectors(pPlayer->EyeAngles(), &forward, &right, &up);
//	forward[2] = 0;
//	right[2] = 0;
//	VectorNormalize(forward);
//	VectorNormalize(right);
//	float determinant = a * d - b * c;
//	//Vector2D move;
//	if (determinant != 0) {
//		//move[0] = (e / determinant) * (right[1] * vel[0] - forward[1] * vel[1]);
//		//move[1] = (e / determinant) * (-right[0] * vel[0] + forward[0] * vel[1]);
//		*forwardmove = (1.f / determinant) * (d * wishvel[0] - b * wishvel[1]);
//		*sidemove = (1.f / determinant) * (-c * wishvel[0] + a * wishvel[1]);
//		Vector wishdir2 = Vector(*forwardmove * forward[0] + *sidemove * right[0],
//			*forwardmove * forward[1] + *sidemove * right[1], 0);
//		VectorNormalize(wishdir2);
//		float currentspeed = pPlayer->m_vecVelocity().Dot(wishdir2);
//		print("%f %f %f\ncurrenespeed = %f\n", pPlayer->m_vecVelocity().x, pPlayer->m_vecVelocity().y, pPlayer->m_vecVelocity().z, currentspeed);
//	}
//
//}
inline unsigned int getSign(float f) {
	return (*(unsigned int*)&f) >> 31;
}

bool accelerate(C_TFPlayer* pPlayer, Vector2D* wishvel,/*float *forwardmove, float *sidemove*/ Vector2D angles, bool abc = false);
static int initialCosAngle;
void strafe2(C_TFPlayer* pPlayer, float* forwardmove, float* sidemove) {
	static bool strafing;
	static Vector lastVel, lastAngle, endPos;
	static Vector2D angles;
	
	if (pPlayer->m_hGroundEntity() != NULL) {
		strafing = false;
		return;
	}
	if (!strafing) {
		if ((GetAsyncKeyState('Q') & 1)) {
			strafing = true; 
			initialCosAngle = getSign(pPlayer->m_vecVelocity().x * angles.x + pPlayer->m_vecVelocity().y * angles.y);
		}
		else
			return;
	}
	else if ((GetAsyncKeyState('Q') & 1)) {
		strafing = false;
		return;
	}
	float angle = (pPlayer->EyeAngles()[YAW]) * (3.14159f / 180.f);
	angles = Vector2D(cos(angle), sin(angle));
	
	/*if(!accelerate(pPlayer, forwardmove, sidemove, angles))
		strafing = false;*/
	Vector2D wishvel;
	if (!accelerate(pPlayer, &wishvel, angles))
		strafing = false;
	getMoves(pPlayer->EyeAngles(), *forwardmove, *sidemove, wishvel);
}

//  
bool accelerate(C_TFPlayer* pPlayer, Vector2D *wishvel,/*float *forwardmove, float *sidemove*/ Vector2D angles, bool usePredictionVel) {
	
	Vector vel;
	if (usePredictionVel)
		vel = F::Prediction.getVel();
	else
		vel = pPlayer->m_vecVelocity();
	//Vector angles = endPos - pPlayer->m_vecOrigin();
	//Vector angles = 10000*lastAngle - lastVel;
	//lastVel = vel;
	//lastVel.z = 0;
	//VectorNormalize(angles);
	
	constexpr float pi = 3.14159;
	float a2 = vel.x, b2 = vel.y, c2 = atan(angles.y / angles.x) + (pi / 2);//(pPlayer->EyeAngles()[YAW]) * (3.14159f / 180.f) + (pi / 2);//(pPlayer->EyeAngles()[YAW]) * (3.14159f / 180.f);
	float firstDerivative, secondDerivative;
	int iterations = 0;
	int previous = getSign(vel.x * angles.x + vel.y * angles.y);
	//constexpr int boundsSize = 6;
	//float bounds[boundsSize] = {2 * (atan((b2 + sqrt(a2 * a2 + b2 * b2 - 900)) / (a2 + 30)) - pi), 0, 2 * atan((b2 - sqrt(a2 * a2 + b2 * b2 - 900)) / (a2 + 30)), 0, 2 * atan((b2 + sqrt(a2 * a2 + b2 * b2 - 900)) / (a2 + 30))};
	//bounds[1] = -c2 + (int)((bounds[2] + c2) / pi) * pi;
	//bounds[3] = -c2 + (int)((bounds[4] + c2) / pi) * pi;
	//bounds[3] = -c2 + (int)((bounds[4] + c2) / pi) * pi;
	//bounds[1] = bounds[3] - pi;
	//float bound1 = atan(a2 / b2);
	float bound1 = 2 * (atan((b2 + sqrt(a2 * a2 + b2 * b2 - 36)) / (a2 - 6)));
	float bound2 = 2 * (atan((b2 + sqrt(a2 * a2 + b2 * b2 - 900)) / (a2 + 30)));
	/*float bounds[] = {2 * (atan((b2 - sqrt(a2 * a2 + b2 * b2 - 36)) / (a2 - 6))), 2 * (atan((b2 + sqrt(a2 * a2 + b2 * b2 - 900)) / (a2 + 30))),
	2 * (atan((b2 + sqrt(a2 * a2 + b2 * b2 - 900)) / (a2 + 30))), 2 * (atan((b2 + sqrt(a2 * a2 + b2 * b2 - 36)) / (a2 - 6)))};*/
	//, 2 * (atan((b2 - sqrt(a2 * a2 + b2 * b2 - 36)) / (a2 - 6)) + pi),2 * (atan((b2 + sqrt(a2 * a2 + b2 * b2 - 900)) / (a2 + 30) + pi)) };

	float x, localMax, globalMax = -999999, argMax, globalMin = 999999;

	//float vecAngle = atan(vel.y / vel.x);
	//float limits[] = { 2 * atan((b2 - sqrt(a2 * a2 + b2 * b2)) / a2), 2 * atan((b2 + sqrt(a2 * a2 + b2 * b2)) / a2) };
	float limits[] = { 2 * (atan((b2 - sqrt(a2 * a2 + b2 * b2 - 36)) / (a2 - 6))),  2 * (atan((b2 + sqrt(a2 * a2 + b2 * b2 - 36)) / (a2 - 6))) };

	//float limits[] = { 2 * (atan((a2 - sqrt(a2 * a2 + b2 * b2 - 36)) / (b2 - 6))),  2 * (atan((a2 + sqrt(a2 * a2 + b2 * b2 - 36)) / (b2 - 6))) };
	//float bounds[] = { 2 * (atan((b2 - sqrt(a2 * a2 + b2 * b2 - 900)) / (a2 + 30))), 2 * (atan((b2 + sqrt(a2 * a2 + b2 * b2 - 900)) / (a2 + 30))) };
	float inflection[] = { c2 + pi / 2, c2 + (3 * pi) / 2 };
	constexpr int limitsSize = sizeof(limits) / sizeof(limits[0]);
	/*bool(*comparison)(float, float);
	if (previous == 0) {
		comparison = [](float a3, float a4) {return a3 > a4; };
		globalMax = 9999999.f;
	}
	else {
		comparison = [](float a3, float a4) {return a3 < a4; };
		globalMax = -9999999.f;
	}*/
	
	for (int i = 0; i < limitsSize; ++i) {
		//x = (bounds[i] + bounds[i + 1]) / 2.f; // initial guess
		if (limits[i] < 0)
			limits[i] += 2 * pi;
		x = limits[i];

		/*if (c2-(pi/2) > limits[i])
			argMax = c2-(pi/2);
		else*/
		{
			bool greaterThan = true;
			//int n = (int)((bounds[i] + c2) / pi);
			//inflection = n * pi - c2;
			//if (bounds[i] < limits[i]) {

			//	//inflection = n * pi - c2;
			//	//x = (inflection + limits[i]) / 2;
			//	greaterThan = false;
			//}
			//else {
			//	//inflection = (n + 1) * pi - c2;
			//	x = (inflection + limits[i]) / 2;
			//}



			iterations = 0;
			//if (abs(localMax = ((30 - (a2 * sin(x) + b2 * cos(x))) * (sin(x) * cos(c2) + cos(x) * sin(c2)))) > globalMax){

			if (abs(localMax = ((30 - (a2 * cos(x) + b2 * sin(x))) * (cos(x) * cos(c2) + sin(x) * sin(c2)))) > globalMax) {
				//if (abs(localMax = ((30 - (a2 * cos(x) + b2 * sin(x))) * (cos(x) * cos(c2) + sin(x) * sin(c2)))) > globalMax) {
				//Vector wishdir = Vector(sin(x), cos(x), 0);
				Vector wishdir = Vector(cos(x), sin(x), 0);
				//float currentspeed = vel.Dot(Vector(cos(x), sin(x), 0));
				float currentspeed = vel.Dot(wishdir);
				Vector nextVel = Vector((vel.x + (30 - currentspeed) * wishdir[0]), vel.y + (30 - currentspeed) * wishdir[1], 0);
				//float angleBetweenVectors = (nextVel.x*angles.x+nextVel.y*angles.y)/nextVel.Length();
				float cosAngle = (nextVel.x * angles.x + nextVel.y * angles.y);// / nextVel.Length();
				//float sinAngle = (nextVel.Cross(angles)).Length() / nextVel.Length();
				//if (getSign(vel.x + (30 - currentspeed) * cos(localMax)) == getSign(sin(c2)) && getSign(vel.y + (30 - currentspeed) * sin(localMax)) == getSign(cos(c2))) {
				//if(-(pi/2.f) <= angleBetweenVectors && angleBetweenVectors <= (pi/2.f)){

				if (getSign(cosAngle) == 0) { // if it's positive
					//if (pPlayer->m_vecVelocity().Dot(Vector(cos(x), sin(x), 0)) > 30.f)
					if (pPlayer->m_vecVelocity().Dot(wishdir) > 30.f)
						print("wrong...\n");
					globalMax = abs(localMax);
					argMax = x;
					
				}
				else if (previous == 1) {
					globalMax = -abs(localMax);
					argMax = x;
				}
			}
			
			//if((c2 - pi) > limits[i])
			//	if (localMax = (abs(c2-pi) > globalMax) {
			//		Vector wishdir = Vector(cos(x), sin(x), 0);
			//		//float currentspeed = vel.Dot(Vector(cos(x), sin(x), 0));
			//		float currentspeed = vel.Dot(wishdir);
			//		Vector nextVel = Vector((vel.x + 36 * wishdir[0]), vel.y + 36 * wishdir[1], 0);

			//		if (getSign(cosAngle) == 0) { // if it's positive
			//		//if (pPlayer->m_vecVelocity().Dot(Vector(cos(x), sin(x), 0)) > 30.f)
			//			if (pPlayer->m_vecVelocity().Dot(wishdir) > 30.f)
			//				print("wrong...\n");
			//			globalMax = abs(localMax);
			//			argMax = x;
			//		}
			//	}

			//if (comparison(secondDerivative = 2 * a2 * cos(c2 - 2 * x) - 2 * b2 * sin(c2 - 2 * x) - 30 * cos(c2 - x), 0)) {
			//if((secondDerivative = 2 * a2 * sin(c2 + 2 * x) - 2 * b2 * cos(c2 + 2 * x) + 30 * sin(c2 + x)) < 0){
		//	if ((inflection[i] > limits[i] && inflection[i] < bounds[i]) || (inflection[i] < limits[i] && inflection[i] > bounds[i]))
		//		x = (inflection[i] + limits[i]) / 2;
		//	bool next = true;
		//	while (abs(firstDerivative = -a2 * cos(c2 + 2 * x) - b2 * sin(c2 + 2 * x) + 30 * cos(c2 + x)) > 0.05 && ++iterations) {
		//	//while(abs(firstDerivative = -a2 * sin(c2 - 2 * x) - b2 * cos(c2 - 2 * x) + 30 * sin(c2 - x)) > 0.05 && ++iterations){
		//		//secondDerivative = 2 * a2 * cos(c2 - 2 * x) - 2 * b2 * sin(c2 - 2 * x) - 30 * cos(c2 - x);
		//		secondDerivative = 2 * a2 * sin(c2 + 2 * x) - 2 * b2 * cos(c2 + 2 * x) - 30 * sin(c2 + x);
		//		x -= firstDerivative / secondDerivative;
		//		if (greaterThan) {
		//			if (x < limits[i] || x > bounds[i]) {
		//				x = limits[i];
		//				next = false;
		//				break;
		//				//goto next;
		//			}
		//		}
		//		else {
		//			if (x > limits[i] || x < bounds[i]) {
		//				x = limits[i];
		//				next = false;
		//				break;
		//				//goto next;
		//			}
		//		}

		//	}
		//	if (next) {
		//		//}
		//		//if (comparison(globalMax, (localMax = ((30 - (a2 * cos(x) + b2 * sin(x))) * (cos(x) * sin(c2) * sin(x) * cos(c2)))))) {
		//		//if(abs(localMax = ((30 - (a2 * cos(x) + b2 * sin(x))) * (cos(x) * sin(pi/2-c2) + sin(x) * cos(pi/2-c2)))) > globalMax){
		//		/*const float currentvel = sin(c2) * vel.x + cos(c2) * vel.y;
		//		const float vel1 = (sin(c2) * (vel.x + (30 - (a2 * cos(x) + b2 * sin(x))) * sin(x)) + cos(c2) * (vel.y + (30 - (a2 * cos(x) + b2 * sin(x))) * cos(x))) - currentvel;*/
		//		//if ((localMax = abs(vel1)) > globalMax) {
		//		if (abs((localMax = ((30 - (a2 * cos(x) + b2 * sin(x))) * (cos(x) * cos(c2) + sin(x) * sin(c2))))) > globalMax) {
		//			float currentspeed = vel.Dot(Vector(cos(x), sin(x), 0));
		//			Vector nextVel = Vector((vel.x + (30 - currentspeed) * cos(x)), vel.y + (30 - currentspeed) * sin(x), 0);
		//			//float angleBetweenVectors = (nextVel.x*angles.x+nextVel.y*angles.y)/nextVel.Length();
		//			float cosAngle = (nextVel.x * angles.x + nextVel.y * angles.y) / nextVel.Length();
		//			//float sinAngle = (nextVel.Cross(angles)).Length() / nextVel.Length();
		//			//if (getSign(vel.x + (30 - currentspeed) * cos(localMax)) == getSign(sin(c2)) && getSign(vel.y + (30 - currentspeed) * sin(localMax)) == getSign(cos(c2))) {
		//			if (getSign(cosAngle) == 0) {
		//				if (pPlayer->m_vecVelocity().Dot(Vector(cos(x), sin(x), 0)) > 30.f)
		//					print("wrong...\n");
		//				globalMax = abs(localMax);
		//				argMax = x;
		//			}
		//		}
		//		//else if (localMax == globalMax) {
		//		//	if(c2 > 0 && vel1 > 0) // if you're looking left

		//		//}
		//	}
		//	/*next:
		//	;*/
			/*if (globalMax == -999999) {
				print("error");
				return false;
			}*/
		}
		//for (int i = 0; i < boundsSize - 1; ++i) {
		//	
		//	x = (bounds[i] + bounds[i + 1]) / 2.f; // initial guess
		//	//if ((secondDerivative = 2 * a2 * sin(c2 + 2 * x) - 2 * b2 * cos(c2 + 2 * x) + 30 * sin(c2 + x)) > 0) { // look for mins...
		//		while (abs(firstDerivative = -a2 * cos(c2 + 2 * x) - b2 * sin(c2 + 2 * x) + 30 * cos(c2 + x)) > 0.05 && ++iterations)
		//			x -= firstDerivative / (secondDerivative = 2 * a2 * sin(c2 + 2 * x) - 2 * b2 * cos(c2 + 2 * x) + 30 * sin(c2 + x));
		//		//if ((localMax = ((30 - (a2 * cos(x) + b2 * sin(x))) * (cos(x) * sin(c2) * sin(x) * cos(c2)))) > globalMax) {
		//			if (pPlayer->m_vecVelocity().Dot(Vector(cos(x), sin(x), 0)) > 30.f)
		//				continue;
		//			//globalMax = localMax;
		//			argMax = x;
		//		//}
		//	//}
		//}
		
	}
	x = c2-(pi/2);
	/*if (x < 0)
		x += 2 * pi;*/
	if (vel.x * cos(x) + vel.y * sin(x) <= -6 && abs(localMax = (36 * (cos(x) * cos(c2) + sin(x) * sin(c2)))) > globalMax){
	//if (((limits[1] > x && x > limits[0]) || (limits[0] > x && x > limits[1])) && abs(localMax = (36 - (cos(x) * cos(c2) + sin(x) * sin(c2)))) > globalMax) {
		Vector wishdir = Vector(cos(x), sin(x), 0);
		//float currentspeed = vel.Dot(Vector(cos(x), sin(x), 0));
		float currentspeed = vel.Dot(wishdir);
		Vector nextVel = Vector((vel.x + 36 * wishdir[0]), vel.y + 36 * wishdir[1], 0);
		//float angleBetweenVectors = (nextVel.x*angles.x+nextVel.y*angles.y)/nextVel.Length();
		float cosAngle = (nextVel.x * angles.x + nextVel.y * angles.y);// / nextVel.Length();
		//float sinAngle = (nextVel.Cross(angles)).Length() / nextVel.Length();
		//if (getSign(vel.x + (30 - currentspeed) * cos(localMax)) == getSign(sin(c2)) && getSign(vel.y + (30 - currentspeed) * sin(localMax)) == getSign(cos(c2))) {
		//if(-(pi/2.f) <= angleBetweenVectors && angleBetweenVectors <= (pi/2.f)){
		if (getSign(cosAngle) == 0) { // if it's positive
					//if (pPlayer->m_vecVelocity().Dot(Vector(cos(x), sin(x), 0)) > 30.f)
			if (pPlayer->m_vecVelocity().Dot(wishdir) > 30.f)
				print("wrong...\n");
			globalMax = abs(localMax);
			argMax = x;
		}
		else if (previous == 1) {
			globalMax = -abs(localMax);
			argMax = x;
		}
	}
	x = c2  + (pi/2);
	if (x < 0)
		x += 2 * pi;
	 //+ pi; 
	if(vel.x * cos(x) + vel.y*sin(x) <= -6 && abs(localMax = (36 * (cos(x) * cos(c2) + sin(x) * sin(c2)))) > globalMax){
	//if (((limits[1] > x && x > limits[0]) || (limits[0] > x && x > limits[1])) && abs(localMax = (36 - (cos(x) * cos(c2) + sin(x) * sin(c2)))) > globalMax) {
		Vector wishdir = Vector(cos(x), sin(x), 0);
		//float currentspeed = vel.Dot(Vector(cos(x), sin(x), 0));
		float currentspeed = vel.Dot(wishdir);
		Vector nextVel = Vector((vel.x + 36 * wishdir[0]), vel.y + 36 * wishdir[1], 0);
		//float angleBetweenVectors = (nextVel.x*angles.x+nextVel.y*angles.y)/nextVel.Length();
		float cosAngle = (nextVel.x * angles.x + nextVel.y * angles.y);// / nextVel.Length();
		//float sinAngle = (nextVel.Cross(angles)).Length() / nextVel.Length();
		//if (getSign(vel.x + (30 - currentspeed) * cos(localMax)) == getSign(sin(c2)) && getSign(vel.y + (30 - currentspeed) * sin(localMax)) == getSign(cos(c2))) {
		//if(-(pi/2.f) <= angleBetweenVectors && angleBetweenVectors <= (pi/2.f)){
		if (getSign(cosAngle) == 0) { // if it's positive
					//if (pPlayer->m_vecVelocity().Dot(Vector(cos(x), sin(x), 0)) > 30.f)
			if (vel.Dot(wishdir) > 30.f)
				print("wrong...\n");
			globalMax = abs(localMax);
			argMax = x;
		}
		else if (previous == 1) {
			globalMax = -abs(localMax);
			argMax = x;
		}
		
	}
	if (globalMax == -999999) {
		print("error\n");
		return false;
	}
	//argMax += pi/2;
	//Vector wishvel = Vector(cos(argMax), sin(argMax), 0);
	*wishvel = Vector2D(cos(argMax), sin(argMax));
	////Vector wishvel = Vector(sin(argMax), cos(argMax), 0);
	*wishvel *= 240;//(30 / 0.15);
	//Vector forward, right, up;
	//AngleVectors(pPlayer->EyeAngles(), &forward, &right, &up);
	//forward[2] = 0;
	//right[2] = 0;
	//VectorNormalize(forward);
	//VectorNormalize(right);
	//float determinant = a * d - b * c;
	//Vector2D move;
	static int multiplier = 1;
	//Vector wishdir2 = Vector(cos(argMax), sin(argMax), 0);
	//float currentspeed = pPlayer->m_vecVelocity().Dot(wishdir2);
	//acceleration = Vector((currentspeed - 30) * wishdir2.x, (currentspeed - 30) * wishdir2.y, 0);

	//if (determinant != 0) {
	//	//move[0] = (e / determinant) * (right[1] * vel[0] - forward[1] * vel[1]);
	//	//move[1] = (e / determinant) * (-right[0] * vel[0] + forward[0] * vel[1]);
	//	*forwardmove = (1.f / determinant) * (d * wishvel[0] - b * wishvel[1]);
	//	*sidemove = (1.f / determinant) * (-c * wishvel[0] + a * wishvel[1]);
	//	Vector wishdir2 = Vector(*forwardmove * forward[0] + *sidemove * right[0],
	//		*forwardmove * forward[1] + *sidemove * right[1], 0);
	//	VectorNormalize(wishdir2);
	//	float currentspeed = pPlayer->m_vecVelocity().Dot(wishdir2);
	//	float currentvel = sin(c2) * vel.x + cos(c2) * vel.y;
	//	//lastVel = Vector(vel.x + (30 - currentspeed) * wishdir2[0], vel.y + (30 - currentspeed) * wishdir2[1], 0);
	//	float vel1 = (sin(c2) * (vel.x + (30 - currentspeed) * wishdir2[0]) + cos(c2) * (vel.y + (30 - currentspeed) * wishdir2[1])) - currentvel;

	//	print("%f %f %f\ncurrenespeed = %f\n", pPlayer->m_vecVelocity().x, pPlayer->m_vecVelocity().y, pPlayer->m_vecVelocity().z, currentspeed);
	//	//print("Predicted vel: %f %f\nWith max accelspeed: %f %f\nWhen currentspeed = 36: %f\n", pPlayer->m_vecVelocity().x+(30 - currentspeed) * wishdir2[0], pPlayer->m_vecVelocity().y+(30 - currentspeed) * wishdir2[1], pPlayer->m_vecVelocity().x + 36 * wishdir2[0], pPlayer->m_vecVelocity().y + 36 * wishdir2[1], (sin(c2) * vel.x + 30 * wishdir2[0] + cos(c2) * vel.y + 30 * wishdir2[1]));
	//	Vector wishdir3 = Vector(multiplier * vel.y, multiplier * -vel.x, 0);
	//	multiplier *= -1;
	//	VectorNormalize(wishdir3);
	//	float vel2 = (sin(c2) * (vel.x + 30 * wishdir3[0]) + cos(c2) * (vel.y + 30 * wishdir3[1])) - currentvel;
	//	//print("when currentspeed = 30: %f\n", (sin(c2) * vel.x + 30 * wishdir2[0] + cos(c2) * vel.y + 30 * wishdir2[1]));

	//	if (abs(vel1) < abs(vel2))
	//		print("current next vel: %f vel with currentspeed 0: %f vel.x: %f vel.y: %f yaw: %f\n", vel1, vel2, a2, b2, c2);
	//	return true;
	//}
	return true;
}

void strafeToPoint(C_TFPlayer* pPlayer, CUserCmd* cmd) {
	static std::vector<Vector2D> moves;
	static bool strafing;
	static Vector lastVel, lastAngle, endPos;
	static int counter = 0;
	static bool rightDirection = false;
	static int frictionTicks = -1;
	if (frictionTicks != -1) {
		frictionTicks++;
		if (pPlayer->m_vecVelocity() == Vector(0, 0, 0)) {
			print("Actual # of ticks to stop from friction %d\n", frictionTicks);
			frictionTicks = -1;
		}
	}

	if (pPlayer->m_hGroundEntity() != NULL) {
		if (counter == moves.size() + 1) {
			print("Predicted ticks to stop from friction: %d\n", getTicksToStopFromFriction(pPlayer, pPlayer->m_vecVelocity().Length()));
			frictionTicks = 0;
			counter = 0;
			moves.clear();
		}
		if (counter == moves.size() && counter != 0) {
			print("Friction?: %f\nActual Landing Pos: %f %f %f\n",pPlayer->m_flFriction(), pPlayer->m_vecOrigin().x, pPlayer->m_vecOrigin().y, pPlayer->m_vecOrigin().z);
			++counter;
		}
		
		strafing = false;
		return;
	}
	if (!strafing) {
		if ((GetAsyncKeyState('Z') & 1)) {
			
			strafing = true;
			float angle = (pPlayer->EyeAngles()[YAW]) * (3.14159f / 180.f);
			Vector forward, start = pPlayer->m_vecOrigin() + I::GameMovement->GetPlayerViewOffset(true);
			Ray_t myRay;
			CTraceFilterWorldOnly filter;
			AngleVectors(pPlayer->EyeAngles(), &forward, NULL, NULL);
			trace_t myTrace;
			UTIL_TraceLine(start, start + forward * 9999, MASK_SOLID_BRUSHONLY, &filter, &myTrace);
			endPos = myTrace.endpos;
			
			rightDirection = false;
			//angles = Vector(cos(angle), sin(angle), 0);
			moves.clear();
		}
	}
	else if ((GetAsyncKeyState('Z') & 1)) {
		strafing = false;
		return;
	}

	//Vector vel = pPlayer->m_vecVelocity();
	//float deltaX, timeToLand;
	////pPlayer->m_vecOrigin().x - endPos.x;
	//Vector2D wishvel;
	//timeToLand = (-vel.z - sqrt(vel.z * vel.z - 4.f * -400.f * abs(endPos.z - pPlayer->m_vecOrigin().z))) / (2.f * -400.f);
	//while (strafing) {
	//	deltaX = endPos.x - F::Prediction.m_MoveData.m_vecAbsOrigin.x;
	//	//timeToLand = (-F::Prediction.m_MoveData.m_vecVelocity.z - sqrt(F::Prediction.m_MoveData.m_vecVelocity.z * F::Prediction.m_MoveData.m_vecVelocity.z - 4.f * -400.f * abs(endPos.z - F::Prediction.m_MoveData.m_vecAbsOrigin.z))) / (2.f * -400.f);
	//	vel = F::Prediction.m_MoveData.m_vecVelocity;
	//	float forwardmove, sidemove;
	//	float desiredVelx = deltaX / timeToLand;
	//	if (!rightDirection) {
	//		Vector difference = endPos - F::Prediction.m_MoveData.m_vecAbsOrigin;//- pPlayer->m_vecOrigin(); // or should you subtract playerShootPos??
	//		Vector difference2 = difference - vel;
	//		//float cosAngle = acos(vel.x * difference.x + vel.y * difference.y / (vel.Length() * difference.Length()));
	//		difference2.z = 0;
	//		vel.z = 0;
	//		//float cosAngle = (vel.x * difference2.x + vel.y * difference2.y) / (vel.Length() * difference2.Length());
	//		VectorNormalize(difference2);
	//		Vector wishdir = Vector(difference2.x, difference2.y, 0);
	//		VectorNormalize(wishdir);
	//		float maxAccelspeed = (30 - vel.Dot(wishdir));
	//		if (maxAccelspeed > 36)
	//			maxAccelspeed = 36;
	//		//float nextXvel = vel.x + accelspeed * wishdir.x;
	//		//float neededAccelspeed = (desiredVelx - vel.x) / wishdir.x;
	//		float minAccelspeed = abs(vel.x / wishdir.x);
	//		if (minAccelspeed <= maxAccelspeed) {
	//			float desiredAccelspeed = (desiredVelx - vel.x) / wishdir.x;
	//			if (desiredAccelspeed <= maxAccelspeed) { // if you can go the exact speed
	//				wishvels.push_back(wishdir * desiredAccelspeed);
	//				strafing = false;

	//			}
	//			else if() // if you will go too fast
	//			else if (deltaX / vel.x > timeToLand) { // if you won't go fast enough...
	//				VectorNormalize(difference);
	//				Vector2D angles = Vector2D(difference.x, difference.y);
	//				accelerate(pPlayer, &wishvel, angles);
	//			}
	//		}
	//		else {
	//			/*wishdir *= 240;
	//			getMoves(pPlayer, forwardmove, sidemove, wishdir);*/
	//			rightDirection = true;
	//			goto label;
	//		}
	//	}
	//	else {
	//		label:
	//		if (deltaX / vel.x < timeToLand) {
	//			
	//			Vector wishdir = (Vector(-vel.x, -vel.y, 0) / vel.Length());
	//			float accelspeed;
	//			//if (abs(vel.x - desiredVelx) <= 36) {
	//			if (abs(accelspeed = (desiredVelx - vel.x) / (0.15 * wishdir.x)) <= 36) {
	//				wishdir *= accelspeed;
	//				strafing = false;
	//				rightDirection = false;
	//				counter = 0;
	//			}
	//			else
	//				wishdir *= 240.f;
	//			//getMoves(pPlayer, forwardmove, sidemove, wishdir);
	//		}
	//	}
	//	//forwardmoves.push_back(forwardmove);
	//	//sidemoves.push_back(sidemove);
	//	wishvels.push_back(wishvel);
	//	F::Prediction.m_MoveData.m_flForwardMove = forwardmove;
	//	F::Prediction.m_MoveData.m_flSideMove = sidemove;
	//	F::Prediction.ProcessMovement(pPlayer);
	//	timeToLand -= 0.015f;
	//}

	

	if (strafing) {
		counter = 0;
		F::Prediction.Start(pPlayer, cmd);
		strafeToPoint2(pPlayer, cmd, &moves, endPos);
		F::Prediction.Finish(pPlayer);
		strafing = false;
	}
	if (counter < moves.size()) 
		getMoves(pPlayer->GetAbsAngles(), cmd->forwardmove, cmd->sidemove, moves[counter++]);

}

//friend operator::
//extern CUSTOMEVERTEX *positions2D;

int calcTicksInAir(C_TFPlayer* pPlayer);

extern float unitsBack;
extern Vector desiredRocketEndPos;
float walkToSpeed(const Vector& initialVel, const Vector& desiredVel, Vector& desiredLandPos, int& n/*float initalSpeed, float desiredSpeed*/);
void strafeToPoint2(C_TFPlayer *pPlayer, CUserCmd *cmd,/* std::vector<Vector2D> *moves,*/std::vector<Vector2D> *wishvels, const Vector &endPos,  bool speedShoting, bool ducked) {

	if (ducked) {
		F::Prediction.m_MoveData.m_nButtons |= IN_DUCK;
		F::Prediction.m_MoveData.m_nOldButtons &= ~IN_DUCK;
	}
	else
		F::Prediction.m_MoveData.m_nButtons &= ~IN_DUCK;// haven't tested this...
	//F::Prediction.Start(pPlayer, cmd);
	Positions.clear();
	//float forwardmove, sidemove;
	Vector2D wishvel;
	//forwardmoves.clear(); sidemoves.clear();
	wishvels->clear();
	//while (pPlayer->m_hGroundEntity() == NULL) {
	Vector vel = pPlayer->m_vecVelocity();
	float deltaX, timeToLand;
	//pPlayer->m_vecOrigin().x - endPos.x;
	
	//timeToLand = (-vel.z - sqrt(vel.z * vel.z - 4.f * -400.f * abs(endPos.z - pPlayer->m_vecOrigin().z))) / (2.f * -400.f);
	bool strafing = true;
	bool rightDirection = false;
	int ticksToLand = calcTicksInAir(pPlayer); // counts ticks while ground == NULL
	Vector posToCheck, velToCheck;
	bool checkPos = false;
	// Do you move with your old velocity for the current tick and only change it the current tick, or do you move with your new velocity???
	while (strafing && ticksToLand > 0) {
		if (F::Prediction.getVel().z == 0)
			break;
		vel = F::Prediction.m_MoveData.m_vecVelocity;
		vel.z = 0;
		//deltaX = endPos.x - F::Prediction.m_MoveData.m_vecAbsOrigin.x;
		//timeToLand = (-F::Prediction.m_MoveData.m_vecVelocity.z - sqrt(F::Prediction.m_MoveData.m_vecVelocity.z * F::Prediction.m_MoveData.m_vecVelocity.z - 4.f * -400.f * abs(endPos.z - F::Prediction.m_MoveData.m_vecAbsOrigin.z))) / (2.f * -400.f);
		//deltaY = 
		/*Vector delta = (endPos - (F::Prediction.m_MoveData.m_vecAbsOrigin + vel * 0.015));
		Vector desiredVel = delta / (timeToLand - 0.015f);
		delta.z = 0;*/

		Vector delta = (endPos - (F::Prediction.m_MoveData.m_vecAbsOrigin));
		delta.z = 0;
		Vector desiredVel = delta / (ticksToLand*0.015f);
		//Vector otherDesiredVel = delta / timeToLand;

		
		float forwardmove, sidemove;
		//float desiredVelx = deltaX / timeToLand;
		int nextTick = -1;
		

		if (!rightDirection) {
			Vector difference = endPos - F::Prediction.m_MoveData.m_vecAbsOrigin;//- pPlayer->m_vecOrigin(); // or should you subtract playerShootPos??
			//Vector difference = endPos - F::Prediction.m_MoveData.m_vecAbsOrigin + 0.015 * vel;
			difference.z = 0;
			Vector difference2 = difference - vel;
			//float cosAngle = acos(vel.x * difference.x + vel.y * difference.y / (vel.Length() * difference.Length()));
			difference2.z = 0;

			//float cosAngle = (vel.x * difference2.x + vel.y * difference2.y) / (vel.Length() * difference2.Length());
			VectorNormalize(difference2);
			Vector wishdir = Vector(difference2.x, difference2.y, 0);
			float desiredAccelspeed = (desiredVel.x - vel.x) / (wishdir.x); // why do I call this accelspeed???

			/*float maxAccelspeed = (30 - vel.Dot(wishdir));
			if (maxAccelspeed > 36)
				maxAccelspeed = 36;*/
				//float nextXvel = vel.x + accelspeed * wishdir.x;
				//float neededAccelspeed = (desiredVelx - vel.x) / wishdir.x;
				//float minAccelSpeed = -vel.x / ( wishdir.x);//abs(vel.x / wishdir.x);

			// first check if you can move at the right speed directly
			float a2 = (difference.x * difference.x + difference.y * difference.y);
			float b2 = (-2 * (vel.x * difference.x + vel.y * difference.y));
			float c2 = -36 * 36 + vel.x * vel.x + vel.y * vel.y;
			/*float d2 = (-b2 + sqrt(b2 * b2 - 4 * a2 * c2)) / (2 * a2);
			float e2 = (-b2 - sqrt(b2 * b2 - 4 * a2 * c2)) / (2 * a2);*/
			float e2;
			wishvel = Vector2D(desiredVel.x - vel.x, desiredVel.y - vel.y);
			float wishspd = wishvel.Length();
			wishspd = wishspd > 30 ? 30 : wishspd;
			float accelspeed = wishspd - vel.Dot(wishdir);
			accelspeed = accelspeed > 36 ? 36 : accelspeed;

			if (wishvel.Length() <= /*36*/accelspeed) {
				strafing = false;
			}
			//if (/*-vel.Length() */0 <= desiredAccelspeed && desiredAccelspeed <= 36) { // if you can go the exact speed
			//	//wishvels->push_back(Vector2D(wishdir.x, wishdir.y) * desiredAccelspeed);
			//	wishvel = Vector2D(wishdir.x, wishdir.y) * desiredAccelspeed;
			//	strafing = false;
			//}
			
			// this is unncessarily complicated. In this case, currentspeed = 0 since you are accelerating exactly orthogonally (No, it's not actually this explation is wrong. wishdir is orthogonal to 
			// checks if the length of (projection of vel on to difference)/0.15f is smaller than 240. 240 is the max magnitude wishvel could have.
			// need to divide by 0.15 because of the way accelspeed is calculated (sv_accelerate*frametime = 10*0.015 = 0.15)
			//else if ((wishvel = (Vector((vel.Dot(difference) / (difference.Length()*difference.Length())) * difference - vel).AsVector2D()/0.15f)).Length() < 240) {
			// it is smaller than (30/0.15f) this is needed so that actualAccelspeed is always 0.15*wishvel.Length()

			// there is a better way to do this (can try to find the angle which allows you to go furthest along the line in one dimension. would need to solve
			// numerically)
			else if ((wishvel = (Vector((vel.Dot(difference) / (difference.Length()*difference.Length())) * difference - vel).AsVector2D()/0.15f)).Length() < (30/0.15f)) {
				if (wishvel.Length() != 0) {
					Vector2D wishdir = wishvel / wishvel.Length();
					float currentspeed = vel.x * wishdir.x + vel.y * wishdir.y;

					// I have not been actually checking that std::max(std::min(30.f, wishvel.Length()-currentspeed), 0.f) is smaller than 0.15f *wishvel.Length()
					// but maybe currentspeed must always be negative...
					float actualAccelspeed = std::min(std::max(std::min(30.f, wishvel.Length() - currentspeed), 0.f), 0.15f * wishvel.Length());

					velToCheck = vel + Vector(wishvel.x, wishvel.y, 0) * 0.15f;

					posToCheck = F::Prediction.m_MoveData.m_vecAbsOrigin + velToCheck * 0.015f;

					float maxDistNoAccelerating = (velToCheck.Length() * 0.015f) * (ticksToLand - 1);
					float nextDist = (endPos.AsVector2D() - posToCheck.AsVector2D()).Length();
					if (maxDistNoAccelerating >= nextDist) {
						rightDirection = true;
						checkPos = true;
					}
					else // else continue accelerating
						rightDirection = false;
					//Vector predictedNextPos = pos + vel + (wishvel*0.15f);
				}
			}

			// now check if you can at least move in the right direction (check if you can move on multiple of difference)
			//else if ((e2 = (-b2 - sqrt(b2 * b2 - 4 * a2 * c2)) / (2 * a2)) > 0 || (e2 = (-b2 + sqrt(b2 * b2 - 4 * a2 * c2)) / (2 * a2)) > 0) {
			//	difference *= e2;
			//	difference2 = difference - vel;
			//	difference2.z = 0;
			//	float alsoBestAccelspeed = VectorNormalize(difference2);
			//	wishdir = Vector(difference2.x, difference2.y, 0);
			//	float bestAccelSpeed = (difference.x - vel.x) / wishdir.x;
			//	// if you check the next line in the debugger, you can see that the actual accelspeed is not equal to bestAccelspeed, so these calculations must be wrong...
			//	float actualAccelspeed = std::min(std::max(std::min(30.f, bestAccelSpeed) - (vel.x * wishdir.x + vel.y * wishdir.x), 0.f), 0.15f * bestAccelSpeed);
			//	if (delta.x / (vel.x+bestAccelSpeed*wishdir.x) > timeToLand-0.015f) { // if you won't go fast enough...
			//	//if (deltaX / vel.x > timeToLand){
			//		VectorNormalize(difference);
			//		Vector2D angles = Vector2D(difference.x, difference.y) / difference.Length();
			//		accelerate(pPlayer, &wishvel, angles, true);
			//	}
			//	else{
			//		wishvel = Vector2D(wishdir.x, wishdir.y) * bestAccelSpeed;
			//		rightDirection = true;
			//	}
			//}
			
			

			//else if(-vel.Length() <= minAccelSpeed && minAccelSpeed <= 36){
			//	if (deltaX / vel.x > timeToLand) { // if you won't go fast enough...
			//		VectorNormalize(difference);
			//		Vector2D angles = Vector2D(difference.x, difference.y)/difference.Length();
			//		
			//		accelerate(pPlayer, &wishvel, angles, true);
			//	}
			//	else { 
			//		// get the best accelspeed here...
			//		rightDirection = true;
			//		wishvel = Vector2D(wishdir.x, wishdir.y) * minAccelSpeed;
			//		//goto label;
			//	}
			//}
			else {
				/*wishdir *= 240;
				getMoves(pPlayer, forwardmove, sidemove, wishdir);*/
				VectorNormalize(difference);
				Vector2D angles = Vector2D(difference.x, difference.y)/difference.Length();
				accelerate(pPlayer, &wishvel, angles, true);
			}
		}
		else {
			label:
			//if (deltaX / vel.x < timeToLand) { 
				
				Vector2D wishdir = (Vector2D(-vel.x, -vel.y) / vel.Length()); // this is wishdir...
				//float accelspeed = (desiredVel.x - vel.x) / (wishdir.x); // this assumes that you only need to slow down...
				//if (abs(vel.x - desiredVelx) <= 36) {
				//if (abs(accelspeed = (desiredVelx - vel.x) / (/*0.15 **/ wishvel.x)) <= 36) {
				float accelspeed = (vel.Length() - desiredVel.Length() ) / 0.15f;
				if(/*-vel.Length()*/ 0 <= accelspeed && accelspeed <= 240){ 
					wishvel = wishdir*accelspeed;
					float actualAccelspeed = std::min(std::max(std::min(30.f, accelspeed) - (vel.x * wishdir.x + vel.y * wishdir.y), 0.f), 0.15f * accelspeed);
					strafing = false;
					rightDirection = false;
				}
				else
					wishvel = wishdir*240.f;
				
			//}
		}
		label2:
		//forwardmoves.push_back(forwardmove);
		//sidemoves.push_back(sidemove);
		wishvels->push_back(wishvel);
		getMoves(F::Prediction.m_MoveData.m_vecViewAngles, F::Prediction.m_MoveData.m_flForwardMove, F::Prediction.m_MoveData.m_flSideMove, wishvel);
		Vector lastPos = F::Prediction.ProcessMovement(pPlayer);
		// this is for checking that your vel is correctly pointed towards the endpos once you have turned that way.
		if (checkPos) {
			 
			Vector difference = posToCheck - endPos;
			float xScale = difference.x / velToCheck.x;
			float yScale = difference.y / velToCheck.y;
			checkPos = false; // put a breakpoint here to check values
		}
		Positions.push_back(lastPos);
		//timeToLand -= 0.015f;
		--ticksToLand;
	}
	F::Prediction.m_MoveData.m_flForwardMove = 0;
	F::Prediction.m_MoveData.m_flSideMove = 0;
	vel = F::Prediction.getVel();
	while (F::Prediction.getVel().z != 0) {
		wishvels->push_back(Vector2D(0, 0));
		Positions.push_back(F::Prediction.ProcessMovement(pPlayer));
	}
	print("DesiredLandingPos: %f %f %f\nPredicted Landing Pos: %f %f %f\n", endPos.x, endPos.y, endPos.z, Positions.back().x, Positions.back().y, Positions.back().z);
	if (speedShoting) {
		float horzVelAng = atan2(vel.y, vel.x);
		desiredRocketEndPos = Vector(Positions.back().x - (cos(horzVelAng) * unitsBack), Positions.back().y - (sin(horzVelAng) * unitsBack), Positions.back().z);
	}
	//while(F::Prediction.getVel().z != 0){
	//	Vector vel = F::Prediction.getVel();
	//	Vector difference = endPos - F::Prediction.getOrigin();//- pPlayer->m_vecOrigin(); // or should you subtract playerShootPos??
	//	difference.z = 0;
	//	VectorNormalize(difference);
	//	Vector2D angles = Vector2D(difference.x, difference.y);
	//	//accelerate(pPlayer, &forwardmove, &sidemove, angles);
	//	accelerate(pPlayer, &wishvel, angles, true);
	//	getMoves(F::Prediction.m_MoveData.m_vecViewAngles, F::Prediction.m_MoveData.m_flForwardMove, F::Prediction.m_MoveData.m_flSideMove, wishvel);
	//	F::Prediction.ProcessMovement(pPlayer);
	//	Positions.push_back(F::Prediction.getOrigin());
	//	wishvels->push_back(wishvel);
	//}
	//F::Prediction.Finish(pPlayer);
	/*if (positions2D != NULL)
		free(positions2D);
	positions2D = (CUSTOMVERTEX*)malloc(Positions.size() * sizeof(CUSTOMVERTEX));*/
 }

 //void strafeToPoint3(C_TFPlayer* pPlayer, CUserCmd* cmd,/* std::vector<Vector2D> *moves,*/std::vector<Vector2D>* wishvels, const Vector& endPos, const Vector2D &landingAngle, bool speedShoting, bool ducked) {


	// accelerate(pPlayer, )
 //}

/*	Attempt to land at a point with 0 vel.
	If it cannot land at the point at 0 vel should it
	1) land directly at the point with non-zero vel?
	2) land at a nearby point with 0 vel???
	3) 
*/	
 //void strafeToPoint0Vel() {
	// // after you have gotten to the point where you are in the right direction. calculate the # of ticks to stop
	// int ticksToStop = (vel / 36) ? (vel % 36) == 0 : (vel / 36) + 1; // you are unlikely to land exactly at the endpos if you try to stop as quickly as possible
 //}

void getMoves(const QAngle &angles, float &forwardmove, float &sidemove, const Vector2D& wishdir) {
	Vector forward, right, up;
	AngleVectors(angles, &forward, &right, &up);
	forward[2] = 0;
	right[2] = 0;
	VectorNormalize(forward);
	VectorNormalize(right);
	//float determinant = forward[0] * right[1] - right[0] * forward[1];
	float determinant = a * d - b * c;
	//wishdir *= 240.f;
	if (determinant != 0) {
		//move[0] = (e / determinant) * (right[1] * vel[0] - forward[1] * vel[1]);
		//move[1] = (e / determinant) * (-right[0] * vel[0] + forward[0] * vel[1]);
		forwardmove = (1 / determinant) * (d * wishdir[0] - b * wishdir[1]);
		sidemove = (1 / determinant) * (-c * wishdir[0] + a * wishdir[1]);
	}
	return;
}

Vector posAtCrosshair (C_TFPlayer *pPlayer, bool ducked/*, Vector &desiredRocketEndPos*/) {
	Vector forward, start = pPlayer->m_vecOrigin() + I::GameMovement->GetPlayerViewOffset(ducked);
	Ray_t myRay;
	CTraceFilterWorldOnly filter;

	AngleVectors(pPlayer->EyeAngles(), &forward, NULL, NULL);
	trace_t myTrace;
	UTIL_TraceLine(start, start + forward * 9999, MASK_SOLID_BRUSHONLY, &filter, &myTrace);
	//desiredRocketEndPos = myTrace.endpos;
	return myTrace.endpos;
}


float walkToSpeed(const Vector& initialVel, const Vector& desiredVel, Vector &desiredLandPos, int &n/*float initalSpeed, float desiredSpeed*/) {
	constexpr float sv_stopspeed = 100, sv_friction = 4, frametime = 0.015f;
	constexpr float a2 = sv_stopspeed * sv_friction * frametime;
	n = (int)((desiredVel.Length() - initialVel.Length()) / (36 - a2));
	float distance = n * initialVel.Length() + (36 - a2) * (n * (n + 1) / 2);
	float last = desiredVel.Length() - (initialVel.Length() + n * (36 - a2)) + a2;

	// ???
	distance += last;
	if (last != 0)
		++n;
	Vector dir = desiredVel / desiredVel.Length();
	desiredLandPos = desiredRocketEndPos - dir * distance;
	return last;
}

// this is like walkToSpeed except that you assume that the desiredvel is in the direction that you landed
 float walkToSpeed2(const float initialSpeed, Vector& desiredLandPos, int& n/*float initalSpeed, float desiredSpeed*/) {
	// land at a place that is 0.8 seconds of movement (starting from 0 velocity) away to get to the desired point. (0.8 seconds is the amount of time
	// it takes to shoot a rocket and the minimum amount of time before you may have to shoot the ground rocket). What if you're unable to land
	// at that place at 0 velocity? then just land further back while keeping in mind how much time you have till the next rocket explodes...

	// can manually count in game how many ticks this takes.

	// then subtract this distance from desiredLandingPos
	return 0;
 }


//// get the (minimum)?? # of ticks to walk to a certain location starting from a specified location all while ending with the desired velocity and starting with whatever velocity.
//int ticksToWalkToVel(const Vector2D& initialVel, const Vector2D& desiredVel, const Vector2D& landingPos, const Vector2D& endPos) {
//	// first walk to a position that is on the line with direction vector desiredVel and has the point endPos on it.
//	// when you get there, make sure your velocity is in the desiredVel direction...
//	// Vector walkHere = endPos - desiredVel*;
//	//float maxSpeedAfterFriction = 240-240 * 4 * 1 * 0.015f; // currentWalkSpeed -= currentWalkSpeed*sv_friction * m_surfaceFriction * frametime;
//	float maxSpeedAfterFriction = 225.6f;
//	float maxAngleRadians = 0.141916070221;
//
//	Vector2D currentPos = landingPos;
//	//while ((endPos.x - currentPos.x) / desiredVel.x != (endPos.y - currentPos.y) / desiredVel.y) // if currentPos can be written as (endPos - desiredVel * c) where c is some constant
//	//// then currentPos is on the line (it should only get on the line with the right speed)
//	//	;
//	Vector2D currentVel = initialVel;
//	Vector2D wishdir;
//
//	// move in the direction which creates the smallest angle between the line and the velocity...
//
//	// if the angle between this vector ((endPos-desiredVel) - (currentPos + currentVel+ accelspeed * wishdir)) and the desiredVel vector can be less than
//	// or equal to 0.141916070221 radians (approx 8 degrees) (this is assuming the desiredVel length is 240) then move straight to the point (endPos-desiredVel) at that angle
//
//
//
//	Vector normalizedDesiredVel = desiredVel / desiredVel.Length();
//
//	// equation of left? line boundary: (endPos-desiredVel) + t*lastVel1
//	// equation of right? line boundary: (endPos-desiredVel) + s*lastVel2
//
//	// solve for currentPos = (endPos-desiredVel)+ t*(desiredVel+36*(normalized vector orthogonal to desireVel))+s*(desiredVel+-36*(normalized vector orthogonal to desireVel))
//
//	// if t and s are both non-positive, then currentPos is in the triangle (really not sure about this...)
//
//	// if it is in the triangle, then check to see if you can move to the point endPos-desiredVel directly 
//
//	// if in the triangle and you cannot move to the point directly, move maximally in 
//
//	// if is not in the triangle check the next triangle with lines:
//
//	// if currentPoint to the (right/left)? of line cutting through center of triangle then use lines:
//	// endPos-desiredVel-(desiredVel+36*(normalized vector orthogonal to desiredVel)) t*(desiredVel+36*(normalized vector orthogonal to desireVel))
//	// endPos - desiredVel - (desiredVel + 36 * (normalized vector orthogonal to desiredVel)) s * (desiredVel - 36 * (normalized vector orthogonal to desireVel))
//
//	// else
//	// endPos-desiredVel-(desiredVel-36*(normalized vector orthogonal to desiredVel)) t*(desiredVel+36*(normalized vector orthogonal to desireVel))
//	// endPos - desiredVel - (desiredVel - 36 * (normalized vector orthogonal to desiredVel)) s * (desiredVel - 36 * (normalized vector orthogonal to desireVel))
//
//	// repeat process 
//
//	float cosAngle = (36 * 36 + 240 * 240 - 225.6 * 225.6) / (2 * 36 * 240); // this is wrong!!!
//	float sinAngle = ; // I accidentally deleted something here and can't undo it...
//
//	Vector2D lastVel1 = desiredVel - 36 * Vector2D(sinAngle, cosAngle);
//
//	Vector2D lastVel2 = Vector2D(-lastVel1.y, lastVel1.x); // is it always supposed to be orthogonal???
//
//
//	
//	// Ax = b -> x = A^-1*b
//	Vector2D sol;
//	Vector2D bVec;
//	do {
//		bVec = currentPos - endPos + desiredVel;
//		float matrix[2][2] = { lastVel1.x, lastVel1.y, lastVel2.x, lastVel2.y };
//		float determinant = matrix[0][0] * matrix[1][1] - matrix[0][1] * matrix[1][0];
//		float inverse[2][2] = { lastVel2.y / determinant, -lastVel1.y / determinant, -lastVel2.x / determinant, lastVel1.x / determinant };
//		sol = Vector2D(bVec[0] * inverse[0][0] + bVec[1] * inverse[1][0], bVec[0] * inverse[1][0] + bVec[1] * inverse[1][1]);
//	} while (sol[0] > 0 || sol[1] > 0); // they must both be negative to stop
//
//
//	// check if you can move directly to bVec. To do so you need velocity with the same direction as the vector (currentPos-bVec)
//	Vector2D orthoNormDesiredVel = Vector2D(-desiredVel.y, desiredVel.x) / desiredVel.Length();
//
//	currentPos - bVec;
//	// if not
//
//}



// estimate seems pretty close but not exactly correct. This one does not try to slow down by pressing s...
int getTicksToStopFromFriction(C_TFPlayer* pPlayer, float currentWalkSpeed) {
	float sv_friction = 4;
	float frametime = 0.015f;
	float sv_stopspeed = 100;
	float m_surfaceFriction = pPlayer->m_flFriction();//m_flFriction is the same as m_surfaceFriction???
	int numTicks = 0;
	while (++numTicks, currentWalkSpeed > sv_stopspeed)
		currentWalkSpeed -= currentWalkSpeed*sv_friction * m_surfaceFriction * frametime;
	while (++numTicks, currentWalkSpeed > 0) // or greater than 0.1f??
		currentWalkSpeed -= (sv_stopspeed * sv_friction * m_surfaceFriction * frametime);
	return numTicks;
}

int getTicksToStopFromFrictionAndMovingBack(C_TFPlayer* pPlayer, float currentWalkSpeed) {
	float sv_friction = 4;
	float frametime = 0.015f;
	float sv_stopspeed = 100;
	float m_surfaceFriction = pPlayer->m_flFriction();//m_flFriction is the same as m_surfaceFriction???
	int numTicks = 0;
	while (currentWalkSpeed > sv_stopspeed) {
		currentWalkSpeed -= currentWalkSpeed * sv_friction * m_surfaceFriction * frametime;
		currentWalkSpeed -= 36.f;
		++numTicks;
	}
	while (currentWalkSpeed > 0) { // or greater than 0.1f??
		currentWalkSpeed -= (sv_stopspeed * sv_friction * m_surfaceFriction * frametime);
		currentWalkSpeed -= 36.f;
		++numTicks;
	}
	return numTicks;
}

