#include "Stage_1.h"

void Stage_1::initialize() {
	bPress[0] = false;
	bPress[1] = false;
	
	me.center[0] = INIT_X;
	me.center[1] = INIT_Y;
	me.vy = 0;
	me.moving_image = 0;
	me.stop_image = 0;
	me.face = Me::FACE::LEFT;
	me.horizontalState = Me::HORIZONTAL_STATE::STOP;
	me.verticalState = Me::VERTICAL_STATE::FLOOR;
	me.initialize();
	me.left_movable = true;
	me.right_movable = true;
	me.grace = false;
	me.dead = false;
	me.health = HEALTH;

	bool time_spending = true;
	bool cleared = false;
	e.clear();
	p.clear();
	me.bubbles.clear();

	Enemy e_temp_1(320, 150, 160, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::YA);
	Enemy e_temp_2(320, 300, 160, Enemy::FACE::LEFT, Enemy::ENEMY_TYPE::YA);
	Enemy e_temp_3(320, 450, 160, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::YA);

	me.initialize();
	me.health = start_health;

	e_temp_1.initialize();
	e_temp_2.initialize();
	e_temp_3.initialize();

	e.push_back(e_temp_1);
	e.push_back(e_temp_2);
	e.push_back(e_temp_3);

	Platform game_floor(0, 20, 0, 720, false, false, Platform::TYPE::WALL);
	Platform game_roof(660, 680, 0, 720, false, true, Platform::TYPE::WALL);
	Platform right_wall(0, 680, 700, 720, true, false, Platform::TYPE::WALL);
	Platform left_wall(0, 680, 0, 20, true, false, Platform::TYPE::WALL);

	Platform game_platform_1(150, 170, 20, 60, 180, 540, 660, 700, false, false, Platform::TYPE::PLATFORM);
	Platform game_platform_2(300, 320, 20, 60, 180, 540, 660, 700, false, false, Platform::TYPE::PLATFORM);
	Platform game_platform_3(450, 470, 20, 60, 180, 540, 660, 700, false, false, Platform::TYPE::PLATFORM);

	p.push_back(game_floor);
	p.push_back(game_roof);
	p.push_back(right_wall);
	p.push_back(left_wall);
	p.push_back(game_platform_1);
	p.push_back(game_platform_2);
	p.push_back(game_platform_3);

	start_t = clock();
}