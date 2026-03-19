#include "menu.h"

void _draw(void) {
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
}

int _main(void) {
	discord::DiscordController DC;
	try
	{
		imWrapper::ImArtist::get().attachWindow(DC, "Counter-Strike 2", "", _draw);
	}
	catch (imWrapper::WrapperException& e)
	{
		printf("%s\n", e.what());
	}

	system("pause");
	
	return 0;
	
}