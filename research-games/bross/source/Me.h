#pragma once
#include "Texture.h"
#include "constants.h"
#include "Sphere.h"
//#include "Enemy.h"
#include <vector>
#include <queue>

class Me
{
public:
	enum FACE { LEFT, RIGHT };
	enum HORIZONTAL_STATE { STOP, MOVE };
	enum VERTICAL_STATE { FLOOR, JUMP, FALL };
	Me() = default;
	Me(int h);
	void initialize();
	void draw();
	void move();
	void vertical_move();
	void health_draw() const;
	void make_bubble();
	void bubble_move();
	void bubble_draw();
	void bubble_crash();

	Texture t;
	Texture health_t;
	float center[2] = { INIT_X, INIT_Y };
	const float moving_speed = MOVING_SPEED;
	const float jumping_speed = JUMPING_SPEED;
	const float falling_speed = FALLING_SPEED;
	float vy = -2;
	const float gravity = GRAVITY;
	int moving_image = 0;
	int stop_image = 0;
	FACE face;
	HORIZONTAL_STATE horizontalState;
	VERTICAL_STATE verticalState;
	bool left_movable = true;
	bool right_movable = true;

	int health = HEALTH;
	bool grace = false;
	bool dead = false;
	float hit_time;

	int score = 0;

	vector<Sphere> bubbles;
	vector<Sphere> pop_bubble;

	vector<int> pop_time;

	const char* walk_1 = "img/me/walk_1.png";
	const char* walk_2 = "img/me/walk_2.png";
	const char* crash_1 = "img/me/crash_1.png";
	const char* crash_2 = "img/me/crash_2.png";
	const char* crash_3 = "img/me/crash_3.png";
	const char* crash_4 = "img/me/crash_4.png";
	const char* attack = "img/me/attack.png";

	const char* health_img = "img/me/health.png";
};

