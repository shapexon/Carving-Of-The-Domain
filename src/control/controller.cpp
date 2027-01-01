#include "control/controller.h"

/* === Strategic (Campaign) Controller */

#include <algorithm>




StrategicController::StrategicController(Renderer *r, Camera *c) {

	renderer = r;
	camera = c;
	//createGame(&nationList);
	map.loadMap();
	int w = map.getWidth(), h = map.getHeight();
	c->move(w/2.0f, h/2.0f);
	/*std::vector<SDL_Color> pixelList(w * h);*/

	for ( int y = 0; y < h; y++ ) {
		for (int x = 0; x < w; x ++ ) {
	
		renderer->addMapNode(x, y, map.getNode(x, y).elevation);
			/*Uint8 elev = static_cast<Uint8>(map.getNode(x, y).elevation);

			pixelList[(y * w) + x] = colorForElevation(elev);
			if (map.getNode(x, y).river) {
				pixelList[(y * w) + x] = {10, 25, 80, 255};
			}
			if (map.getNode(x, y).road) {
				pixelList[(y * w) + x] = {0, 0, 0, 255};
			}
			if (map.getNode(x, y).bridge) {
				pixelList[(y * w) + x] = {255, 0, 0, 255};
			}*/
		}
	}

	renderer->uploadMap(w, h);

	/*tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC, w, h);
	SDL_UpdateTexture(tex, NULL, pixelList.data(), w * sizeof(Uint32));*/
	

}

void StrategicController::draw() {
}

void StrategicController::step() {
	int i;
	for ( Nation& nation : nationList ) {
		nation.tickAI();
	}
}
void StrategicController::handleEvent(const SDL_Event &event) {
	 if (event.type == SDL_EVENT_MOUSE_MOTION &&
		(event.motion.state & SDL_BUTTON_LMASK)) {
		camera->rotate(-event.motion.xrel * 0.005f,
					event.motion.yrel * 0.005f);
	}

	if (event.type == SDL_EVENT_MOUSE_WHEEL) {
		camera->zoom(-event.wheel.y * 10.0f);
	}
}

void StrategicController::input(const bool *keys) {
	float dx = 0, dy = 0;

	if (keys[SDL_SCANCODE_D]) dx += 10;
	if (keys[SDL_SCANCODE_A]) dx -= 10;
	if (keys[SDL_SCANCODE_W]) dy += 10;
	if (keys[SDL_SCANCODE_S]) dy -= 10;

	camera->move(dx, dy);
}

/* === Combat (RTS) Controller */

void CombatController::draw() {

}

void CombatController::step() {

}
void CombatController::handleEvent(const SDL_Event &event) {

}

void CombatController::input(const bool *keys) {

}


/* === Text (Dialogue) Controller === */


void TextController::draw() {

}

void TextController::step() {

}
void TextController::handleEvent(const SDL_Event &event) {

}

void TextController::input(const bool *keys) {

}
