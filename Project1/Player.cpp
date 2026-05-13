#include "Player.h"
using namespace std;
void Player::jumpa() {
	if (notonGround == false) {
		dest.y -= 20;
		dest.y -= 15;
		dest.y -= 10;
		dest.y -= 5;
		notonGround = true;
	}
	
	
}
void Player::fall(float n) {
	if (notonGround) {
		dest.y += 0.5;
		dest.y += 1;
		dest.y += 1.5;
		if (dest.y >= n) {
			dest.y += 0;
			notonGround = false;
		}
	}
	cout << n << endl;
}
void Player::animation(Animation animation, int now, int delay) {
	if (delay >= animation.delay) {
		last = now;
		current++;
		if (animation.frames <= current) {
			current = 0;
		}
		src.x = current * src.w;
	}
}
void Player::update() {
	const bool* keys = SDL_GetKeyboardState(NULL);
	walk = false;
	fall(350);
	Uint64 now = SDL_GetTicks();
	int del = now - last;


	/*
	if (keys[SDL_SCANCODE_W]) {
		if (dest.y >= -80) {
			dest.y -= speed;
		}
		walk = true;
	}
	if (keys[SDL_SCANCODE_S]) {
		if (dest.y <= 470) {
			dest.y += speed;
		}
		walk = true;
	}
	*/
	if (keys[SDL_SCANCODE_D]) {
		if (dest.x <= 710) {
			dest.x += speed;
		}
		walk = true;	
		flip = SDL_FLIP_NONE;
	}
	if (keys[SDL_SCANCODE_A]) {
		if (dest.x >= -60) {
			dest.x -= speed;
		}
		walk = true;
		flip = SDL_FLIP_HORIZONTAL;
	}
	if (keys[SDL_SCANCODE_SPACE]) {
		jumpa();
	}
	

	if (notonGround && walk) {
		animation(animations.jump, now, del);
	}
	else if (walk) {
		animation(animations.walk, now, del);
		
		/*
			if (del >= animations.walk.delay) {
				last = now;
				current++;
				if (animations.walk.frames <= current) {
					current = 0;
				}
				src.x = current * src.w;
			}
		*/
	}
	else if (notonGround) {
		animation(animations.jump, now, del);
	}
	
	else{
		animation(animations.idle, now, del);
		/*
		if (del >= animations.idle.delay) {
			last = now;
			current++;
			if (animations.idle.frames <= current) {
				current = 0;
			}
			src.x = current * src.w;
		}*/
	}
}
void Player::draw() {
	if (notonGround && walk) {
		SDL_RenderTextureRotated(render, texture_jump, &src, &dest, 0, NULL, flip);
	}
	else if (walk ) {
		SDL_RenderTextureRotated(render,texture_run , &src, &dest, 0, NULL, flip);
	}
	else if (notonGround) {
		SDL_RenderTextureRotated(render, texture_jump, &src, &dest, 0, NULL, flip);
	}
	
	else  {
		SDL_RenderTextureRotated(render, texture, &src, &dest, 0, NULL, flip);
	}

}
void Player::handle() {
}
Player::Player(SDL_Renderer* render, string path, string sepath, string thrpath, SDL_FRect srC,
	SDL_FRect desT) : render(render)
{
	animations.idle = { 10, 100 , 0 };
	animations.walk = { 22, 25 , 0 };
	animations.jump = { 18, 25, 0 };
	texture = IMG_LoadTexture(render, path.c_str());
	texture_run = IMG_LoadTexture(render, sepath.c_str());
	texture_jump = IMG_LoadTexture(render, thrpath.c_str());
	src = srC;
	dest = desT;
	speed = 5;
	notonGround = false;
}
Player::~Player()
{
	if (walk) {
		SDL_DestroyTexture(texture_run);
	}
	else {
		SDL_DestroyTexture(texture);
	}
}
