#include"graphics.h"
#include<stdlib.h>
#include<string.h>
#include<stdio.h>

Model load_model(char* file, Vec3d origin, Vec3d rotation, unsigned char* tex_file, int tex_width, int tex_height){
	Vec3d* verts;
	Vec2i* UVs;
	Face* faces;

	FILE *f=fopen(file, "r");
	if(!f){
		printf("Failed to load file\n");
		return (Model){origin, rotation, verts, UVs, faces, 0, 0, 0, NULL};
	}

	char v_mask[]="v ";
	char vt_mask[]="vt";
	char f_mask[]="f ";
	int vert_count=0;
	int tex_count=0;
	int face_count=0;

	char line[256];
	while(fgets(line, sizeof(line), f)){
		if(memcmp(v_mask, line, 2)==0){ vert_count++;}
		else if(memcmp(vt_mask, line, 2)==0){ tex_count++;}
		else if(memcmp(f_mask, line, 2)==0){ face_count++;}
	};

	verts = malloc(sizeof(Vec3d)*vert_count);
	UVs = malloc(sizeof(Vec2i)*tex_count);
	faces = malloc(sizeof(Face)*face_count);

	rewind(f);
	vert_count=0;
	tex_count=0;
	face_count=0;

	while(fgets(line, sizeof(line), f)){
		if(memcmp(v_mask, line, 2)==0){
			float vertex[3];
			short axis_index=0;
			int n=0;
			for(int n=0; line[n]!='\n'; n++){
				if(line[n]==' '){
					vertex[axis_index]=atof(line+n);
					axis_index++;
				}
			}
			verts[vert_count]=(Vec3d){vertex[0], -vertex[1], -vertex[2]};
			vert_count++;
		}else if(memcmp(vt_mask, line, 2)==0){
			float UV[2];
			short point_index=0;
			int n=0;
			for(int n=0; line[n]!='\n'; n++){
				if(line[n]==' '){
					UV[point_index]=atof(line+n);
					point_index++;
				}
			}
			UVs[tex_count]=(Vec2i){
				(int)(tex_width*UV[0]),
				(int)(tex_height*UV[1])
			};
			tex_count++;
		}else if(memcmp(f_mask, line, 2)==0){
			int vert_index[3];
			int UV_index[3];
			short axis_index=0;
			int n=0;
			for(int n=0; line[n]!='\n'; n++){
				if(line[n]==' '){
					vert_index[axis_index]=atoi(line+n);
					while(line[n]!='/')n++;
					UV_index[axis_index]=atoi(line+n+1);
					axis_index++;
				}
			}
			faces[face_count]=(Face){
				{vert_index[0], vert_index[1], vert_index[2]},
					{UV_index[0], UV_index[1], UV_index[2]}
			};
			face_count++;
		}
	};

	return (Model){origin, rotation, verts, UVs, faces, vert_count, tex_count, face_count, tex_file};
}
