#pragma once
#include <vector>
#include <cmath>
#include "Me.h"

class Enemy
{
public:
	enum FACE { LEFT, RIGHT };
	enum ENEMY_TYPE {YA, BYUNG, GEN, HYEOK };
	Enemy(float x, float y, float r, FACE f, ENEMY_TYPE e);
	Enemy(float x, float y, float r, FACE f, ENEMY_TYPE e, int a);
	void initialize();
	void draw() const;
	void move();
	void crash(Me& m, float t);
	void bubble_crash(Me& m);
	void lasor_set(Me& m);

	Texture t;
	float center[2];
	float delta = 0;
	float range;
	float moving_speed = ENEMY_MOVING_SPEED;
	int moving_image_counter = 0;
	int moving_image;
	FACE face;
	ENEMY_TYPE enemyType;
	int attack_period;
	int during_attack;
	int last_attack;
	int attack_start;
	bool attack;
	bool can_attack;

	vector<Sphere> tear;
	bool new_tear = true;
	bool next_tear[2] = { true, true };
	Texture tornado;
	float tornado_center[2];
	bool hyeok_line_draw = false;
	bool hyeok_lasor_draw = false;
	bool lasor_setting = false;
	float me_x = 0;
	float me_y = 0;
	int hyeok_move_vertical = 0;
	float lasor_incl;
	float lasor_half_width = LASOR_WIDTH / 2;
	float inside_lasor_half_width = INSIDE_LASOR_WIDTH / 2;
	float lasor_x_1;
	float lasor_x_2;
	float lasor_y_1;
	float lasor_y_2;
	float lasor_xi_1;
	float lasor_xi_2;
	float lasor_yi_1;
	float lasor_yi_2;
	int lasor_calculate_counter = 0;

	bool bubbled = false;
	bool dead = false;
	int dead_time;
	vector<Sphere> dead_bubble;
	vector<Material> dead_material;

	const char* ya_move_1 = "img/enemy/ya/test_1.png";
	const char* ya_move_2 = "img/enemy/ya/test_2.png";
	const char* ya_move_3 = "img/enemy/ya/test_3.png";
	const char* ya_move_4 = "img/enemy/ya/test_4.png";
	const char* ya_bubbled = "img/enemy/ya/bubble.png";
	const char* byung_move_1 = "img/enemy/byung/test_1.png";
	const char* byung_move_2 = "img/enemy/byung/test_2.png";
	const char* byung_tornado_1 = "img/enemy/byung/tornado_1.png";
	const char* byung_tornado_2 = "img/enemy/byung/tornado_2.png";
	const char* byung_bubbled = "img/enemy/byung/bubble.png";
	const char* gen_move_1 = "img/enemy/gen/test_1.png";
	const char* gen_move_2 = "img/enemy/gen/test_2.png";
	const char* gen_move_3 = "img/enemy/gen/test_3.png";
	const char* gen_move_4 = "img/enemy/gen/test_4.png";
	const char* gen_tear_1 = "img/enemy/gen/tear_1.png";
	const char* gen_tear_2 = "img/enemy/gen/tear_2.png";
	const char* gen_bubbled = "img/enemy/gen/bubble.png";
	const char* hyeok = "img/enemy/hyeok/hyeok.png";
	const char* hyeok_attack = "img/enemy/hyeok/attack.png";

	vector<vector<vector<const char*>>> img;
};

