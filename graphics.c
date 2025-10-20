#include<SDL2/SDL.h>
#include<math.h>
#include"graphics.h"
#include"image_texture.h"

#define max(x,y) (x>y?x:y)
#define min(x,y) (x<y?x:y)

int cross_product(int x0, int y0, int x1, int y1){
	return (x0*y1) - (y0*x1);
};

Vec3d rotate_y(Vec3d vec, int angle){
	return (Vec3d) {
		(cos(angle)*vec.x) + (sin(angle)*vec.z), vec.y,
		(-sin(angle)*vec.x)+ (cos(angle)*vec.z)
	};
}

static int focal_length = 400;

void render_mesh(SDL_Window** window, SDL_Renderer** renderer, Vec3d camera_pos,
		Model model, unsigned char** texture,
		int* w, int* h, int* channels, int color[]){

	int width, height;
	SDL_GetWindowSize(*window, &width, &height);

	Vec3d rotated_verts[model.vert_count];
	for(int v=0; v!=model.vert_count; v++){
		rotated_verts[v]= rotate_y(model.verts[v], model.rotation.y);
	}

	Vec2i points[model.vert_count];
	for(int p=0; p!=model.vert_count; p++){
		Vec3d point = {
			-rotated_verts[p].x - model.origin.x + camera_pos.x,
			-rotated_verts[p].y - model.origin.y + camera_pos.y,
			-rotated_verts[p].z - model.origin.z + camera_pos.z
		};

		points[p] = (Vec2i){
			((point.x / point.z) * focal_length) + (width/2),
			((point.y / point.z) * focal_length) + (height/2)
		};
	}

	for(int p=0; p!=model.vert_count; p++){
		SDL_SetRenderDrawColor(*renderer, color[0], color[1], color[2], 255);
		SDL_RenderDrawPoint(*renderer, points[p].x, points[p].y);
	}
};

