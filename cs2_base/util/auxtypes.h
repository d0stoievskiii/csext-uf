#pragma once

#include <vector>
#include <map>
#include <string>
#include "mat.h"




namespace bones {
    enum bones : int {
        head = 6,
        neck = 5,
        chest = 4,
        shoulderRight = 8,
        shoulderLeft = 13,
        elbowRight = 9,
        elbowLeft = 14,
        handRight = 11,
        handLeft = 16,
        crotch = 0,
        kneeRight = 23,
        kneeLeft = 26,
        ankleRight = 24,
        ankleLeft = 27,
    };

    inline std::map<bones, std::string> boneNames = { {bones::head, "Head"} , {bones::neck ,"Neck"}, {bones::chest, "Chest"},
                                                    {bones::shoulderLeft, "L Shoulder"} , {bones::elbowLeft ,"L elbow"}, {bones::handLeft, "L Hand"},
                                                    {bones::shoulderRight, "R Shoulder"} , {bones::elbowRight ,"R elbow"}, {bones::handRight, "R Hand"},
                                                    {bones::crotch, "Crotch"} , {bones::kneeLeft ,"L Knee"}, {bones::ankleLeft, "L Ankle"},
                                                    {bones::kneeRight ,"R Knee"}, {bones::ankleRight, "R ankle"} };


    namespace boneGroups {
        inline std::vector<bones> mid = { bones::head,bones::neck,bones::chest,bones::crotch };
        inline std::vector<bones> leftArm = { bones::neck,bones::shoulderLeft,bones::elbowLeft,bones::handLeft };
        inline std::vector<bones> righttArm = { bones::neck,bones::shoulderRight,bones::elbowRight,bones::handRight };
        inline std::vector<bones> leftLeg = { bones::crotch,bones::kneeLeft,bones::ankleLeft };
        inline std::vector<bones> rightLeg = { bones::crotch,bones::kneeRight,bones::ankleRight };
        inline std::vector<std::vector<bones>> allGroups = { mid,leftArm,righttArm,leftLeg,rightLeg };
        inline std::vector<bones> allbones = { bones::head,bones::neck,bones::chest,
                                            bones::shoulderLeft,bones::elbowLeft,bones::handLeft,
                                            bones::shoulderRight,bones::elbowRight,bones::handRight,
                                            bones::crotch,bones::kneeLeft,bones::ankleLeft,
                                            bones::kneeRight,bones::ankleRight };
        inline std::vector<std::vector<bones>> peripherals = { leftArm,righttArm,leftLeg,rightLeg };
    };



    struct BoneBag {
        bones target;
        std::vector<bones> bonesToCheck = { bones::neck,bones::chest,bones::head,
                                       bones::crotch,bones::ankleLeft, bones::ankleRight };
        float distances[28] = {0.0f};
        Vec3 positions[28] = {};
        Vec3 angles[28] = {};
        bool visible[28] = {false};
    };
};


namespace weapons {
    enum weapons {
        weapon_deagle = 1,
        weapon_elite = 2,
        weapon_fiveseven = 3,
        weapon_glock = 4,
        weapon_ak47 = 7,
        weapon_aug = 8,
        weapon_awp = 9,
        weapon_famas = 10,
        weapon_g3sg1 = 11,
        weapon_galilar = 13,
        weapon_m249 = 14,
        weapon_m4a1 = 16,
        weapon_mac10 = 17,
        weapon_p90 = 19,
        weapon_ump = 24,
        weapon_xm1014 = 25,
        weapon_bizon = 26,
        weapon_mag7 = 27,
        weapon_negev = 28,
        weapon_sawedoff = 29,
        weapon_tec9 = 30,
        weapon_taser = 31,
        weapon_hkp2000 = 32,
        weapon_mp7 = 33,
        weapon_mp9 = 34,
        weapon_nova = 35,
        weapon_p250 = 36,
        weapon_scar20 = 38,
        weapon_sg556 = 39,
        weapon_ssg08 = 40,
        weapon_knife = 42,
        weapon_flashbang = 43,
        weapon_hegrenade = 44,
        weapon_smokegrenade = 45,
        weapon_molotov = 46,
        weapon_decoy = 47,
        weapon_incgrenade = 48,
        weapon_c4 = 49,
        weapon_knife_t = 59,
        weapon_m4a1_silencer = 60,
        weapon_usp_silencer = 61,
        weapon_cz75a = 63,
        weapon_revolver = 64,
        weapon_bayonet = 500,
        weapon_knife_flip = 505,
        weapon_knife_gut = 506,
        weapon_knife_karambit = 507,
        weapon_knife_m9_bayonet = 508,
        weapon_knife_tactical = 509,
        weapon_knife_falchion = 512,
        weapon_knife_survival_bowie = 514,
        weapon_knife_butterfly = 515,
        weapon_knife_push = 516
    };

