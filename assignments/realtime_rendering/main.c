#include <SDL3/SDL.h>
#include "../../graphics.h"
int w = 320;
int h = 240;
void drawCanvas(SDL_Renderer*,Canvas*);
void rotate(float*,float*,float);
int
main()
{
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		SDL_Log("%s\n",SDL_GetError());
		exit(-1);
	}
	SDL_Window* window = SDL_CreateWindow("Rainbow Triangle",640,480,SDL_WINDOW_RESIZABLE);
	SDL_Renderer* renderer = SDL_CreateRenderer(window,0);
	SDL_Event event;
	Canvas* canvas = g_createCanvas(w,h);
	bool isRunning = 1;
	Uint64 LAST = SDL_GetTicks();
	SDL_SetRenderLogicalPresentation(renderer,w,h,SDL_LOGICAL_PRESENTATION_STRETCH);
	float x1 = w/4;
	float y1 = 3*h/4;
	float x2 = 3*w/4;
	float y2 = 3*h/4;
	float x3 = w/2;
	float y3 = h/4;
	float angle = 0;
	while (isRunning) {
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)
				isRunning = false;
			if (event.type == SDL_EVENT_QUIT)
				isRunning = false;

			if (event.type == SDL_EVENT_KEY_DOWN) {
				switch (event.key.key) {
				case SDLK_UP:
					w *= 2;
					h *= 2;
					break;
				case SDLK_DOWN:
					w /= 2;
					h /= 2;
					break;
				}
				switch (event.key.key) {
				case SDLK_UP:
				case SDLK_DOWN:
					x1 = w/4;
					y1 = 3*h/4;
					x2 = 3*w/4;
					y2 = 3*h/4;
					x3 = w/2;
					y3 = h/4;
					g_destroyCanvas(canvas);
					canvas = g_createCanvas(w,h);
					SDL_SetRenderLogicalPresentation(renderer,w,h,SDL_LOGICAL_PRESENTATION_STRETCH);
					break;
				}
			}
		}
		float dt = SDL_GetTicks() - LAST;
		dt /= 1000.0f;	
		LAST = SDL_GetTicks();
		float X1 = x1;
		float Y1 = y1;
		float X2 = x2;
		float Y2 = y2;
		float X3 = x3;
		float Y3 = y3;

		rotate(&X1,&Y1,angle);
		rotate(&X2,&Y2,angle);
		rotate(&X3,&Y3,angle);
		float miny = MIN(MIN(Y1,Y2),Y3);
		g_fill(canvas,0,0,0);
		g_rain_tri(canvas,X1,Y1,X2,Y2,X3,Y3,255,0,0,
						    255,255,0,
						    0,0,255);
	
		angle += dt;
		while (angle > 2*SDL_PI_D) angle -= 2*SDL_PI_D;
		drawCanvas(renderer,canvas);
		SDL_RenderPresent(renderer);
	}
}
void
drawCanvas(SDL_Renderer* renderer,Canvas* canvas)
{
	for (int x=0;x < canvas->width;x++) {
		for (int y=0;y < canvas->height;y++) {
			uint64_t pixel = canvas->buffer[y*canvas->width+x];
			SDL_SetRenderDrawColor(renderer,pixel>>16,(pixel>>8)&0xFF,pixel&0xFF,0);
			SDL_RenderPoint(renderer,x,y);
		}
	}
}
void
rotate(float* x,float* y,float angle)
{
	float old_x = *x - w/2;
	float old_y = h/2 - *y;
	*x = old_x*SDL_cosf(angle) - old_y*SDL_sinf(angle);
	*y = old_x*SDL_sinf(angle) + old_y*SDL_cosf(angle);
	*x += w/2;
	*y *= -1;
	*y += h/2;
}
