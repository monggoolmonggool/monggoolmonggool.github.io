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

class Intro
{
public:
	Intro();
	void displayCharacters(void* font, string str, float x, float y);
	void initialize();
	void stage_idle();
	void stage_display();
	void specialKeyDownInput(int key, int x_1, int y_1);
	void keyDownInput(unsigned char key, int x_1, int y_1);
	void keyUpInput(int key, int x_1, int y_1);

	bool goto_stage;
	bool goto_main;
	bool int_goto_fade = false;
	int int_fade_time;
	const int int_fade_long = 2000;
	bool out_goto_fade = false;
	int out_fade_time;
	const int out_fade_long = 1000;
	bool no_die_mode = false;

	clock_t start_t;
	clock_t end_t;

	Texture ment;
	Texture turk;
	Texture siu;

	int rotate = 0;

	const char* ment_img = "img/else/intro/ment.png";
	const char* turk_img = "img/else/intro/turk.png";
	const char* siu_img = "img/else/intro/siu.png";
};

