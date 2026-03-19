#include "base/entry.h"
#include "imdiscord/menu.h"

#define W 1280
#define H 720

void draw(void) {
	static bool showMenu = false;
	static bool keydown = false;
	if (GetAsyncKeyState(VK_INSERT) & 0x8000)
	{
		if (!keydown)
		{
			showMenu = !(showMenu);
			keydown = true;
		}
	}
	else
		keydown = false;
	menu(showMenu);
	entry::gameLoop();
}


int main(void) {

	printf("Starting...");
	getchar();
	MemoryManager MM{};


	do {
		printf("Looking for cs2\n");
		MM.getProcess(L"cs2.exe");
	} while (MM.pID == 0);

	MM.getModule(L"client.dll", "client.dll");
	MM.getModule(L"matchmaking.dll", "matchmaking.dll");
	MM.getModule(L"engine2.dll", "engine2.dll");


	Client::get()->init(MM.mInfos["client.dll"].base);
	Matchmaking::get()->init(MM.mInfos["matchmaking.dll"].base);
	Engine::get()->init(MM.mInfos["engine2.dll"].base);
	//shared::client.init(MM.mInfos["client.dll"].base);
	//shared::matchmaking.init(MM.mInfos["matchmaking.dll"].base);
	//shared::engine.init(MM.mInfos["engine2.dll"].base);
	shared::DC = discord::DiscordController{};
	mm::MM = MM;
	init_config(&shared::config);

	LoadLibrary(L"win32u");
	aimbot::init();
	shared::map_parser.init();
	printf("press any key...");
	getchar();

	try
	{
		imWrapper::ImArtist::get().attachWindow(shared::DC, "Counter-Strike 2", "", draw);
	}
	catch (imWrapper::WrapperException& e)
	{
		printf("%s", e.what());
	}
	aimbot::uninit();
	shared::map_parser.unload();
	free_config(&shared::config);

	system("pause");

	return 0;
}