#include <random>

#include <cmath>
#include "../../SDK/SDK.h"

struct x_and_y {
    float x;
    float y;
};

void calcExpression(x_and_y& initialVel, x_and_y& initialPos, std::vector<float>& wishspeeds, std::vector<float>& angles, int ticks_to_ground, int ticks_to_explosion, std::vector<float>& vels, std::vector<float>& poses);
void getMoves(const QAngle& angles, float& forwardmove, float& sidemove, const Vector2D& wishdir);

int calcTicksInAir(C_TFPlayer* pPlayer);

void testCalcExpression(C_TFPlayer* pPlayer, CUserCmd* cmd) {
    static int counter = -2;
    static std::vector<float>angles;
    static std::vector<float>wishspeeds;
    static std::vector<float>pastVels;
    static std::vector<float>pastPoses;
    static int ticksInAir = -1;
    if (GetAsyncKeyState('X') && counter == -2) {

        ticksInAir = calcTicksInAir(pPlayer);
        
        std::random_device rd;
        std::mt19937 gen(rd()); // Mersenne Twister pseudo-random number generator

        // Define distributions
        std::uniform_real_distribution<> dis_angle(0.0, 2 * M_PI); // Uniform distribution between 0 and 2π
        std::uniform_real_distribution<> dis_range(0.0, 240.f); // Uniform distribution between 0 and 30

        std::uniform_int_distribution<> dis_extra_ticks(1, 15);

        
        // Generate random numbers
        int ticksToExplode = ticksInAir + dis_extra_ticks(gen);
        for (int i = 0; i < ticksToExplode; ++i) {
            angles.push_back(dis_angle(gen));
            wishspeeds.push_back(dis_range(gen));
        }

        Vector initialVel = pPlayer->m_vecVelocity();
        Vector initialPos = pPlayer->m_vecOrigin();

        // these are used both as an argument and to get the "return" value
        x_and_y initialVel2;
        initialVel2.x = initialVel.x;
        initialVel2.y = initialVel.y;

        x_and_y initialPos2;
        initialPos2.x = initialPos.x;
        initialPos2.y = initialPos.y;
        
        counter = 0;

        calcExpression(initialVel2, initialPos2, wishspeeds, angles, ticksInAir, ticksToExplode, pastVels, pastPoses);
        print("Prediction Position: %f %f\nPrediction Velocity: %f %f\n\n",  initialPos2.x, initialPos2.y, initialVel2.x, initialVel2.y);
    }
    
    if (counter != -2 && counter < angles.size()) {
        Vector vel = pPlayer->m_vecVelocity();
        getMoves(pPlayer->GetAbsAngles(), cmd->forwardmove, cmd->sidemove, Vector2D(cos(angles[counter]), sin(angles[counter])) * wishspeeds[counter]);
        /*if (counter < pastVels.size())
            print("Predicted vel.x: %f\nActual vel.x: %f\n\n", pastVels.at(counter), vel.x);
        if (counter == ticksInAir)
            print("Last Tick In Air??\n\n")*/
        ++counter;
    }
    else if (counter == angles.size()){
        Vector finalPos = pPlayer->m_vecOrigin();
        Vector finalVel = pPlayer->m_vecVelocity();
        print("Actual Position: %f %f %f\nActual Velocity: %f %f %f\n", finalPos.x, finalPos.y, finalPos.z, finalVel.x, finalVel.y, finalVel.z);
        counter = -2;
        angles.clear();
        wishspeeds.clear();
        pastVels.clear();
        pastPoses.clear();
    } 

    
    

}



// how many more ticks will pPlayer->m_hGroundEntity() be NULL?
int calcTicksInAir(C_TFPlayer* pPlayer) {
    float zVel = abs(pPlayer->m_vecVelocity().z);


    Vector forward, start = pPlayer->m_vecOrigin() + I::GameMovement->GetPlayerViewOffset(true);
    Ray_t myRay;
    CTraceFilterWorldOnly filter;
    AngleVectors(pPlayer->EyeAngles(), &forward, NULL, NULL);
    trace_t myTrace;
    UTIL_TraceLine(start, start + forward * 9999, MASK_SOLID_BRUSHONLY, &filter, &myTrace);
    float zGround = myTrace.endpos.z;

    float zPos = pPlayer->m_vecOrigin().z;
    constexpr float frametime = 0.015f;
    //int ticksInAir = (int)((-frametime*(3 + zVel) + sqrt(frametime*frametime*(3 + zVel) * (3 + zVel) - 4*3*frametime*(frametime*zVel - abs(zGround-zPos)))) / (2*3*frametime))+1;

    // Don't? count current tick as one
    int ticksInAir = 1+ (int)((-frametime * (6 + zVel) + sqrt(frametime * frametime * (6 + zVel) * (6 + zVel) - 4 * 6 * frametime * (frametime * zVel - abs(zGround - zPos)))) / (2 * 6 * frametime)) + 1;
    //int ticksInAir2 = (int)((-frametime * (3 + zVel) - sqrt(frametime * frametime * (3 + zVel) * (3 + zVel) - 4 * 3 * frametime * (frametime * zVel - abs(zGround - zPos)))) / (2 * 3 * frametime)) + 1;
    //print("Predicted Ticks: %d or %d\n", ticksInAir, ticksInAir2);
    return ticksInAir;
}



void testTicksToBottom(C_TFPlayer* pPlayer) {
    static int ticks = 0;
    static bool shouldCount = false;
    if (GetAsyncKeyState('C') & 1 && !shouldCount) {
        int ticksInAir = calcTicksInAir(pPlayer);
        print("Predicted Ticks: %d\n", ticksInAir); 
        ticks = 0; 
        shouldCount = true;
        
    }

    if (shouldCount) {
        if(pPlayer->m_hGroundEntity() == NULL)
            ticks++;
        else{
        //if(pPlayer->m_vecVelocity().z == 0){
            shouldCount = false;
            print("Actual Ticks: %d\n", ticks);
        }
    }
}

void setupNlopt(x_and_y& initialVel, x_and_y& initialPos, int ticksInAir, int ticksToExplode, x_and_y& desiredVel, x_and_y& desiredPos);

void testNlopt(C_TFPlayer* pPlayer, CUserCmd* cmd) {
    //bool runningNlopt = false;
    if (GetAsyncKeyState('B') & 1/* && !runningNlopt*/) {
        //runningNlopt = true;
        Vector initialPos = pPlayer->m_vecOrigin();
        Vector initialVel = pPlayer->m_vecVelocity();

        x_and_y pos;
        pos.x = initialPos.x;
        pos.y = initialPos.y;

        x_and_y vel;
        vel.x = initialVel.x;
        vel.y = initialVel.y;

        int ticksInAir = calcTicksInAir(pPlayer);
        int ticksToExplode = ticksInAir + 7; // just a random number for this test

        x_and_y desiredVel;
        desiredVel.x = 0;
        desiredVel.y = 240;


        Vector forward, start = pPlayer->m_vecOrigin() + I::GameMovement->GetPlayerViewOffset(true);
        Ray_t myRay;
        CTraceFilterWorldOnly filter;
        AngleVectors(pPlayer->EyeAngles(), &forward, NULL, NULL);
        trace_t myTrace;
        UTIL_TraceLine(start, start + forward * 9999, MASK_SOLID_BRUSHONLY, &filter, &myTrace);

        x_and_y desiredPos;
        desiredPos.x = myTrace.endpos.x;
        desiredPos.y = myTrace.endpos.y;

        setupNlopt(vel, pos, ticksInAir, ticksToExplode, desiredVel, desiredPos);
     
    }
}