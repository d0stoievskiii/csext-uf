#include "gameobjs.h"

using namespace mm;

void Client::init(uintptr_t client) {
    base = client;
}

bool Client::isWarmUp() {
    rules = mm::MM.ReadMem<uintptr_t>(base + dwGameRules);
    WarmUp = MM.ReadMem<bool>(rules + m_bWarmupPeriod);
    return WarmUp;
}

bool Client::isMatch() {
    rules = mm::MM.ReadMem<uintptr_t>(base + dwGameRules);
    Match = MM.ReadMem<bool>(rules + m_bHasMatchStarted);
    return Match;
}

bool Client::isFreezeTime() {
    rules = mm::MM.ReadMem<uintptr_t>(base + dwGameRules);
    FreezeTime = MM.ReadMem<bool>(rules + m_bFreezePeriod);
    return FreezeTime;
}

std::string Client::getMapName() {
    globalVars = MM.ReadMem<uintptr_t>(base + dwGlobalVars);
    uintptr_t nameaddr = MM.ReadMem<uintptr_t>(globalVars + 0x180);
    if (nameaddr) {
        char buf[MAX_PATH]{};
        MM.ReadBytes(nameaddr, MAX_PATH, buf);
        mapName = std::string(buf);
    }
    return mapName;
}

void Matchmaking::init(uintptr_t matchmakingBase) {
    matchmaking = matchmakingBase;
}

std::string Matchmaking::getMapName() {
    uintptr_t nameaddr = MM.ReadMem<uintptr_t>(matchmaking + dwGameTypes + dwGameTypes_mapName);
    if (nameaddr) {
        char buf[MAX_PATH]{};
        MM.ReadBytes(nameaddr, MAX_PATH, buf);
        mapName = std::string(buf);
    }
    mapName.erase(remove_if(mapName.begin(), mapName.end(), ::isspace), mapName.end());
    return mapName;
}

void Engine::init(uintptr_t engineBase) {
    engine = engineBase;
}

bool Engine::checkInMatch() {
    uintptr_t address = MM.ReadMem<uintptr_t>(engine + dwNetworkGameClient);
    soState = MM.ReadMem<int>(address + dwNetworkGameClient_signOnState);
    isBackground = MM.ReadMem<bool>(address + dwNetworkGameClient_isBackgroundMap);


    if (!isBackground && soState >= 6) {
        return true;
    }
    
    return false;
}