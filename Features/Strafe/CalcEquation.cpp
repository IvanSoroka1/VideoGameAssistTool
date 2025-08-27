#include <vector>
#include "../../nlopt.hpp"
#include <iostream>


#include "../../SDK/SDK.h"

#undef min
#undef max


struct x_and_y {
	float x;
	float y;
};

typedef struct {
	x_and_y initialVel, initialPos;
	int ticksInAir, ticksToExplode;
} my_constraint_data;

typedef struct {
	x_and_y initialVel, initialPos, desiredVel, desiredPos;
	int ticksInAir, ticksToExplode;
} my_func_data;

constexpr float frametime = 0.015f;

x_and_y vel;
x_and_y pos;

// change this so that it only outputs one of vel.x, vel.y, pos.x or pos.y
void calcExpression(x_and_y &initialVel, x_and_y &initialPos, std::vector<float>& wishspeeds, std::vector<float>& angles, int ticks_to_ground, int ticks_to_explosion, std::vector<float> &vels, std::vector<float> &poses) {
	//= x_and_y(initialVel.x, initialVel.y);
	

	vel.x = initialVel.x;
	vel.y = initialVel.y;

	vels.push_back(vel.x);
	poses.push_back(pos.x);

	pos.x = initialPos.x;
	pos.y = initialPos.y;
	/*pos.x += frametime * vel.x;
	pos.y += frametime * vel.y;*/
	for (int i = 0; i < ticks_to_ground; ++i) {


		//float accelspeed = std::min(std::max(std::min(30.f, wishspeeds[i]) - (vel.x * cosf(angles[i]) + vel.y * sinf(angles[i])), 0.f), 0.15f * wishspeeds[i]);
		// 0.15 = frametime*sv_airaccelerate*friction? = 0.015*10*1=0.15
		// note: sv_airaccelerate is not a constant: if you're traveling upwards it can be reduced.

		float currentspeed = vel.x * cosf(angles[i]) + vel.y * sinf(angles[i]);
		float accelspeed;
		if (30 - wishspeeds[i] < 0 && 30 - currentspeed > 0 && (30 - currentspeed) / (0.15f * wishspeeds[i]) < 0)
			accelspeed = 30 - currentspeed; // equation 0
		else if (30 - wishspeeds[i] < 0 && 30 - currentspeed < 0 /*&& 30-currentspeed < 0.15*wishspeeds[i]*/)
			accelspeed = 0;// equation 1
		else if (30 - wishspeeds[i] > 0 && wishspeeds[i] - currentspeed < 0/*&& wishspeeds[i]-currentspeed < 0.15*wishspeeds[i]*/)
			accelspeed = 0; // equation 2
		else if (30 - wishspeeds[i] > 0 && wishspeeds[i] - currentspeed > 0 && (wishspeeds[i] - currentspeed)/(0.15 * wishspeeds[i]) < 0)
			accelspeed = wishspeeds[i] - currentspeed; // equation 3
		else if (30 - wishspeeds[i] < 0 && 30 - currentspeed > 0 && (30 - currentspeed)/(0.15f * wishspeeds[i]) > 0)
			accelspeed = 0.15f * wishspeeds[i]; // equation 4
		else if (30 - wishspeeds[i] > 0 && wishspeeds[i] - currentspeed > 0 && (wishspeeds[i] - currentspeed)/(0.15 * wishspeeds[i]) > 0)
			accelspeed = 0.15f * wishspeeds[i]; // equation 5
		else
			print("error\n");

		using LambdaType = std::function<double(const double*)>;

		LambdaType G0[] = {
			[&](const double* x) {
			return 30 - currentspeed;
			}
		};

		LambdaType L0[] = {
			[&](const double* x) {
				return 30 - wishspeeds[i];
			},
			[&](const double* x) {
				return (30 - currentspeed) / (0.15f * wishspeeds[i]);
			},

		};

		LambdaType G1[] = {
			nullptr
		};
		LambdaType L1[] = {
			[&](const double* x) {
				return 30 - wishspeeds[i];
			},
			[&](const double* x) {
				return 30 - currentspeed;
			}

		};

		float G2[] = {
			30 - wishspeeds[i]
		};
		float L2[] = {
			wishspeeds[i] - currentspeed
		};

		float G3[] = {
			30 - wishspeeds[i],
			wishspeeds[i] - currentspeed,
		};
		float L3[] = {
			(wishspeeds[i] - currentspeed) / (0.15 * wishspeeds[i])
		};

		float G4[] = {
			30 - currentspeed,
			(30 - currentspeed) / (0.15f * wishspeeds[i])
		};

		float L4[] = {
			30 - wishspeeds[i]
		};
		float G5[] = {
			30 - wishspeeds[i],
			wishspeeds[i] - currentspeed,
			(wishspeeds[i] - currentspeed) / (0.15 * wishspeeds[i])
		};
		float L5[] = {
			// none
		}









		//int alternateExpression = 0;
		//constexpr int numFunctions = 5;

		//float indicators[numFunctions];
		//float functions[] = { 30 - currentspeed, 0, 0, wishspeeds[i] - currentspeed, 0.15f * wishspeeds[i] }; // can simplify this to have only 4??

		//
		//
		//	
		//for (int i = 0; i < numFunctions; ++i) {
		//	alternateExpression += indicators[i] * functions[i];
		//}


		vel.x += accelspeed * cosf(angles[i]);
		vel.y += accelspeed * sinf(angles[i]);

		
		pos.x += frametime * vel.x;
		pos.y += frametime * vel.y;

		vels.push_back(vel.x);
		poses.push_back(pos.x);
	}

	
	for (int i = ticks_to_ground; i < ticks_to_explosion; ++i) {
		

		
		//// if you make the assumption that wishspeed on the ground is always 240...
		////vel.x += std::min(240.f - currentspeed, 36.f) * cosf(angles[i]);
		////vel.y += std::min(240.f - currentspeed, 36.f) * sinf(angles[i]);

		float speed = sqrtf(vel.x * vel.x + vel.y * vel.y);
		//if (speed > 0.1) {
			float friction = 0.06f * std::max(100.f, speed);

			float newSpeed = std::max(speed - friction, 0.f);

			float frictionMultiplier = newSpeed / speed;

			vel.x *= frictionMultiplier;
			vel.y *= frictionMultiplier;
		//}
		float accel = (wishspeeds[i] < 40) ? (std::max(100.f, speed) * 4 / wishspeeds[i] + 1) : 10;

		float currentspeed = vel.x * cosf(angles[i]) + vel.y * sinf(angles[i]);

		float accelspeed = std::min(std::max(wishspeeds[i] - currentspeed, 0.f), accel * 0.015f * wishspeeds[i]);

		/*
		if(wishspeeds[i] - currentspeed > 0 && wishspeeds[i] < 40 && 100 > speed && wishspeeds[i] - currentspeed < (100*4 / wishspeeds[i] + 1) * 0.015f * wishspeeds[i])
			accelspeed = wishspeeds[i] - currentspeed;
		else if(wishspeeds[i] - currentspeed > 0 && wishspeeds[i] < 40 && 100 < speed && wishspeeds[i] - currentspeed < (speed *4 / wishspeeds[i] + 1) * 0.015f * wishspeeds[i])
			accelspeed = wishspeeds[i] - currentspeed;
		else if(wishspeeds[i] - currentspeed > 0 && wishspeeds[i]  > 40 && wishspeeds[i] - currentspeed < 10 * 0.015f * wishspeeds[i])
			accelspeed = wishspeeds[i] - currentspeed;
		else if(...)
			accelspeed = 0;
		else if (...)
			accelspeed = 10*0.015f*wishspeeds[i];
		else if (...)
			accelspeed = (100*4/wishspeeds[i]+1)*0.015f*wishspeeds[i];
		else if (...)
			accelspeed = (speed*4/wishspeeds[i]+1)*0.015f*wishspeeds[i]
		*/

		vel.x += accelspeed * cosf(angles[i]);
		vel.y += accelspeed * sinf(angles[i]);

		//newSpeed += accelspeed; tests didn't catch this mistake?
		newSpeed = sqrt(vel.x * vel.x + vel.y * vel.y);

		if (newSpeed > 240) {
			vel.x *= (240 / newSpeed);
			vel.y *= (240 / newSpeed);
		}

		pos.x += frametime * vel.x;
		pos.y += frametime * vel.y;

		vels.push_back(vel.x);
		poses.push_back(pos.x);

		/*this doesn't account for moving backwards...*/

		
	}
	initialVel.x = vel.x;
	initialVel.y = vel.y;
	initialPos.x = pos.x;
	initialPos.y = pos.y;
}

