#include <SDL2/SDL_events.h>
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_stdinc.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_video.h>
#include <SDL3/SDL_surface.h>
#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include <wchar.h>

int main(){
FILE *pin = stdin;
char *pthrowaway = calloc(1000, sizeof(char));
//Read the First Line(Header File - ignore)
fgets(pthrowaway,1000, pin);
//Read the second line(Image Dimensions)
char *pDimensions = calloc(1000, sizeof(char));
int pHieght=0,pWidth=0;
fgets(pDimensions,1000, pin);
sscanf(pDimensions,"%d %d\n",&pWidth,&pHieght);
printf("Width=%d,Hieght = %d\n",pWidth,pHieght);
//Read the fourth Line(Maximum color -ignore)
fgets(pthrowaway,1000, pin);
free(pthrowaway);
free(pDimensions);
SDL_Init(SDL_INIT_VIDEO);
SDL_Window *pwindow = SDL_CreateWindow("Image Viewer",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,pWidth,pHieght,0);
SDL_Surface *psurface = SDL_GetWindowSurface(pwindow);
Uint8 r=0,g=0,b=0;
Uint32 color = SDL_MapRGB(psurface->format,r,g,b);	
SDL_Rect pixel = (SDL_Rect){0,0,1,1};
for (int y=0;y<pHieght;y++){

for(int x=0;x<pWidth;x++){
	r=(char) getchar(),g=(char)getchar(),b=(char)getchar();
	color = SDL_MapRGB(psurface->format,r,g,b);
	pixel.x=x;
	pixel.y=y;
	SDL_FillRect(psurface,&pixel,color);	
}
}
int app_running = 1;
SDL_UpdateWindowSurface(pwindow);
while(app_running){
SDL_Event event;
while(SDL_PollEvent(&event)){
if(event.type == SDL_QUIT){
app_running = 0;
}
}
SDL_Delay(100);
}
return 0;
}
