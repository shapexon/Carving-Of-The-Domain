#include "control/game.h"
#include "world-generator/map.h"
#include <iostream>
#define STB_IMAGE_IMPLEMENTATION
#include "external/stb_image.h"


int main(/*int argc, char *argv[]*/) {
	try {
		Game game("Carving of the Domain", 1600, 1000);
		game.run();
	}
	catch (const std::exception &e) {
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "ERROR!", e.what(), nullptr);
		return 1;
	}
	
	return 0;
}
