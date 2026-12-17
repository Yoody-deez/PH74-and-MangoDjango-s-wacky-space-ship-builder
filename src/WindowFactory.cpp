#include "WindowFactory.h"
#include <SDL3/SDL.h>
#include <random>

WindowFactory::WindowSet WindowFactory::createWindows() {
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<> distrib(300, 400);
	int gSize = distrib(gen);

	SDL_DisplayID primaryDisplay = SDL_GetPrimaryDisplay();
	SDL_Rect displayBounds;
	SDL_GetDisplayBounds(primaryDisplay, &displayBounds);

	int gX = displayBounds.x + (displayBounds.w - gSize) / 2;
	int gY = displayBounds.y + (displayBounds.h - gSize) / 2;

	WindowSet set;
	set.game = make_unique<Window>("Wacky Spaceship Builder", gX, gY, gSize);

	return set;
}
