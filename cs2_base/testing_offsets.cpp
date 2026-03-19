#include <stdio.h>
#include "base/gameobjs.h"

void matchLoop() {
	Sleep(2000);
	uintptr_t entityList = MM.ReadMem<uintptr_t>(MM.mInfo.base + dwEntityList);
	LocalPlayer localPlayer = LocalPlayer(MM.mInfo.base);
	VIEW_MATRIX viewMatrix = MM.ReadMem<VIEW_MATRIX>(MM.mInfo.base + dwViewMatrix);

	localPlayer.getPawn();
	localPlayer.getTeam();
	localPlayer.getViewAngles();
	localPlayer.getCameraPos();
	localPlayer.getSens();
	localPlayer.getFOVSentitivityAdjust();
	localPlayer.getIsScoped();
	localPlayer.getAimPunchAngle();


	printf("LP team %p\n", localPlayer.team);
	printf("LP view angles %.2f %.2f %.2f\n", localPlayer.viewAngles.x, localPlayer.viewAngles.y, localPlayer.viewAngles.z);
	//printf("LP view angles 2 %f %f %f\n", va.x, va.y, va.z);
	printf("CameraPos %.2f %.2f %.2f\n", localPlayer.cameraPos.x, localPlayer.cameraPos.y, localPlayer.cameraPos.z);
	printf("SENS %.2f\tSENSADJ %.2f\tSCOPED [%c]\n", localPlayer.sens, localPlayer.FOVSAdjust, localPlayer.getIsScoped() ? 'Y' : 'N');
	printf("SHOTSFIRED: %d\tPUNCH ANGLE <%.2f, %.2f>\n", localPlayer.getShotsFired(), localPlayer.aimPunchAngle.x, localPlayer.aimPunchAngle.y);
	Sleep(2000);

	for (int i = 0; i < 64; i++) {
		Entity entity = Entity(i, entityList);
		entity.getController();
		if (entity.controller == 0) continue;
		entity.getPawn();
		entity.getName();
		entity.getHealth();
		if (!(strcmp(entity.name.c_str(), "DemoRecorder")) || (entity.health > 100 || entity.health <= 0)) continue;
		entity.getOrigin();
		entity.getGameSceneNode();
		entity.getBoneArray();
		printf("===================\n");
		printf("NAME:\t%s:\n", entity.name.c_str());
		printf("ID:%u\tPAWN:%u\t[%x]\t[%x]\n", entity.id, entity.idx, ((0x8 * (entity.id & 0x7FFF) >> 9) + 0x10), ( 0x8 * ((entity.idx & 0x7FFF) >> 9) + 0x10));
		printf("HEALTH:\t%d\n", entity.health);
		printf("HEALTH2:\t%d\n", entity.getHealth2());
		printf("ORIGIN:\t%.2f, %.2f, %.2f\n", entity.origin.x, entity.origin.y, entity.origin.z);
		
		Vec3 headPos = MM.ReadMem<Vec3>(entity.boneArray + 6 * 32);

		printf("HEADPOS: \t%.2f, %.2f, %.2f\n", headPos.x, headPos.y, headPos.z);
	}
}


int main(void) {

	printf("Starting...\n");
	getchar();

	do {
		printf("Looking for cs2\n");
		MM.getProcess(L"cs2.exe");
	} while (MM.pID == 0);

	printf("cs2 found pid %ul\n", MM.pID);

	MM.getModule(L"client.dll");

	printf("client dll @ %ull\n", MM.mInfo.base);

	Game game = Game(MM.mInfo.base);


	printf("IN GAME: %c", game.isMatch() ? 'Y' : 'N');
	
	while (!(GetAsyncKeyState(VK_INSERT) & 0x8000)) {
		if (game.isMatch()) {
			matchLoop();

		}
	}

	return 0;
}