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

class Restart
{
public:
	Restart();
	void displayCharacters(void* font, string str, float x, float y);
	void initialize();
	void stage_idle();
	void stage_display();
	void specialKeyDownInput(int key, int x_1, int y_1);
	void keyDownInput(unsigned char key, int x_1, int y_1);
	void keyUpInput(int key, int x_1, int y_1);

	bool goto_main = false;
	bool restart = false;

	int rotate;

	clock_t start_t;
	clock_t end_t;

	Texture theif;
	Texture ment;
	Texture beer_man;
	Texture think;
	Texture bike;
	Texture princess;

	const char* theif_img = "img/else/restart/theif.png";
	const char* ment_img = "img/else/restart/ment.png";
	const char* beer_man_img = "img/else/restart/beer_man.png";
	const char* think_img = "img/else/restart/think.png";
	const char* bike_img = "img/else/restart/bike.png";
	const char* princess_img = "img/else/restart/princess.png";
};

