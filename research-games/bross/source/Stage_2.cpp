#include "Stage_2.h"

void Stage_2::initialize() {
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

	Enemy e_temp_1(40, 120, 30, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::YA);
	Enemy e_temp_2(40, 280, 30, Enemy::FACE::LEFT, Enemy::ENEMY_TYPE::YA);
	Enemy e_temp_3(140, 430, 30, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::YA);
	Enemy e_temp_4(620, 120, 30, Enemy::FACE::LEFT, Enemy::ENEMY_TYPE::YA);
	Enemy e_temp_5(620, 280, 30, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::YA);
	Enemy e_temp_6(520, 430, 30, Enemy::FACE::LEFT, Enemy::ENEMY_TYPE::YA);
	Enemy e_temp_7(320, 150, 130, Enemy::FACE::LEFT, Enemy::ENEMY_TYPE::BYUNG, 999);
	Enemy e_temp_8(320, 300, 40, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::BYUNG, 1222);
	Enemy e_temp_9(360, 0, 200, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::BYUNG, 2999);

	me.initialize();
	me.health = start_health;

	e_temp_1.initialize();
	e_temp_2.initialize();
	e_temp_3.initialize();
	e_temp_4.initialize();
	e_temp_5.initialize();
	e_temp_6.initialize();
	e_temp_7.initialize();
	e_temp_8.initialize();
	e_temp_9.initialize();

	e.push_back(e_temp_1);
	e.push_back(e_temp_2);
	e.push_back(e_temp_3);
	e.push_back(e_temp_4);
	e.push_back(e_temp_5);
	e.push_back(e_temp_6);
	e.push_back(e_temp_7);
	e.push_back(e_temp_8);
	e.push_back(e_temp_9);

	Platform game_floor(0, 20, 0, 720, false, false, Platform::TYPE::WALL);
	Platform game_roof(660, 680, 0, 720, false, true, Platform::TYPE::WALL);
	Platform right_wall(0, 680, 700, 720, true, false, Platform::TYPE::WALL);
	Platform left_wall(0, 680, 0, 20, true, false, Platform::TYPE::WALL);

	Platform game_wall_1(150, 170, 200, 520, false, true, Platform::TYPE::WALL);
	Platform game_wall_2(150, 450, 200, 220, true, false, Platform::TYPE::WALL);
	Platform game_wall_3(150, 450, 500, 520, true, false, Platform::TYPE::WALL);

	Platform game_platform_1(120, 140, 20, 120, 600, 700, false, false, Platform::TYPE::PLATFORM);
	Platform game_platform_2(280, 300, 20, 120, 600, 700, false, false, Platform::TYPE::PLATFORM);
	Platform game_platform_3(430, 450, 120, 220, 500, 600, false, false, Platform::TYPE::PLATFORM);
	Platform game_platform_4(300, 320, 300, 420, false, false, Platform::TYPE::PLATFORM);

	p.push_back(game_floor);
	p.push_back(game_roof);
	p.push_back(right_wall);
	p.push_back(left_wall);
	p.push_back(game_wall_1);
	p.push_back(game_wall_2);
	p.push_back(game_wall_3);
	p.push_back(game_platform_1);
	p.push_back(game_platform_2);
	p.push_back(game_platform_3);
	p.push_back(game_platform_4);

	start_t = clock();
}