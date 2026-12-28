#pragma once
#include <iostream>
#include <GL/freeglut.h>
#include <string>
#include <vector>
#include "constants.h"
#include "Texture.h"
#include "Me.h"
#include "Enemy.h"
#include "Platform.h"
#include "Light.h"
#include "Sphere.h"

class Intermission
{
public:
	Intermission();
	void displayCharacters(void* font, string str, float x, float y);
	void initialize(int t, vector<Platform> n_plat, vector<Enemy> n_enemy, int st);
	void initialize(int t, vector<Platform> p_plat, Me p_me, vector<Platform> n_plat, vector<Enemy> n_enemy, int st);
	void stage_idle();
	void stage_display();
	void specialKeyDownInput(int key, int x_1, int y_1);
	void keyDownInput(unsigned char key, int x_1, int y_1);
	void keyUpInput(int key, int x_1, int y_1);
	
	clock_t start_t;
	clock_t end_t;

	int now_stage;
	bool animation_done;
	int game_time;
	vector<Platform> p_p;
	Me p_m;
	float me_vx;
	float me_vy;
	vector<Platform> n_p;
	vector<Platform> n_p_temp;
	vector<Enemy> n_e;
	vector<Enemy> n_e_temp;
	bool p_plat_draw;
	bool stage_num_draw;
	bool pause_state = false;

	const float waiting_time = 1000;
	const float platform_time = 2500;
	const float me_time = 1500;
	const float enemy_time = 2000;
	const float stage_notice_time = 1500;

	int intermission_start;
};

