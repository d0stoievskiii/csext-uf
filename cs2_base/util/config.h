#pragma once

#include <string>
#include <vector>
#include <map>
#include <WinUser.h>
#include "auxtypes.h"


typedef struct _ESP_CONFIG {

    bool gState = true;
    bool isBox = true;
    bool is3DBox = false;
    bool isHealthBar = false;
    bool isHealth = false;
    bool isName = false;
    bool isWeapon = false;
    bool isDistance = false;
    bool isSkelly = false;
    bool isSkellyDot = false;
    bool isHeadDot = false;
    bool showDirectionVector = false;
    bool bBorder = false;
    bool bUseIcons = false;

    float head_radius = 10.0f;

    
    int healthMethod = 0;

    float spottedColors[4] = { 1.f, 0.5f, 0.f, 1.0f };
	float notSpottedColors[4] = { 0.5f, 0.f, 0.5f, 1.0f };
    float borderColors[4] = { 0.f, 0.f, 0.0f, 0.5f };
    float targetColors[4] = { 1.f, 0.f, 0.f, 1.0f };

    float gAlpha = 1.0;
    float width = 3.0f;
    float sizefactor3d = 0.4f;
    float size3d = 14.0;

} ESP_CONFIG, *PESP_CONFIG;

typedef struct _AIMBOT_CONFIG {

    bool gState = true;
    bool isRCS = true;
    bool isDynamic = false;
    bool visCheck = false;

    bool showTarget = false;
    bool showAimPoint = false;
    bool drawAimPath = false;

    bool trigger_bTap = true;
    bool trigger_bHeadOnly = false;

    float fovColors[4] = { 1.f, 1.f, 1.f, 0.7f };
    float fovColors2[4] = { 1.f, 0.f, 0.f, 0.7f };
    float fovPixel = 50.0f;
    float fovAngular = 5.0f;
    int radiusmethod = 0;

    bool drawFov = false;
    float fov_width = 2.0f;
    bool FovRGB = false;

    int max_ang = 5;

    float animation_speed = 0.05;

    int aimMode = 1;//always on, toggle
    int triggerMode = 1;
} AIM_CONFIG, *PAIM_CONFIG;

typedef struct _AIM_PROFILE {

    std::string name = "main profile";

    float inactiveTime = 100.0f;
    float firstshotTime = 100.0f;
    float shotintervalTime = 300.0f;

    bool dynamicFov = false;

    float smoothing = 0.8f;
    float RCScale = 1.0f;
    float accel_factor = 1.0f;

    int aim_HOTKEY = VK_XBUTTON1;
    int trigger_HOTKEY = VK_XBUTTON2;

    float fovPixel = 50.0f;
    float fovAngular = 5.0f;

    int targettingMethod = 0;
    int rangeRestrictionMethod = 0;

    std::vector<bones::bones> bonesToCheck;
    std::map<bones::bones, bool> boneMap;

    std::vector<std::string> HOTKEYS = { "Left mouse", "Right mouse", "MOUSE4", "MOUSE5" ,"SHIFT", "ALT", "CTRL" };
    std::map <std::string, int> HOTKEYmap = { {"SHIFT", VK_SHIFT}, {"ALT", VK_MENU}, {"CTRL", VK_CONTROL}, {"Left mouse", VK_LBUTTON}, {"Right mouse", VK_RBUTTON}, {"MOUSE4", VK_XBUTTON2}, {"MOUSE5", VK_XBUTTON1} };

}AIM_PROFILE;

typedef struct _VISCHECK_CONFIG {
    bool gState = false;
    bool grenadePred = false;
    float max_distance = 2000.0f;
    float max_grenade_distance = 1000.0f;
    float trajectoryColors[4] = { 1.f, 1.f, 1.f, 0.7f };


    std::map<bones::bones, bool> boneMap;
    std::vector<bones::bones> bonesToCheck;

    void init() {
        bonesToCheck = {};
        for (bones::bones bone : bones::boneGroups::allbones) {
            boneMap.insert(std::pair(bone, false));
        }
    }

} VISCHECK_CONFIG;

