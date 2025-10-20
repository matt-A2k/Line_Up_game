#include<SDL2/SDL.h>

int setup(SDL_Window** window, SDL_Renderer** renderer, int width, int height){
	// Initialize SDL
	if(SDL_Init(SDL_INIT_VIDEO) != 0){
		printf("SDL Init Error: %c\n", SDL_GetError());
		return 1;
	}

	// Create an SDL window
	*window = SDL_CreateWindow("window",
			SDL_WINDOWPOS_CENTERED,
			SDL_WINDOWPOS_CENTERED,
			width, height,
			SDL_WINDOW_SHOWN);
	if(*window == nullptr){
		printf("SDL_CreateWindow Error: %c\n", SDL_GetError());
		SDL_Quit();
		return 1;
	}

	// Create a renderer
	*renderer = SDL_CreateRenderer(*window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
	if(*renderer == nullptr){
		SDL_DestroyWindow(*window);
		printf("SDL CreateRenderer Error: %c\n", SDL_GetError());
		SDL_Quit();
		return 1;
	}

	return 0;
}
