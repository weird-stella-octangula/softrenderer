#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#include "graphics.h"
void g_rain_tri(Canvas*,int,int,int,int,int,int);
int main()
{
	srand(time(NULL));
	Canvas* canvas = g_createCanvas(640,480);
	g_fill(canvas,0,0,0);
	/*
	int x1 = rand()%255;
	int y1 = rand()%255;
	int x2 = rand()%255;
	int y2 = rand()%255;
	int x3 = rand()%255;
	int y3 = rand()%255;
	
	g_tri(canvas,x1,y1,x2,y2,x3,y3,255,0,0);
	*/
	int x1 = 160;
	int y1 = 360;
	int x2 = 480;
	int y2 = 360;
	int x3 = 320;
	int y3 = 120;

	LOG(x1,y1);
	LOG(x2,y2);
	LOG(x3,y3);
	g_rain_tri(canvas,x1,y1,x2,y2,x3,y3);
	g_line(canvas,x1,y1,x2,y2,255,255,255);
	g_line(canvas,x1,y1,x3,y3,255,255,255);
	g_line(canvas,x2,y2,x3,y3,255,255,255);
	g_writeToPPM(canvas,"new.ppm");
	g_destroyCanvas(canvas);
	return 0;
}
void
g_rain_tri(Canvas* canvas,int x1,int y1,
			  int x2,int y2,
			  int x3,int y3)
{
	if ( y1 > y2 ) { g_swapi(&x1,&x2);g_swapi(&y1,&y2); }
	if ( y1 > y3 ) { g_swapi(&x1,&x3);g_swapi(&y1,&y3); }
	if ( y2 > y3 ) { g_swapi(&x2,&x3);g_swapi(&y2,&y3); }
	
	int total_height = y3-y1;
	int total_width = x3-x1;
	LOG(x1,y1);
	LOG(x2,y2);
	LOG(x3,y3);
	if (y1 != y2) {
		int segment_width = x2 - x1;
		int segment_height = y2 - y1;
		LOG(segment_width,segment_height);
		for (int y=0;y <= segment_height;y++) {
			int xFirst = (total_width*y)/total_height;
			int xSecond = (segment_width*y)/segment_height;
			if (xFirst > xSecond) g_swapi(&xFirst,&xSecond);
			for (int x=xFirst;x<=xSecond;x++) {
				float r = 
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
/*
Buggy,and inaccurate
void
g_line(Canvas* canvas,int x1,int y1,int x2,int y2,uint8_t r,uint8_t g,uint8_t b)
{
	int dx,dy;
	dx = x2 - x1;
	dy = y2 - y1;
	bool wasRounded = 0;//bool to keep track of when was rounded so to not round twice
	if (abs(dx) > abs(dy)) {
		if (x1 > x2) {
			printf("X1:%d,Y1:%d\nX2:%d,Y2:%d\n",x1,y1,x2,y2);
			int temp = x1;
			x1 = x2;
			x2 = temp;
			printf("X1:%d,Y1:%d\nX2:%d,Y2:%d\n",x1,y1,x2,y2);
		}
		int a = (dy << 4)/dx;
		int y = 0;
		int rounded_y = 0;
		printf("%d\n",a);
		for (int x=0;x <= dx;x++) {
			g_pixel(canvas,x1+x,y1+rounded_y,r,g,b);
			printf("X:%d,Y%d\n",x1+x,y1+rounded_y);
			y += a;
			printf("%d\n",y);
			if (y >= 16) {
				y -= 16;
				if (!wasRounded) rounded_y++;
				wasRounded = 0;
			}else if (y >= 8 && !wasRounded) { // (y >= 0.5)
				wasRounded = 1;
				rounded_y++;
			}
		}
	}else {
		if (y1 > y2) {
			printf("X1:%d,Y1:%d\nX2:%d,Y2:%d\n",x1,y1,x2,y2);
			int temp = y1;
			y1 = y2;
			y2 = temp;
			printf("X1:%d,Y1:%d\nX2:%d,Y2:%d\n",x1,y1,x2,y2);
		}
		int inv_a = (dx << 4)/dy;
		int x = 0;
		int rounded_x = 0;
		printf("%d\n",inv_a);
		for (int y = 0;y <= dy;y++) {
			g_pixel(canvas,x1 + rounded_x,y1+y,r,g,b);
			printf("X:%d,Y%d\n",x1+rounded_x,y1+y);
			x += inv_a;
			printf("%d\n",x);
			if (x >= 16) {
				x -= 16;
				if (!wasRounded) rounded_x++;
				wasRounded = 0;
			}else if (x >= 8 && !wasRounded) {
				wasRounded = 1;
				rounded_x++;
			}
		}
	}
}
*/
