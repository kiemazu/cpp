#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <iostream>
#include <string>
using namespace std;
typedef struct 
{
	int frames;
	int delay;
	int y;
	 
} Animation;

typedef struct
{
	Animation idle;
	Animation walk;
	Animation jump;

} Animations;
class Player
{
public:
	Player(SDL_Renderer* render, string path, string sepath,string thrpath, SDL_FRect srC,
	SDL_FRect desT);
	void update();
	void draw();
	void handle();
	~Player();
private:
	void animation(Animation animation, int now, int delay);
	SDL_Renderer* render;
	SDL_Texture* texture;
	SDL_Texture* texture_run;
	SDL_Texture* texture_jump;
	SDL_FRect src;
	SDL_FRect dest;
	string path;
	string sepath;
	string thrpath;
	int speed;
	Animations animations;
	int current;
	int last;
	bool walk;
	bool notonGround;
	void jumpa();
	void fall(float n);
	SDL_FlipMode flip;
	
};
