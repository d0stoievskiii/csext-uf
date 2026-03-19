#pragma once

#include <string>
#include "../util/mat.h"
#include "../util/memmanager.h"
#include "offsets.h"

namespace helpers {
    template <typename T>
    class Singleton
    {
    public:
        static T* get()
        {
            static T instance;
            return &instance;
        }
    };
}

using namespace mm;
class Client: public helpers::Singleton<Client> {
public:
    uintptr_t base;
    uintptr_t globalVars;
    uintptr_t rules;

    void init(uintptr_t client);

    std::string getMapName();
    std::string mapName;

    bool WarmUp = false;
    bool Match = false;
    bool FreezeTime = false;

    bool isWarmUp();
    bool isMatch();
    bool isFreezeTime();
};

class Matchmaking: public helpers::Singleton<Matchmaking>
{
public:
    uintptr_t matchmaking;
    uintptr_t gameTypes;
    std::string mapName;

    void init(uintptr_t matchmaking);
    std::string getMapName();
};

class Engine: public helpers::Singleton<Engine> 
{
public:
    uintptr_t engine;
    int soState;
    bool isBackground;

    bool inMatch;

    void init(uintptr_t engineBase);
    bool checkInMatch();
};