typedef struct _RADAR_CONFIG {
    bool gState = false;
    bool rotate = false;

    float radius = 108.0f;

    float centerx = 100;
    float centery = 100;

    float radarzoom = 1.3;
    float radar_scale = 1.0f;
    float gu_per_pixel = 10.0f;

    bool bScale_bind = false;
    int iScale_bind = 3;
    float bind_amount = 0.35;

}RADAR_CONFIG;

struct CONFIG {
    ESP_CONFIG espconfig;
    AIM_CONFIG aimconfig;
    AIM_PROFILE** profiles;
    AIM_PROFILE* weapon_profiles[65];
    AIM_PROFILE current_profile;
    int currently_edited_profile = 0;
    AIM_PROFILE dead_profile;
    RADAR_CONFIG radarconfig;
    VISCHECK_CONFIG visconfig;

    inline AIM_PROFILE* getWeaponProfile(int weapon_id) {
        if (weapon_id < 65 && weapon_id >= 0) {
            return weapon_profiles[weapon_id];
        }
        return &dead_profile;
    }

    inline AIM_PROFILE* setWeaponProfile(weapons::weapons id, AIM_PROFILE* profile) {
        if (id < 65 && id >= 0 && profile) {
            weapon_profiles[int(id)] = profile;
            return weapon_profiles[int(id)];
        }
        return &dead_profile;
    }
};

inline void init_config(CONFIG* conf) {
    AIM_PROFILE* defau_t = new AIM_PROFILE();
    defau_t->bonesToCheck = { bones::neck };
    for (bones::bones bone : bones::boneGroups::allbones) {
        defau_t->boneMap.insert(std::pair(bone, false));
    }
    defau_t->boneMap[bones::neck] = true;
    conf->profiles = new AIM_PROFILE * [10];
    ZeroMemory(conf->profiles, sizeof(AIM_PROFILE*) * 10);
    conf->profiles[0] = defau_t;

    for (int i = 0; i < 65; i++) {
        conf->weapon_profiles[i] = conf->profiles[0];
    }

    conf->dead_profile.bonesToCheck = std::vector<bones::bones>();
 }

inline void free_config(CONFIG* conf) {
    if (conf->profiles) {
        for (int i = 0; i < 10; i++) {
            if (conf->profiles[i]) {
                delete conf->profiles[i];
            }
        }
        delete conf->profiles;
    }
}

inline int add_profile(CONFIG* conf, AIM_PROFILE* current, std::string name) {
    static int n = 1;
    AIM_PROFILE* newp = new AIM_PROFILE();
    *newp = *current;
    newp->name = name;
    conf->profiles[n] = newp;
    return n++;
}

inline void change_weapon_profile(CONFIG* conf, int weapon_id, AIM_PROFILE* new_profile) {
    if (weapon_id < 65) {
        conf->weapon_profiles[weapon_id] = new_profile;
    }
}

inline void updateProfileWeapons(CONFIG* conf, AIM_PROFILE* profile, std::vector<weapons::weapons> weapons) {
    AIM_PROFILE* prof;
    if (conf) {
        for (auto weapon : weapons::all_weapons) {
            bool in = false;
            for (auto w2 : weapons) {
                if (weapon == w2) {
                    in = true;
                    break;
                }
            }
            prof = conf->getWeaponProfile(weapon);
            if (prof == profile) {
                if (!in) {
                    conf->setWeaponProfile(weapon, conf->profiles[0]);
                }
            }
            else {
                if (in) {
                    conf->setWeaponProfile(weapon, profile);
                }
            }
        }
    }
}

inline std::vector<std::string> getProfileWeapons(CONFIG* conf, AIM_PROFILE* profile) {
    std::vector<std::string> ret;
    std::string name;
    AIM_PROFILE* prof;
    if (profile) {
        for (auto weapon : weapons::all_weapons) {
            prof = conf->getWeaponProfile(weapon);
            if (prof == profile) {
                name = weapons::weaponNameByID(weapon);
                ret.push_back(name);
            }
        }
    }
    return ret;
}