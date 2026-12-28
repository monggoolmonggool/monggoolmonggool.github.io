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

class HowToPlay
{
public:
	HowToPlay();
	void displayCharacters(void* font, string str, float x, float y);
	void initialize();
	void stage_idle();
	void stage_display();
	void specialKeyDownInput(int key, int x_1, int y_1);
	void keyDownInput(unsigned char key, int x_1, int y_1);
	void keyUpInput(int key, int x_1, int y_1);

	bool goto_main = false;
	clock_t start_t;
	clock_t end_t;
	Texture ya;
	Texture na;
	Texture how_to_play;
	Texture ment;
	Texture bike;
	Texture gen;
	Texture brahms;
	Texture kid;

	float na_rotate = 0;
	bool na_cycle = true;
	bool gen_reverse = true;
	int gen_reverse_period = 0;
	bool no_die_mode = false;

	const char* ya_img = "img/else/help/ya.png";
	const char* na_img = "img/else/help/na.png";
	const char* how_to_play_img = "img/else/help/how_to_play.png";
	const char* ment_img = "img/else/help/ment.png";
	const char* bike_img = "img/else/help/bike.png";
	const char* gen_img = "img/else/help/gen.png";
	const char* brahms_img = "img/else/help/brahms.png";
	const char* kid_img = "img/else/help/kid.png";
};

