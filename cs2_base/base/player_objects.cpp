#include "player_objects.h"

uintptr_t LocalPlayer::getPawn() {
    pawn = MM.ReadMem<uintptr_t>(client +dwLocalPlayerPawn);
    return pawn;
}

uintptr_t LocalPlayer::getTeam() {
    team = MM.ReadMem<uintptr_t>(controller + m_iTeamNum);
    return team;
}

Vec3 LocalPlayer::getViewAngles() {
    viewAngles = MM.ReadMem<Vec3>(client + dwViewAngles);
    return viewAngles;
}

float LocalPlayer::getSens() {
    uintptr_t dwSens = MM.ReadMem<uintptr_t>(client + dwSensitivity);
    sens = MM.ReadMem<float>(dwSens + dwSensitivity_sensitivity);
    return sens;
}
int LocalPlayer::localPlayer_getWeaponID() {
    uintptr_t p = MM.ReadMem<uintptr_t>(controller + m_hPlayerPawn);
    uintptr_t weaponBase = MM.ReadMem<uintptr_t>(p + m_pClippingWeapon);
    weaponID = MM.ReadMem<int32_t>(weaponBase + m_iItemDefinitionIndex);
    return weaponID;
}

uintptr_t Entity::getTeam() {
    team = MM.ReadMem<uintptr_t>(controller + m_iTeamNum);
    return team;
}

uintptr_t Entity::getPawn() {
    id = MM.ReadMem<uint32_t>(controller + m_hPlayerPawn);
    uintptr_t entry = getEntry(id);
    pawn = MM.ReadMem<uintptr_t>(entry + 0x78 * (id & 0x1FF));
    return pawn;
}

Vec3 Entity::getViewAngles() {
    viewAngles = MM.ReadMem<Vec3>(pawn + m_angEyeAngles);
    return viewAngles;
}

uintptr_t Entity::getEntry(int32_t index) {
    uintptr_t entry = MM.ReadMem<uintptr_t>(entityList + 0x10);
    return entry;
}

uintptr_t Entity::getController() {
    uintptr_t entry = getEntry(id);
    controller = MM.ReadMem<uintptr_t>(entry + 0x78 * id);
    return controller;
}

std::string Entity::getName() {
    uintptr_t nameaddr = MM.ReadMem<uintptr_t>(controller + m_sSanitizedPlayerName);
    if (nameaddr) {
        char buf[MAX_PATH]{};
        MM.ReadBytes(nameaddr, MAX_PATH, buf);
        name = std::string(buf);
    }
    else {
        name = "NoName";
    }
    return name;
}

uintptr_t Entity::getPawnByID(int id_) {
    id = id_;
    uintptr_t entry = getEntry(id);
    pawn = MM.ReadMem<uintptr_t>(entry + 0x78 * (id & 0x1FF));
    return pawn;
}





