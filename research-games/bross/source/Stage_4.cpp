#include "Stage_4.h"

void Stage_4::initialize() {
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

	Enemy e_temp_1(540, 0, 120, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::BYUNG, 1999);
	Enemy e_temp_2(340, 130, 100, Enemy::FACE::LEFT, Enemy::ENEMY_TYPE::YA);
	Enemy e_temp_3(700, 260, 200, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::HYEOK, 1555);
	Enemy e_temp_4(20, 260, 200, Enemy::FACE::LEFT, Enemy::ENEMY_TYPE::YA);
	Enemy e_temp_5(250, 350, 80, Enemy::FACE::LEFT, Enemy::ENEMY_TYPE::YA);
	Enemy e_temp_6(680, 440, 220, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::GEN, 1333);
	Enemy e_temp_7(40, 440, 180, Enemy::FACE::RIGHT, Enemy::ENEMY_TYPE::HYEOK, 1555);

	me.initialize();
	me.health = start_health;

	e_temp_1.initialize();
	e_temp_2.initialize();
	e_temp_3.initialize();
	e_temp_4.initialize();
	e_temp_5.initialize();
	e_temp_6.initialize();
	e_temp_7.initialize();

	e.push_back(e_temp_1);
	e.push_back(e_temp_2);
	e.push_back(e_temp_3); 
	e.push_back(e_temp_4);
	e.push_back(e_temp_5);
	e.push_back(e_temp_6);
	e.push_back(e_temp_7);

	Platform game_floor(0, 20, 0, 280, 440, 720, false, false, Platform::TYPE::WALL);
	Platform game_roof(660, 680, 0, 280, 440, 720, false, true, Platform::TYPE::WALL);
	Platform right_wall(0, 280, 700, 720, true, false, Platform::TYPE::WALL);
	Platform left_wall(0, 280, 0, 20, true, false, Platform::TYPE::WALL);

	Platform game_platform_1(260, 280, 0, 280, 440, 720, false, true, Platform::TYPE::WALL);
	Platform game_platform_2(440, 460, 0, 280, 440, 720, false, true, Platform::TYPE::WALL);
	Platform game_platform_3(260, 440, 440, 460, true, false, Platform::TYPE::WALL);
	Platform game_platform_4(440, 680, 260, 280, true, false, Platform::TYPE::WALL);
	Platform game_platform_5(130, 150, 210, 510, false, false, Platform::TYPE::PLATFORM);
	Platform game_platform_6(350, 370, 180, 360, false, false, Platform::TYPE::PLATFORM);
	Platform game_platform_7(540, 560, 360, 400, 680, 720, false, false, Platform::TYPE::PLATFORM);

	p.push_back(game_floor);
	p.push_back(game_roof);
	p.push_back(right_wall);
	p.push_back(left_wall);
	p.push_back(game_platform_1);
	p.push_back(game_platform_2);
	p.push_back(game_platform_3);
	p.push_back(game_platform_4);
	p.push_back(game_platform_5);
	p.push_back(game_platform_6);
	p.push_back(game_platform_7);

	start_t = clock();
}