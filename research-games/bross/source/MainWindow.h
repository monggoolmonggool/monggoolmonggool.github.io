#pragma once
#include <iostream>
#include <GL/freeglut.h>
#include <string>
#include <vector>
#include <cmath>
#include <stdlib.h>
#include "constants.h"
#include "Texture.h"
#include "Light.h"
#include "Sphere.h"

class MainWindow
{
public:
	MainWindow() = default;

	void displayCharacters(void* font, string str, float x, float y);
	void initialize();
	void stage_idle();
	void stage_display();
	void specialKeyDownInput(int key, int x_1, int y_1);
	void keyDownInput(unsigned char key, int x_1, int y_1);
	void keyUpInput(int key, int x_1, int y_1);

	clock_t start_t;
	clock_t end_t;
	bool goto_stage = false;
	bool goto_help = false;
	bool goto_leaderboard = false;
	bool goto_fade = false;
	bool no_die_mode = false;
	int fade_time;
	const int fade_long = 1000;
	Texture intro;
	Texture me_1;
	Texture me_2;
	Texture ment;
	float intro_size[4];
	float sin_count = 0;
	float button_theta = 0;
	float rotate_theta = 0;
	int rotate_direction = 1;
	int bubble_timer;
	float bubble_color[3];
	float bubble_radius;
	float bubble_x;

	vector<Sphere> bubbles;
	Material mtl;

	const char* intro_img = "img/else/main/intro.png";
	const char* me_img = "img/else/main/me.png";
	const char* me_no_die_img = "img/else/main/me_no_die.png";
	const char* never_die_img = "img/else/main/never_die.png";
};

