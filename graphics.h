#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define LOG(x,y) printf("X:%d,Y:%d\n",x,y);
#define MIN(x,y) ((x > y) ? y : x)
#define MAX(x,y) ((x > y) ? x : y)

typedef struct {
	size_t width;
	size_t height;
	uint64_t* buffer;
}Canvas;
Canvas* g_createCanvas(int,int);
void g_pixel(Canvas*,int,int,uint8_t,uint8_t,uint8_t);
void g_fill(Canvas*,int,int,int);
void g_writeToPPM(const Canvas*,const char*);
void g_destroyCanvas(Canvas*);

void g_swapi(int*,int*);
void g_line(Canvas*,int,int,int,int,uint8_t,uint8_t,uint8_t);
void g_tri(Canvas*,int,int,int,int,int,int,uint8_t,uint8_t,uint8_t);

void g_circle(Canvas*,int,int,float,uint8_t,uint8_t,uint8_t);
	
double g_signed_area(int,int,int,int,int,int);
void g_bar_tri(Canvas*,int,int,int,int,int,int,uint8_t,uint8_t,uint8_t);
void g_rain_tri(Canvas*,int,int,int,int,int,int,uint8_t,uint8_t,uint8_t,uint8_t,uint8_t,uint8_t,uint8_t,uint8_t,uint8_t);
int g_min3(int,int,int);
int g_max3(int,int,int);
Canvas*
g_createCanvas(int w,int h)
{
	Canvas* canvas = malloc(sizeof(Canvas));
	if (!canvas->buffer) {
		canvas->buffer = calloc(w*h,sizeof(uint64_t));
	}else{
		canvas->buffer = realloc(canvas->buffer,w*h*sizeof(uint64_t));
	}
	memset(canvas->buffer,0,w*h*sizeof(int64_t));
	canvas->width = w;
	canvas->height = h;
	return canvas;
}
void
g_pixel(Canvas* canvas,int x,int y,uint8_t r,uint8_t g,uint8_t b)
{
	if (y < 0 || x < 0) return;
	if (y >= canvas->height || x >= canvas->width) return;

	canvas->buffer[y*canvas->width+x] = (r<<16) | (g<<8) | (b);
}
void
g_fill(Canvas* canvas,int r,int g,int b)
{
	for (int x = 0;x < canvas->width;x++)  {
		for (int y = 0;y < canvas->height;y++)  {
			g_pixel(canvas,x,y,r,g,b);
		}
	}
}
void
g_destroyCanvas(Canvas* canvas)
{
	free(canvas);
}
void
g_writeToPPM(const Canvas* canvas,const char* filePath) {
	FILE* file = fopen(filePath,"w");
	if (!file) {
		puts("Couldn't open");
		exit(-1);
	}
	fprintf(file,"P3\n");
	fprintf(file,"%d %d ",canvas->width,canvas->height);
	fprintf(file,"255\n");
	for (int i=0;i < canvas->width*canvas->height;i++) { //0xRRGGBB
		fprintf(file,"%d %d %d\n",(canvas->buffer[i]>>16)&0xFF,(canvas->buffer[i]>>8)&0xFF,(canvas->buffer[i])&0xFF);
	}
	fclose(file);
}
void
g_swapi(int* x1,int* x2)
{
	int temp = *x1;
	*x1 = *x2;
	*x2 = temp;
}
void 
g_tri(Canvas* canvas,int x1,int y1,
		     int x2,int y2,
		     int x3,int y3,
		     uint8_t r,uint8_t g,uint8_t b)
{	// y1 , y2 ,y3 from lowest to highest (low = biggest y value)
	if ( y1 > y2 ) { g_swapi(&x1,&x2);g_swapi(&y1,&y2); }
	if ( y1 > y3 ) { g_swapi(&x1,&x3);g_swapi(&y1,&y3); }
	if ( y2 > y3 ) { g_swapi(&x2,&x3);g_swapi(&y2,&y3); }
	
	int total_height = y3-y1;
	int total_width = x3-x1;
	if (y1 != y2) {
		int segment_width = x2 - x1;
		int segment_height = y2 - y1;
		for (int y=0;y <= segment_height;y++) {
			int xFirst = (total_width*y)/total_height;
			int xSecond = (segment_width*y)/segment_height;
			if (xFirst > xSecond) g_swapi(&xFirst,&xSecond);
			for (int x=xFirst;x<=xSecond;x++) {
				g_pixel(canvas,x1+x,y1+y,r,g,b);
			}
		}
	}
	if (y2 != y3) {
		int segment_width = x3 - x2;
		int segment_height = y3 - y2;
		LOG(segment_width,segment_height);
		for (int y=0;y <= segment_height;y++) {
			int xFirst = (total_width*y)/total_height;
			int xSecond = (segment_width*y)/segment_height;
			if (xFirst > xSecond) g_swapi(&xFirst,&xSecond);
			for (int x=xFirst;x<=xSecond;x++) {
				g_pixel(canvas,x3-x,y3-y,r,g,b);
			}
		}
	}
	
}
void
g_line(Canvas* canvas,int x1,int y1,int x2,int y2,uint8_t r,uint8_t g,uint8_t b)
{
	// X1=160;Y=360
	// X2=320;Y=120
	int dx,dy;
	dx = x2 - x1;
	dy = y2 - y1;
	if (abs(dx) > abs(dy)) {
		if (x1 > x2) {g_swapi(&x1,&x2);g_swapi(&y1,&y2);}
		float a = (dx==0) ? 0 : (float)dy/dx;
		float y = (float)y1;
		for (int x=x1;x <= x2;x++) {
			g_pixel(canvas,x,(int)y,r,g,b);
			y += a;
		}
	}else {
		if (y1 > y2) {g_swapi(&y1,&y2);g_swapi(&x1,&x2);}
		float inv_a = (dy==0) ? 0 : (float)dx/dy;
		float x = x1;
		for (int y = y1;y <= y2;y++) {
			g_pixel(canvas,(int)x,y,r,g,b);
			x += inv_a;
		}
	}
}

