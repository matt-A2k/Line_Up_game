#include<SDL2/SDL.h>
#include<SDL2/SDL_keyboard.h>
#ifndef u_char_p
typedef unsigned char* u_char_p;
#endif

typedef struct{
	int x, y;
}Vec2i;

typedef struct{
	float x, y, z;
}Vec3d;

typedef struct{
	double x, y, z;
}Vec3f;

typedef struct{
	int vert_index[3];
	int UV_index[3];
}Face;

typedef struct{
	Vec3d origin;
	Vec3d rotation;
	Vec3d* verts;
	Vec2i* UVs;
	Face* faces;
	int vert_count, tex_count, face_count;
	unsigned char* texture;
}Model;

int cross_product(int x0, int y0, int x1, int y1);

Model load_model(char* file, Vec3d origin, Vec3d rotation, unsigned char* tex_file, int tex_width, int tex_height);

void render_mesh(SDL_Window** window, SDL_Renderer** renderer, Vec3d camera_pos, Model model, unsigned char** texture, int* w, int* h, int* channels, int color[]);
