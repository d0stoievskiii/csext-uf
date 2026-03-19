class Entity {
public:

    uint32_t idx;
    int32_t id;
    uintptr_t entityList;

    void init(int32_t index, uintptr_t list);

    uintptr_t getEntry(int32_t index);
    uintptr_t getEntry(uint32_t index);

    uintptr_t controller;
    uintptr_t getController();

    int32_t health;
    int32_t getHealth();

    int32_t getHealth2();

    uintptr_t team;
    uintptr_t getTeam();

    Vec3 origin;
    Vec3 getOrigin();

    uintptr_t GameSceneNode;
    uintptr_t getGameSceneNode();

    uintptr_t boneArray;
    uintptr_t getBoneArray();

    uintptr_t pawn;
    uintptr_t getPawn();
    uintptr_t getPawnByID(int id);

    std::string name;
    std::string getName();

    std::string weaponName;
    std::string getWeaponName();

    Vec3 getBonePos(int bone);

    float distToCrosshair;
    float disToPlayer;
    Vec3 aimToAngle;

    Vec3 viewAngles;
    Vec3 getViewAngles();

    Vec3 cameraPos;
    Vec3 getCameraPos();

    Vec3 headPos;

    bool visible;
    bool visibility_check(Vec3 ray_start);
};

class LocalPlayer {
public:
    uintptr_t controller;
    uintptr_t client;

    LocalPlayer(uintptr_t _client) {
        client = _client;
        controller = mm::MM.ReadMem<uintptr_t>(client + dwLocalPlayerController);
    }

    uintptr_t team;
    uintptr_t getTeam();

    uintptr_t pawn;
    uintptr_t getPawn();

    Vec3 viewAngles;
    Vec3 getViewAngles();
    Vec3 getViewAngles2();

    Vec3 cameraPos;
    Vec3 getCameraPos();

    Vec3 pos;
    Vec3 getPos();

    float sens;
    float getSens();

    float FOVSAdjust;
    float getFOVSentitivityAdjust();

    UTILVEC aimPunchCache;
    UTILVEC getAimPunchCache();

    Vec2 aimPunchAngle;
    Vec2 getAimPunchAngle();

    Vec3 origin;
    Vec3 getOrigin();

    int shotsFired;
    int getShotsFired();

    bool getIsScoped();

    int getCrosshairEntity();

    int weaponID;
    int getWeaponID();

    float throwStrenght();

    Vec3 vecVelocity();

    Vec3 vecView();

    inline void update() {
        getPawn();
        getTeam();
        getSens();
        getCameraPos();
        getViewAngles();
        getPos();
        getWeaponID();
        getFOVSentitivityAdjust();
    }
};