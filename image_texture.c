#include <stdlib.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

typedef unsigned char* u_char_p;

unsigned char* img_load(int* width, int* height, int* num_channels, char* file){
	unsigned char* data = stbi_load(
			file,
			width,
			height,
			num_channels,
			4
	);
	return data;
}

void get_color(int x, int y, u_char_p color, int width, int height, u_char_p data){
	if(x<0||y<0){
		color[0] = 0;
		color[1] = 0;
		color[2] = 0;
		color[3] = 0;
	}else{
		unsigned int index = ((y * width) + x) * 4;
		color[0] = data[index+0];
		color[1] = data[index+1];
		color[2] = data[index+2];
		color[3] = data[index+3];
	}
}
