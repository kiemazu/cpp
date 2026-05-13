#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <iostream>
#include <string>
#include "Player.h"
using namespace std;
/*
class Enemy
{
public:
	Enemy(SDL_Renderer* render);
	SDL_AppResult follow(Player* target) {
		if (dest.x + speed <= target.x) {
			dest.x += speed;
		}
		else if (dest.x - speed >= target.x) {
			dest.x -= speed;
		}
		else {
			dest.x = rect.x;
		}
		if (dest.y + speed <= target.y) {
			dest.y += speed;
		}
		else if (dest.y - speed >= rect.y) {
			dest.y -= speed;
		}
		else {
			dest.y = rect.y;
		}
		int distX = rect.x - dest.x;
		int distY = rect.y - dest.y;
		if (distX > -20 && distX < 50 && distY > -50 && distY < 50) {
			return SDL_APP_SUCCESS;
		}


	}
	void contact();
	void draw();
	void update();
	~Enemy();

private:
	SDL_Renderer* render;
	SDL_FRect dest;
	int speed;


};
void Enemy::update() {

}
void Enemy::draw() {

	SDL_SetRenderDrawColor(render, 255, 0, 0, 255);
	SDL_RenderFillRect(render, &dest);
}
void Enemy::contact() {

}
Enemy::Enemy(SDL_Renderer* render): render(render)
{
	dest = { 400, 300, 50 ,50 };
	speed = 3;
}
Enemy::~Enemy()
{
}
*/

static SDL_Window* window;
static SDL_Renderer* render;
const SDL_FRect pol = { 0, 468, 800, 200};
Player* player = nullptr;
SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[]) {
	SDL_Init(SDL_INIT_VIDEO);
	SDL_CreateWindowAndRenderer("firstime", 800, 600, 0, &window, &render);
	player = new Player(render, "img/qwe.png", "img/rty.png","img/jump.png", {0, 0, 80, 80}, {0,350,80 * 2,80 * 2});
	return SDL_APP_CONTINUE;
}
SDL_AppResult SDL_AppIterate(void* appstate) {

	SDL_SetRenderDrawColor(render, 0, 0, 255, 0);
	SDL_RenderClear(render);

	SDL_SetRenderDrawColor(render, 0, 0, 0, 0);
	SDL_RenderFillRect(render, &pol);
	/*
	if (monctr.x + speed <= rect.x) {
		monctr.x += speed;
	}
	else if (monctr.x - speed >= rect.x) {
		monctr.x -= speed;
	}
	else {
		monctr.x = rect.x;
	}
	if (monctr.y + speed <= rect.y) {
		monctr.y += speed;
	}
	else if (monctr.y - speed >= rect.y) {
		monctr.y -= speed;
	}
	else {
		monctr.y = rect.y;
	}
	int distX = rect.x - monctr.x;
	int distY = rect.y - monctr.y;
	if (distX > -20 && distX < 50 && distY > -50 && distY < 50) {
		return SDL_APP_SUCCESS;
	}
	
	
	
	SDL_SetRenderDrawColor(render, 255, 0, 0, 255);
	SDL_RenderFillRect(render, &monctr);*/

	player->update();
	player->draw();
	
	
	SDL_RenderPresent(render);  
	SDL_Delay(16);
	return SDL_APP_CONTINUE;
}
SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
	switch (event->type) {
	case SDL_EVENT_QUIT:
		return SDL_APP_SUCCESS;
		break;
	}
	player->handle();
	return SDL_APP_CONTINUE;
}
void SDL_AppQuit(void* appstate, SDL_AppResult result) {
}