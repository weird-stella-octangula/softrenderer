#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#include "graphics.h"
int main()
{
	int w = 640;
	int h = 480;
	srand(time(NULL));
	Canvas* canvas = g_createCanvas(w,h);
	g_fill(canvas,0,0,0);
	int x1 = w/4;
	int y1 = 3*h/4;
	int x2 = 3*w/4;
	int y2 = 3*h/4;
	int x3 = w/2;
	int y3 = h/4;

	LOG(x1,y1);
	LOG(x2,y2);
	LOG(x3,y3);
	g_rain_tri(canvas,x1,y1,x2,y2,x3,y3,255,0,0,
					    255,255,0,
					    0,255,0);

	g_writeToPPM(canvas,"new.ppm");
	g_destroyCanvas(canvas);
	return 0;
}
