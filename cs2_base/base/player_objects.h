#pragma once

#include "pawn.h"
#include "../util/auxtypes.h"

using namespace mm;
class LocalPlayer: public BasePawn
{
public:
    virtual uintptr_t getPawn();
    virtual Vec3 getViewAngles();
    virtual uintptr_t getTeam();

	uintptr_t controller;
	uintptr_t client;


	LocalPlayer(uintptr_t client_) {
		client = client_;
		controller = MM.ReadMem<uintptr_t>(client + dwLocalPlayerController);
	}
    
    float sens;
    float getSens();
    int localPlayer_getWeaponID();

    inline void update() {
        getPawn();
        getTeam();
        getSens();
        getCameraPos();
        getViewAngles();
        getPos();
        getOrigin();
        //getWeaponID();
        getFOVSentitivityAdjust();
        vecView();
        vecVelocity();
    }
};

class Entity : public BasePawn
{
public:
    virtual uintptr_t getPawn();
    virtual Vec3 getViewAngles();
    virtual uintptr_t getTeam();

    inline void init(int32_t index, uintptr_t list) {
        id = index;
        entityList = list;
    }

    uintptr_t controller;
    int32_t id;
    uintptr_t entityList;
    uintptr_t entry;
    std::string name;
    float distToCrosshair;
    float disToPlayer;
    Vec3 aimToAngle;
    Vec3 headPos;
    bool visible;

    uintptr_t getEntry(int32_t id);
    std::string getName();
    uintptr_t getController();

    uintptr_t getPawnByID(int id);
    
    bones::BoneBag bonebag;
    bool peripherals_checked = false;
};