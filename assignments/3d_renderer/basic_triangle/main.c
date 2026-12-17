#include "../../../graphics.h"
#include <time.h>
#define OBJ_FILE "diablo3_pose.obj"
int w = 1028;
int h = 720;

typedef struct {
	float x,y,z;
}vec3;
void g_bar_tri2(Canvas*,int,int,int,int,int,int,uint8_t,uint8_t,uint8_t);
vec3* parseObj(const char*,size_t*,size_t**,size_t*);

int
main()
{
	srand(time(NULL));
	Canvas* canvas = g_createCanvas(w,h);
	size_t* indices = NULL;
	size_t ind_size = 0;
	size_t vert_size = 0;
	vec3* vertices = parseObj(OBJ_FILE,&vert_size,&indices,&ind_size);
	g_fill(canvas,0,0,0);
	
	for (int i=0;i < ind_size-1;i+=3) {
		int i1 = indices[i] - 1;
		int i2 = indices[i+1] - 1;
		int i3 = indices[i+2] - 1;
		float x1 = (vertices[i1].x+1.0)*w/2;
		float y1 = (-vertices[i1].y+1.0)*h/2;
		float x2 = (vertices[i2].x+1.0)*w/2;
		float y2 = (-vertices[i2].y+1.0)*h/2;
		float x3 = (vertices[i3].x+1.0)*w/2;
		float y3 = (-vertices[i3].y+1.0)*h/2;
		g_bar_tri2(canvas,x1,y1,x2,y2,x3,y3,rand()%255,rand()%255,rand()%255);
		g_circle(canvas,x1,y1,1,255,0,0);
		g_circle(canvas,x2,y2,1,255,0,0);
		g_circle(canvas,x3,y3,1,255,0,0);
	}
	g_writeToPPM(canvas,"new.ppm");
	g_destroyCanvas(canvas);
	return 0;
}
vec3*
parseObj(const char* fileName,size_t* verts_s,size_t** ind,size_t* ind_s) 
{
	//WARNING:LAZY or BAD IMPLEMENTATION AHEAD
	FILE* file = fopen(fileName,"r");
	if (file == NULL) {
		fprintf(stderr,"ERROR:Couldn't load %s.",OBJ_FILE);
		exit(-1);
	}
	//Vertex parsing:
	char c[256];
	float x=0.0f,y=0.0f,z=0;
	size_t i = 0;
	vec3* verts = calloc(sizeof(vec3),2048);

	while (fscanf(file,"%s %f %f %f",&c,&x,&y,&z) != EOF) {
		if (c[0] != 'v') continue;
		if (c[0] == 'v' && c[1] != '\0') continue;
		
		if (i % 2048) {
			verts[i].x = x;
			verts[i].y = y;
			verts[i].z = z;
			i++;	
		}else {
			verts = realloc(verts,(i+2048)*sizeof(vec3));
			verts[i].x = x;
			verts[i].y = y;
			verts[i].z = z;
			i++;	
		}
	}
	verts = realloc(verts,(i+1)*sizeof(vec3));
	*verts_s = i+1;
	rewind(file);
	//Indices parsing:
	i = 0;
	size_t* inds = calloc(sizeof(size_t),2187);
	size_t i1,i2,i3,i4,i5,i6,i7,i8,i9;
	while (fscanf(file,"%s %d/%d/%d %d/%d/%d %d/%d/%d",&c,&i1,&i2,&i3,&i4,&i5,&i6,&i7,&i8,&i9) != EOF) {
		if (c[0] != 'f') continue;
		if (c[0] == 'f' && c[1] != '\0') continue;
		
		if (i % 2187) {
			inds[i++] = i1;
			inds[i++] = i4;
			inds[i++] = i7;
		}else {
			inds = realloc(inds,(i+2187)*sizeof(vec3));
			inds[i++] = i1;
			inds[i++] = i4;
			inds[i++] = i7;
		}
	}
	inds = realloc(inds,(i+1)*sizeof(size_t));
	*ind_s = i+1;
	*ind = inds;
	fclose(file);
	return verts;
}

void
g_bar_tri2(Canvas* canvas,int x1,int y1,
			  int x2,int y2,
			  int x3,int y3,
			  uint8_t r,uint8_t g,uint8_t b)
{
	int minx = g_min3(x1,x2,x3);
	int miny = g_min3(y1,y2,y3);
	int maxx = g_max3(x1,x2,x3);
	int maxy = g_max3(y1,y2,y3);
	double total_area = g_signed_area(x1,y1,x2,y2,x3,y3);
	if (total_area <1) return;
	for (int x=minx;x <= maxx;x++) {
		for (int y=miny;y <= maxy;y++) {
			double alpha = g_signed_area(x,y,x2,y2,x3,y3) / total_area;
			double beta = g_signed_area(x,y,x3,y3,x1,y1) / total_area;
			double gamma = g_signed_area(x,y,x1,y1,x2,y2) / total_area;
			if (alpha < 0 || beta < 0 || gamma < 0) continue;
			g_pixel(canvas,x,y,r,g,b);
		}
	}
}
