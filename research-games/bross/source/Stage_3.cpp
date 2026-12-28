#include "Stage_3.h"

void Stage_3::initialize() {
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

	Enemy e_temp_1(520, 0, 100, Enemy::FACE::LEFT, Enemy::ENEMY_TYPE::YA);
	Enemy e_temp_2(140, 110, 100, Enemy::FACE::LEFT, Enemy::ENEMY_TYPE::BYUNG, 999);
	Enemy e_temp_3(520, 110, 100, Enemy::FACE::LEFT, Enemy::ENEMY_TYPE::BYUNG, 1444);
	Enemy e_temp_4(340, 220, 100, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::GEN, 1555);
	Enemy e_temp_5(140, 330, 100, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::BYUNG, 999);
	Enemy e_temp_6(520, 330, 100, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::BYUNG, 1444);
	Enemy e_temp_7(340, 440, 100, Enemy::FACE::LEFT, Enemy::ENEMY_TYPE::YA);
	Enemy e_temp_8(140, 550, 80, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::GEN, 1222);
	Enemy e_temp_9(520, 550, 80, Enemy::FACE::LEFT, Enemy::ENEMY_TYPE::GEN, 1111);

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

	Platform game_floor(0, 20, 0, 280, 440, 720, false, false, Platform::TYPE::WALL);
	Platform game_roof(660, 680, 0, 280, 440, 720, false, true, Platform::TYPE::WALL);
	Platform right_wall(0, 680, 700, 720, true, false, Platform::TYPE::WALL);
	Platform left_wall(0, 680, 0, 20, true, false, Platform::TYPE::WALL);

	Platform game_platform_1(110, 130, 72, 288, 432, 648, false, false, Platform::TYPE::PLATFORM);
	Platform game_platform_2(220, 240, 216, 512, false, false, Platform::TYPE::PLATFORM);
	Platform game_platform_3(330, 350, 20, 280, 440, 700, false, true, Platform::TYPE::WALL);
	Platform game_platform_4(440, 460, 216, 512, false, false, Platform::TYPE::PLATFORM);
	Platform game_platform_5(550, 570, 72, 288, 440, 648, false, false, Platform::TYPE::PLATFORM);

	p.push_back(game_floor);
	p.push_back(game_roof);
	p.push_back(right_wall);
	p.push_back(left_wall);
	p.push_back(game_platform_1);
	p.push_back(game_platform_2);
	p.push_back(game_platform_3);
	p.push_back(game_platform_4);
	p.push_back(game_platform_5);

	start_t = clock();
}