double
g_signed_area(int x1,int y1,int x2,int y2,int x3,int y3)
{
	return 0.5*(x1*(y2-y3) + x2*(y3-y1) + x3*(y1-y2));
}
void
g_bar_tri(Canvas* canvas,int x1,int y1,
			  int x2,int y2,
			  int x3,int y3,
			  uint8_t r,uint8_t g,uint8_t b)
{
	int minx = g_min3(x1,x2,x3);
	int miny = g_min3(y1,y2,y3);
	int maxx = g_max3(x1,x2,x3);
	int maxy = g_max3(y1,y2,y3);
	double total_area = g_signed_area(x1,y1,x2,y2,x3,y3);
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

void
g_rain_tri(Canvas* canvas,int x1,int y1,
			  int x2,int y2,
			  int x3,int y3,
			  uint8_t r1,uint8_t g1,uint8_t b1,
			  uint8_t r2,uint8_t g2,uint8_t b2,
			  uint8_t r3,uint8_t g3,uint8_t b3)
{
	int minx = g_min3(x1,x2,x3);
	int miny = g_min3(y1,y2,y3);
	int maxx = g_max3(x1,x2,x3);
	int maxy = g_max3(y1,y2,y3);
	double total_area = g_signed_area(x1,y1,x2,y2,x3,y3);
	for (int x=minx;x <= maxx;x++) {
		for (int y=miny;y <= maxy;y++) {
			double alpha = g_signed_area(x,y,x2,y2,x3,y3) / total_area;
			double beta = g_signed_area(x,y,x3,y3,x1,y1) / total_area;
			double gamma = g_signed_area(x,y,x1,y1,x2,y2) / total_area;
			int r = r1*alpha + r2*beta + r3*gamma;
			int g = g1*alpha + g2*beta + g3*gamma;
			int b = b1*alpha + b2*beta + b3*gamma;		
			if (alpha < 0 || beta < 0 || gamma < 0) continue;
			g_pixel(canvas,x,y,r,g,b);
		}
	}
}
void 
g_circle(Canvas* canvas ,int cx,int cy,float radius,uint8_t r,uint8_t g,uint8_t b)
{
	int radius_sqrd = radius*radius;
	for (int x = cx-radius;x <= cx+radius;x++) {
		for (int y=cy-radius;y <= cy+radius;y++) {
			int d2 = (y-cy)*(y-cy) + (x-cx)*(x-cx);//distance squared
			if (d2 <= radius_sqrd) {
				g_pixel(canvas,x,y,r,g,b);		
			}
		}
	}
}

int g_max3(int x1,int x2,int x3) {
	int x = x1;
	if (x < x2) x = x2;
	if (x < x3) x = x3;
	return x;
}
int g_min3(int x1,int x2,int x3) {
	int x = x1;
	if (x > x2) x = x2;
	if (x > x3) x = x3;
	return x;
}