int count = 0;

void calcExpression2(const double *x, void *data) {


	++count;
	
	my_func_data *myFuncData = (my_func_data*)data;

	/* my_constraint_data* myFuncData = (my_constraint_data*)data;
	static std::vector<float> previousInput;
	bool newInput = true;
	if (myFuncData->ticksToExplode*2 != previousInput.size())
		for (int i = 0; i< myFuncData->ticksToExplode * 2; ++i)
			previousInput.push_back(x[i]);
	else
		for (int i = 0; i < previousInput.size(); ++i)
			if (previousInput[i] != x[i]) {
				newInput = false;
				break;
			}

	if (!newInput)
		return;*/



	int forAngle = myFuncData->ticksToExplode;

	vel.x = myFuncData->initialVel.x;
	vel.y = myFuncData->initialVel.y;

	pos.x = myFuncData->initialPos.x;
	pos.y = myFuncData->initialPos.y;

	for (int i = 0; i < myFuncData->ticksInAir; ++i) {


		float accelspeed = std::min(std::max(std::min(30.0, x[i]) - (vel.x * cosf(x[i+ forAngle]) + vel.y * sinf(x[i+forAngle])), 0.0), 0.15 * x[i]);
		// 0.15 = frametime*sv_airaccelerate*friction? = 0.015*10*1=0.15
		// note: sv_airaccelerate is not a constant: if you're traveling upwards it can be reduced.

		vel.x += accelspeed * cosf(x[i + forAngle]);
		vel.y += accelspeed * sinf(x[i + forAngle]);


		pos.x += frametime * vel.x;
		pos.y += frametime * vel.y;

	}


	for (int i = myFuncData->ticksInAir; i < myFuncData->ticksToExplode; ++i) {

		float speed = sqrtf(vel.x * vel.x + vel.y * vel.y);

		float friction = 0.06f * std::max(100.f, speed);

		float newSpeed = std::max(speed - friction, 0.f);

		float frictionMultiplier = newSpeed / speed;

		vel.x *= frictionMultiplier;
		vel.y *= frictionMultiplier;

		float accel = (x[i] < 40) ? (std::max(100.f, speed) * 4 / x[i] + 1) : 10;

		float currentspeed = vel.x * cosf(x[i + forAngle]) + vel.y * sinf(x[i + forAngle]);

		float accelspeed = std::min(std::max(x[i] - currentspeed, 0.0), accel * 0.015 * x[i]);

		vel.x += accelspeed * cosf(x[i + forAngle]);
		vel.y += accelspeed * sinf(x[i + forAngle]);

		newSpeed += accelspeed;

		if (newSpeed > 240) {
			vel.x *= (240 / newSpeed);
			vel.y *= (240 / newSpeed);
		}

		pos.x += frametime * vel.x;
		pos.y += frametime * vel.y;

	}

	vel.x -= myFuncData->desiredVel.x;
	vel.y -= myFuncData->desiredVel.y;
	pos.x -= myFuncData->desiredPos.x;
	pos.y -= myFuncData->desiredPos.y;

}



