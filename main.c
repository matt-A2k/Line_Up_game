#include<SDL2/SDL.h>
#include<SDL2/SDL_keyboard.h>
#include<stdio.h>
#include<math.h>
#include"stb_image.h"
#include"graphics.h"
#include"image_texture.h"

#define pi 3.1415926

#define max(x,y) (x>y?x:y)
#define min(x,y) (x<y?x:y)

#ifndef u_char_p
typedef unsigned char* u_char_p;
#endif

enum game_states{
	playing,
	lost,
	win
};

int setup(SDL_Window** window, SDL_Renderer** renderer, int width, int height);

int main(int argc, char* argv[]){

	SDL_Window* window;
	SDL_Renderer* renderer;
	if(setup(&window, &renderer, 680, 400))
		return 1;

	float gap = 3.0;
	int max_shapes = 3;
	Vec3d camera_pos = {2.75, 0.0f, 8.0f};

	char tex_file[] = "texture.png";
	int width, height, num_channels;
	unsigned char* img = img_load(&width, &height, &num_channels, tex_file);

	//char file[]="debug.obj";
	char file[]="monkey.obj";

	Model box[max_shapes];
	Vec3d origin = {0,0,0};
	Vec3d rotation = {0,0,0};

	for(int x=0; x!=max_shapes; x++){
		box[x] = load_model(file, origin, rotation, tex_file, width, height);
		box[x].origin.x+=x*gap;
		box[x].rotation.y+=x*pi/5.0;
	}

	SDL_Event event;
	bool RUNNING = true;
	unsigned int frame = 0;
	int game_state = playing;
	int level = 0;
	bool is_aligned = false;
	int selected = 0;
	double speed = 0.0625;
	int colors[2][3] = {{0,255,255}, {255,255,0}};
	double threshold = 1.8;

	while(RUNNING){
		frame++;
		SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
		SDL_RenderClear(renderer);

		switch(game_state){
			case playing:
				for(int i=0; i!=max_shapes; i++){
					box[i].rotation.y = fmod((box[i].rotation.y + speed*(int)(selected==i)), pi);
					render_mesh(&window, &renderer, camera_pos,
							box[i], &img, &width, &height, &num_channels, colors[(int)(selected==i)]);
				}

				is_aligned = (box[0].rotation.y > threshold) &&
										 (box[1].rotation.y > threshold) &&
										 (box[2].rotation.y > threshold);
				//printf("is_aligned: %f %f %f\n", box[0].rotation.y, box[1].rotation.y,  box[2].rotation.y);

				if(level == 5){
					game_state = win;
					printf("WIN\n");
				}else if(is_aligned){
					level++;
					printf("level: %d\n", level);
					is_aligned = false;
					for(int m=0; m!=max_shapes; m++){
						box[m].rotation.y = m*m;
					}
				}
				break;
			case win:
				break;
			case lost:
				break;
		}

		SDL_RenderPresent(renderer);

		// keyboard events
		while(SDL_PollEvent(&event)){
			if(event.type == SDL_QUIT){
				RUNNING = false;
			}else if(event.type == SDL_KEYDOWN){
				// Get key pressed
				SDL_Keycode key = event.key.keysym.sym;
				switch(key){
					case SDLK_SPACE:
						break;
					case SDLK_LEFT:
						selected = (unsigned int)(selected+1)%max_shapes;
						break;
					case SDLK_RIGHT:
						selected = (unsigned int)(selected-1)%max_shapes;
						break;
				}
			}
		}

	}

	free(img);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
};