    inline std::vector<weapons> all_weapons = {
        weapon_deagle,
        weapon_elite,
        weapon_fiveseven,
        weapon_glock,
        weapon_ak47,
        weapon_aug,
        weapon_awp,
        weapon_famas,
        weapon_g3sg1,
        weapon_galilar,
        weapon_m249,
        weapon_m4a1,
        weapon_mac10,
        weapon_p90,
        weapon_ump,
        weapon_xm1014,
        weapon_bizon,
        weapon_mag7,
        weapon_negev,
        weapon_sawedoff,
        weapon_tec9,
        weapon_taser,
        weapon_hkp2000,
        weapon_mp7,
        weapon_mp9,
        weapon_nova,
        weapon_p250,
        weapon_scar20,
        weapon_sg556,
        weapon_ssg08,
        weapon_knife,
        weapon_flashbang,
        weapon_hegrenade,
        weapon_smokegrenade,
        weapon_molotov,
        weapon_decoy,
        weapon_incgrenade,
        weapon_c4,
        weapon_knife_t,
        weapon_m4a1_silencer,
        weapon_usp_silencer,
        weapon_cz75a,
        weapon_revolver};


    inline std::string weaponNameByID(weapons id) {
        switch (id) {
        case weapon_deagle:         return "Desert Eagle";
        case weapon_elite:          return "Dual-Elites";
        case weapon_fiveseven:      return "Five-Seven";
        case weapon_glock:          return "Glock";
        case weapon_ak47:           return "AK-47";
        case weapon_aug:            return "AUG";
        case weapon_awp:            return "AWP";
        case weapon_famas:          return "Famas";
        case weapon_g3sg1:          return "G3SG1";
        case weapon_galilar:        return "Galil";
        case weapon_m249:           return "M249";
        case weapon_m4a1:           return "M4A4";
        case weapon_mac10:          return "MAC-10";
        case weapon_p90:            return "P90";
        case weapon_ump:            return "UMP";
        case weapon_xm1014:         return "XM1014";
        case weapon_bizon:          return "PP-Bizon";
        case weapon_mag7:           return "Mag7";
        case weapon_negev:          return "Negev";
        case weapon_sawedoff:       return "Sawed-off";
        case weapon_tec9:           return "Tec9";
        case weapon_taser:          return "Zeus";
        case weapon_hkp2000:        return "P2000";
        case weapon_mp7:            return "MP7";
        case weapon_mp9:            return "MP9";
        case weapon_nova:           return "Nova";
        case weapon_p250:           return "P-250";
        case weapon_scar20:         return "Scar20";
        case weapon_sg556:          return "SG556";
        case weapon_ssg08:          return "SSG-08";
        case weapon_flashbang:      return "Flashbang";
        case weapon_hegrenade:      return "HE Granade";
        case weapon_smokegrenade:   return "Smoke";
        case weapon_molotov:        return "Molotov";
        case weapon_decoy:          return "Decoy";
        case weapon_incgrenade:     return "Molotov";
        case weapon_c4:             return "C4";
        case weapon_m4a1_silencer:  return "M4A1-S";
        case weapon_usp_silencer:   return "USP-S";
        case weapon_cz75a:          return "CZ-75a";
        case weapon_revolver:       return "Revolver";
        case weapon_bayonet:
        case weapon_knife:
        case weapon_knife_t:
        case weapon_knife_flip:
        case weapon_knife_gut:
        case weapon_knife_karambit:
        case weapon_knife_m9_bayonet:
        case weapon_knife_tactical:
        case weapon_knife_falchion:
        case weapon_knife_survival_bowie:
        case weapon_knife_butterfly:
        case weapon_knife_push:
            return "Knife";
        default:
            return "Unknown";
        }
    }

