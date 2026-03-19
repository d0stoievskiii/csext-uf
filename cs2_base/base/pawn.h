#pragma once

#include <string>
#include "../util/mat.h"
#include "../util/memmanager.h"
#include "offsets.h"

using namespace mm;

typedef struct _UTILVEC {
    uintptr_t count;
    uintptr_t data;
} UTILVEC;

class BasePawn
{
public:
    virtual uintptr_t getPawn() = 0;
    virtual Vec3 getViewAngles() = 0;
    virtual uintptr_t getTeam() = 0;
    Vec3 getCameraPos();
    Vec3 getPos();
    float getFOVSentitivityAdjust();
    bool getIsScoped();
    UTILVEC getAimPunchCache();
    Vec2 getAimPunchAngle();
    int getShotsFired();
    int getWeaponID();
    int getCrosshairEntity();
    float throwStrenght();
    Vec3 vecVelocity();
    Vec3 vecView();
    uintptr_t getGameSceneNode();
    int32_t getHealth();
    uintptr_t getBoneArray();
    Vec3 getBonePos(int bone);
    std::string getWeaponName();
    Vec3 getOrigin();


    uintptr_t pawn;
    Vec3 viewAngles;
    Vec3 cameraPos;
    Vec3 pos;
    float FOVSAdjust;
    uintptr_t team;
    UTILVEC aimPunchCache;
    Vec2 aimPunchAngle;
    int shotsFired;
    int weaponID;
    uintptr_t GameSceneNode;
    int32_t health;
    uintptr_t boneArray;
    std::string weaponName;
    Vec3 origin;
    Vec3 vecVw;
    Vec3 vecVel;
    float throw_str;
    
};