void calcDerivatives() {
	return;
}


double myfunc(unsigned n, const double* x, double* grad, void* my_func_data)
{
	static int count = 0;
	++count;
	if (grad) {
		grad[0] = 0.0;
		grad[1] = 0.0;
	}
	return 1;
}

double velx(unsigned n, const double* x, double* grad, void* data)
{
	//my_constraint_data* d = (my_constraint_data*)data; // let this have the initial vels and positions.
	calcExpression2(x, data);
	return vel.x;
}

double vely(unsigned n, const double* x, double* grad, void* data) {
	calcExpression2(x, data);
	return vel.y;
}

double posx(unsigned n, const double* x, double* grad, void* data) {
	calcExpression2(x, data);
	return pos.x;
}

double posy(unsigned n, const double* x, double* grad, void* data) {
	calcExpression2(x, data);
	return pos.y;
}

double objectiveFunc(unsigned n, const double* x, double* grad, void* my_func_data) {
	calcExpression2(x, my_func_data);
	return vel.x * vel.x + vel.y * vel.y + pos.x * pos.x + pos.y * pos.y;
}


void setupNlopt(x_and_y& initialVel, x_and_y& initialPos, int ticksInAir, int ticksToExplode, x_and_y &desiredVel, x_and_y &desiredPos) {
	nlopt::opt opt(nlopt::GN_CRS2_LM, ticksToExplode*2);
	std::vector<double> lb(ticksToExplode * 2);
	std::vector<double> ub(ticksToExplode * 2);
	if (ticksInAir <= 0)
		return;


	for (int i = 0; i < ticksToExplode; ++i) {
		lb[i] = 0;
		ub[i] = 2*M_PI;
	}

	for (int i = ticksToExplode; i < ticksToExplode*2; ++i) {
		lb[i] = 0;
		ub[i] = 240.f;
	}



	opt.set_lower_bounds(lb);
	opt.set_upper_bounds(ub);

	my_func_data data = { initialVel, initialPos, ticksInAir, ticksToExplode, desiredVel.x, desiredVel.y, desiredPos.x, desiredPos.y };
	opt.set_min_objective(objectiveFunc, &data);
	/*my_constraint_data data1 = { initialVel, initialPos, ticksInAir, ticksToExplode, desiredVel.x };
	my_constraint_data data2 = { initialVel, initialPos, ticksInAir, ticksToExplode, desiredVel.y };
	my_constraint_data data3 = { initialVel, initialPos, ticksInAir, ticksToExplode, desiredPos.x };
	my_constraint_data data4 = { initialVel, initialPos, ticksInAir, ticksToExplode, desiredPos.y };

	opt.add_equality_constraint(velx, &data1, 1e-8);
	opt.add_equality_constraint(vely, &data2, 1e-8);
	opt.add_equality_constraint(posx, &data3, 1e-8);
	opt.add_equality_constraint(posy, &data4, 1e-8);*/

	opt.set_xtol_rel(1e-4);
	std::vector<double> x(ticksToExplode * 2);

	for (int i = 0; i < ticksToExplode * 2; ++i)
		x[i] = 0;
	double minf;
	try {
		nlopt::result result = opt.optimize(x, minf);
		print("Solution found at: ");
		for (int i = 0; i < ticksToExplode * 2-1; ++i)
			print("%f, ", x[i]);
		print("%f\n", x[ticksToExplode*2-1]);
	}

	catch (std::exception& e) {
		print("nlopt failed: %s\n", e.what());
	}
	print("Count: %d\n", count);
	//free(x);
}