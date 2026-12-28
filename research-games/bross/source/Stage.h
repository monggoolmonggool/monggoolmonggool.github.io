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

class Stage
{
public:
	Stage() = default;
	Stage(int h, int t, int s);

	void displayCharacters(void* font, string str, float x, float y);
	void initialize();
	void stage_idle();
	void stage_display();
	void specialKeyDownInput(int key, int x_1, int y_1);
	void keyDownInput(unsigned char key, int x_1, int y_1);
	void keyUpInput(int key, int x_1, int y_1);

	bool bPress[2] = { false, false };
	Me me;
	int start_health;
	vector<Enemy> e;
	vector<Platform> p;
	Texture h;
	int timef60 = 0;
	bool time_spending = true;
	clock_t start_t;
	clock_t end_t;
	bool cleared = false;
	bool no_die_mode = false;
	bool pause_state = false;
};