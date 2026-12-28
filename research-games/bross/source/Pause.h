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

class Pause
{
public:
	Pause();
	void displayCharacters(void* font, string str, float x, float y);
	void initialize();
	void stage_idle();
	void stage_display();
	void specialKeyDownInput(int key, int x_1, int y_1);
	void keyDownInput(unsigned char key, int x_1, int y_1);
	void keyUpInput(int key, int x_1, int y_1);

	bool goback_stage;
	bool goto_main;

	clock_t start_t;
	clock_t end_t;
	
	int mal_count;
	int mi_count;

	Texture mal;
	Texture mi;
	Texture dodo;
	Texture jun;
	Texture da;

	const char* mal_1 = "img/else/pause/mal_1.png";
	const char* mal_2 = "img/else/pause/mal_2.png";
	const char* mal_3 = "img/else/pause/mal_3.png";
	const char* mi_1 = "img/else/pause/mi_1.png";
	const char* mi_2 = "img/else/pause/mi_2.png";
	const char* mi_3 = "img/else/pause/mi_3.png";
	const char* mi_4 = "img/else/pause/mi_4.png";
	const char* dodo_img = "img/else/pause/do.png";
	const char* jun_img = "img/else/pause/jun.png";
	const char* da_img = "img/else/pause/da.png";
};