    inline const char* gunIcon(weapons weapon) {
        std::map<weapons, const char*> gunIcons = {
            {weapon_ak47, "W"},
            {weapon_m4a1, "S"},
            {weapon_mp9, "O"},
            {weapon_famas, "R"},
            {weapon_ump, "L"},
            {weapon_glock, "D"},
            {weapon_knife, "]"},
            {weapon_knife_t, "["},
            {weapon_deagle, "A"},
            {weapon_elite, "B"},
            {weapon_fiveseven, "C"},
            {weapon_revolver, "J"},
            {weapon_hkp2000, "E"},
            {weapon_p250, "F"},
            {weapon_usp_silencer, "G"},
            {weapon_tec9, "H"},
            {weapon_cz75a, "I"},
            {weapon_mac10, "K"},
            {weapon_bizon, "M"},
            {weapon_mp7, "N"},
            {weapon_p90, "P"},
            {weapon_galilar, "Q"},
            {weapon_m4a1_silencer, "T"},
            {weapon_aug, "U"},
            {weapon_sg556, "V"},
            {weapon_g3sg1, "X"},
            {weapon_scar20, "Y"},
            {weapon_awp, "Z"},
            {weapon_ssg08, "a"},
            {weapon_xm1014, "b"},
            {weapon_sawedoff, "c"},
            {weapon_mag7, "d"},
            {weapon_nova, "e"},
            {weapon_negev, "f"},
            {weapon_m249, "g"},
            {weapon_taser, "h"},
            {weapon_flashbang, "i"},
            {weapon_hegrenade, "j"},
            {weapon_smokegrenade, "k"},
            {weapon_molotov, "l"},
            {weapon_decoy, "m"},
            {weapon_incgrenade, "n"},
            {weapon_c4, "o"},
        };

        auto it = gunIcons.find(weapon);
        if (it != gunIcons.end()) {
            return it->second;
        }

        return "";
    }

    inline float get_tap_interval(weapons id) {
        switch (id) {
        case weapon_deagle:         return 0.811200f;
        case weapon_elite:          return 0.524989f;
        case weapon_fiveseven:      return 0.440000f;
        case weapon_glock:          return 0.304000f;
        case weapon_ak47:           return 0.414000f;
        case weapon_aug:            return 0.429727f;
        case weapon_awp:            return 0.345390f;
        case weapon_famas:          return 0.333333f;
        case weapon_g3sg1:          return 0.544331f;
        case weapon_galilar:        return 0.366667f;
        case weapon_m249:           return 0.828931f;
        case weapon_m4a1:           return 0.381309f;
        case weapon_mac10:          return 0.399729f;
        case weapon_p90:            return 0.372098f;
        case weapon_ump:            return 0.349993f;
        case weapon_xm1014:         return 0.506569f;
        case weapon_bizon:          return 0.331572f;
        case weapon_mag7:           return 0.399729f;
        case weapon_negev:          return 0.399729f;
        case weapon_sawedoff:       return 0.460517f;
        case weapon_tec9:           return 0.391000f;
        case weapon_hkp2000:        return 0.349532f;
        case weapon_mp7:            return 0.437491f;
        case weapon_mp9:            return 0.257890f;
        case weapon_nova:           return 0.460517f;
        case weapon_p250:           return 0.345388f;
        case weapon_scar20:         return 0.544331f;
        case weapon_sg556:          return 0.452886f;
        case weapon_ssg08:          return 0.142096f;
        case weapon_m4a1_silencer:  return 0.381309f;
        case weapon_usp_silencer:   return 0.349532f;
        case weapon_cz75a:          return 0.257198f;
        case weapon_revolver:       return 0.900000f;
        case weapon_bayonet:
        case weapon_knife:
        case weapon_knife_t:
        case weapon_knife_flip:
        case weapon_knife_gut:
        case weapon_knife_karambit:
        case weapon_knife_m9_bayonet:
        case weapon_knife_tactical:
        case weapon_knife_falchion:
        case weapon_knife_survival_bowie:
        case weapon_knife_butterfly:
        case weapon_knife_push:
            return 0.0f;
        default:
            return 0.5f;
        }
    }
};






