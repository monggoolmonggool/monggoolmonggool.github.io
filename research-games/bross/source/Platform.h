#pragma once
#include <vector>
#include "Me.h"

class Platform
{
public:
	enum TYPE {PLATFORM, WALL};
	Platform() = default;
	Platform(float y1, float y2, float x11, float x12, bool side, bool head, TYPE t);
	Platform(float y1, float y2, float x11, float x12, float x21, float x22, bool side, bool head, TYPE t);
	Platform(float y1, float y2, float x11, float x12, float x21, float x22, float x31, float x32, bool side, bool head, TYPE t);

	void draw() const;
	bool left_check(Me& m);
	bool right_check(Me& m);
	void floor_check(Me& m);
	void fall_check(Me& m);
	void heading_check(Me& m);

	TYPE type;
	float y_1;
	float y_2;
	vector<vector<float>> x;
	bool side_check;
	bool head_check;
};

