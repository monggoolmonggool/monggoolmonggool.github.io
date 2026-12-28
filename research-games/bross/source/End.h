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

class End
{
public:
	End();
	void displayCharacters(void* font, string str, float x, float y);
	void initialize();
	void stage_idle();
	void stage_display();
	void specialKeyDownInput(int key, int x_1, int y_1);
	void keyDownInput(unsigned char key, int x_1, int y_1);
	void keyUpInput(int key, int x_1, int y_1);

	bool no_die_mode;

	int start_time;
	bool fade_in;
	bool goto_main;

	const int done_1 = 2000;

	clock_t start_t;
	clock_t end_t;

	ifstream ifs;
	ofstream ofs;
	multimap<float, string> lea_map;
	int leader_num;
	string new_name;
	float new_time;

	const char* normal_txt = "text/normal_mode.txt";
	const char* no_die_txt = "text/no_die_mode.txt";
};

