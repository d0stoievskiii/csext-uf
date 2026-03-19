#include "pawn.h"

using namespace mm;

Vec3 BasePawn::getCameraPos() {
    cameraPos = MM.ReadMem<Vec3>(pawn + m_vecLastClipCameraPos);
    return cameraPos;
}

Vec3 BasePawn::getPos() {
    pos = MM.ReadMem<Vec3>(pawn + m_vLastSlopeCheckPos);
    return pos;
}

float BasePawn::getFOVSentitivityAdjust() {
    FOVSAdjust = MM.ReadMem<float>(pawn + m_flFOVSensitivityAdjust);
    return FOVSAdjust;
}

bool BasePawn::getIsScoped() {
    return MM.ReadMem<bool>(pawn + m_bIsScoped);
}

UTILVEC BasePawn::getAimPunchCache() {
    aimPunchCache = MM.ReadMem<UTILVEC>(pawn + m_aimPunchCache);
    return aimPunchCache;
}

Vec2 BasePawn::getAimPunchAngle() {
    aimPunchAngle = MM.ReadMem<Vec2>(aimPunchCache.data + (aimPunchCache.count - 1) * sizeof(Vec3));
    return aimPunchAngle;
}

int BasePawn::getShotsFired() {
    shotsFired = MM.ReadMem<int>(pawn + m_iShotsFired);
    return shotsFired;
}

int BasePawn::getCrosshairEntity() {
    return MM.ReadMem<int>(pawn + m_iIDEntIndex);
}

int BasePawn::getWeaponID() {
    uintptr_t weaponBase = MM.ReadMem<uintptr_t>(pawn + m_pClippingWeapon);
    weaponID = MM.ReadMem<int32_t>(weaponBase + m_iItemDefinitionIndex + m_Item + m_AttributeManager);
    return weaponID;
}

float BasePawn::throwStrenght() {
    uint64_t weaponBase = MM.ReadMem<uint64_t>(pawn + m_pClippingWeapon);
    uint64_t weaponData = MM.ReadMem<uint64_t>(weaponBase + m_nSubclassID + 0x8);
    throw_str = MM.ReadMem<float>(weaponBase + m_flThrowStrength);
    return throw_str;
}

Vec3 BasePawn::vecVelocity() {
    vecVel = MM.ReadMem<Vec3>(pawn + m_vecVelocity);
    return vecVel;
}

Vec3 BasePawn::getOrigin() {
    origin = MM.ReadMem<Vec3>(pawn + m_vOldOrigin);
    return origin;
}

Vec3 BasePawn::vecView() {
    vecVw = MM.ReadMem<Vec3>(pawn + m_vecViewOffset);
    return vecVw;
}

int32_t BasePawn::getHealth() {
    health = MM.ReadMem<int>(pawn + m_iHealth);
    return health;
}

uintptr_t BasePawn::getGameSceneNode() {
    GameSceneNode = MM.ReadMem<uintptr_t>(pawn + m_pGameSceneNode);
    return GameSceneNode;
}

uintptr_t BasePawn::getBoneArray() {
    boneArray = MM.ReadMem<uintptr_t>(GameSceneNode + m_modelState + 0x80);
    return boneArray;
}

Vec3 BasePawn::getBonePos(int bone) {
    getGameSceneNode();
    getBoneArray();
    return MM.ReadMem<Vec3>(boneArray + bone * 32);
}

std::string BasePawn::getWeaponName() {
    uint64_t weaponBase = MM.ReadMem<uint64_t>(pawn + m_pClippingWeapon);
    uint64_t weaponData = MM.ReadMem<uint64_t>(weaponBase + m_nSubclassID + 0x8);
    uint64_t weaponNameAddr = MM.ReadMem<uint64_t>(weaponData + m_szName);

    if (!weaponNameAddr)
        weaponName = "None";
    else
    {
        char buffer[260]{};
        MM.ReadBytes(weaponNameAddr, 260, buffer);
        weaponName = std::string(buffer);
        if (!weaponName.compare(0, 7, "weapon_"))
            weaponName = weaponName.substr(7, weaponName.length());
    }
    return weaponName;
}