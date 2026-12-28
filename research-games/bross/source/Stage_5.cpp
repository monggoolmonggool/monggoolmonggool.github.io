#include "Stage_5.h"

void Stage_5::initialize() {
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

	Enemy e_temp_1(210, 100, 100, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::YA);
	Enemy e_temp_2(700, 200, 40, Enemy::FACE::LEFT, Enemy::ENEMY_TYPE::BYUNG, 3222);
	Enemy e_temp_3(660, 200, 60, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::BYUNG, 2888);
	Enemy e_temp_4(280, 200, 100, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::GEN, 3111);
	Enemy e_temp_5(400, 200, 90, Enemy::FACE::LEFT, Enemy::ENEMY_TYPE::YA);
	Enemy e_temp_6(590, 0, 40, Enemy::FACE::LEFT, Enemy::ENEMY_TYPE::HYEOK, 2999);
	Enemy e_temp_7(20, 300, 15, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::YA);
	Enemy e_temp_10(210, 460, 65, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::YA);
	Enemy e_temp_12(630, 300, 20, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::GEN, 2666);
	Enemy e_temp_13(630, 460, 20, Enemy::FACE::LEFT, Enemy::ENEMY_TYPE::YA);
	Enemy e_temp_14(450, 380, 30, Enemy::FACE::LEFT, Enemy::ENEMY_TYPE::HYEOK, 2999);
	Enemy e_temp_15(200, 560, 80, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::HYEOK, 2999);
	Enemy e_temp_16(460, 560, 80, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::HYEOK, 2999);

	me.initialize();
	me.health = start_health;

	e_temp_1.initialize();
	e_temp_2.initialize();
	e_temp_3.initialize();
	e_temp_4.initialize();
	e_temp_5.initialize();
	e_temp_6.initialize();
	e_temp_7.initialize();
	e_temp_10.initialize();
	e_temp_12.initialize();
	e_temp_13.initialize();
	e_temp_14.initialize();
	e_temp_15.initialize();
	e_temp_16.initialize();

	e.push_back(e_temp_1);
	e.push_back(e_temp_2);
	e.push_back(e_temp_3);
	e.push_back(e_temp_4);
	e.push_back(e_temp_5);
	e.push_back(e_temp_6);
	e.push_back(e_temp_7);
	e.push_back(e_temp_10);
	e.push_back(e_temp_12);
	e.push_back(e_temp_13);
	e.push_back(e_temp_14);
	e.push_back(e_temp_15);
	e.push_back(e_temp_16);

	Platform game_floor(0, 20, 0, 280, 440, 720, false, false, Platform::TYPE::WALL);
	Platform game_roof(660, 680, 0, 280, 440, 720, false, true, Platform::TYPE::WALL);
	Platform right_wall_1(0, 220, 700, 720, true, false, Platform::TYPE::WALL);
	Platform right_wall_2(300, 680, 700, 720, true, false, Platform::TYPE::WALL);
	Platform left_wall_1(0, 220, 0, 20, true, false, Platform::TYPE::WALL);
	Platform left_wall_2(300, 680, 0, 20, true, false, Platform::TYPE::WALL);

	Platform game_platform_1(200, 220, 0, 60, 180, 540, 620, 720, false, false, Platform::TYPE::PLATFORM);
	Platform game_platform_2(0, 200, 520, 540, true, false, Platform::TYPE::WALL);
	Platform game_platform_3(100, 120, 100, 360, 600, 640, false, false, Platform::TYPE::PLATFORM);
	Platform game_platform_4(300, 460, 140, 160, true, true, Platform::TYPE::WALL);
	Platform game_platform_5(300, 320, 0, 60, 140, 320, 620, 720, false, false, Platform::TYPE::PLATFORM);
	Platform game_platform_6(380, 400, 140, 320, 420, 540, false, false, Platform::TYPE::PLATFORM);
	Platform game_platform_7(460, 480, 0, 60, 140, 320, 620, 720, false, false, Platform::TYPE::PLATFORM);
	Platform game_platform_8(300, 500, 520, 540, true, true, Platform::TYPE::WALL);
	Platform game_platform_9(560, 580, 140, 320, 400, 580, false, true, Platform::TYPE::WALL);

	p.push_back(game_floor);
	p.push_back(game_roof);
	p.push_back(right_wall_1);
	p.push_back(right_wall_2);
	p.push_back(left_wall_1);
	p.push_back(left_wall_2);

	p.push_back(game_platform_1);
	p.push_back(game_platform_2);
	p.push_back(game_platform_3);
	p.push_back(game_platform_4);
	p.push_back(game_platform_5);
	p.push_back(game_platform_6);
	p.push_back(game_platform_7);
	p.push_back(game_platform_8);
	p.push_back(game_platform_9);

	start_t = clock();
}