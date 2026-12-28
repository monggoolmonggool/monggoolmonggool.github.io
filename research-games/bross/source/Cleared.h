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

class Cleared
{
public:
	Cleared();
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
	bool me_move;
	bool me_move_done;
	bool score_move;
	bool score_draw;
	bool score_value;
	bool time_move;
	bool time_draw;
	bool time_value;
	bool next_window;
	bool enter_name;
	bool enter_name_start;
	int enter_counter = 0;
	int slash_counter = 0;

	bool go_next;

	const int done_1 = 2000;
	const int done_2 = 3000;
	const int done_3 = 1500;
	const int done_4 = 1000;
	const int done_5 = 1500;
	const int done_6 = 1000;
	const int done_7 = 1000;

	const float last_center[2] = { 20, 200 };
	const float last_size = 320;

	float me_center[2];
	float me_center_grad[2];
	float size;
	float me_size_grad;

	int me_count = 0;

	float score_center[2];
	int final_score;
	float time_center[2];
	float final_time;

	char name[3];

	clock_t start_t;
	clock_t end_t;


	Texture me;
	Texture ment;

	const char* me_1_img = "img/else/cleared/walk_1.png";
	const char* me_2_img = "img/else/cleared/walk_2.png";
	const char* ment_img = "img/else/cleared/chin_is_mine.png";
};

