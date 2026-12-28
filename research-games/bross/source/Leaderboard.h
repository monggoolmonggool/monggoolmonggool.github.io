#pragma once
#include <iostream>
#include <GL/freeglut.h>
#include <string>
#include <vector>
#include <cmath>
#include <stdlib.h>
#include <fstream>
#include <map>
#include "constants.h"
#include "Texture.h"
#include "Light.h"
#include "Sphere.h"

class Leaderboard
{
public:
	Leaderboard();
	void displayCharacters(void* font, string str, float x, float y);
	void initialize();
	void stage_idle();
	void stage_display();
	void specialKeyDownInput(int key, int x_1, int y_1);
	void keyDownInput(unsigned char key, int x_1, int y_1);
	void keyUpInput(int key, int x_1, int y_1);

	bool goto_main = false;
	bool no_die_mode = false;

	clock_t start_t;
	clock_t end_t;

	ifstream ifs;
	multimap<float, string> lea_map;
	int leader_num;

	const char* normal_txt = "text/normal_mode.txt";
	const char* no_die_txt = "text/no_die_mode.txt";
};

