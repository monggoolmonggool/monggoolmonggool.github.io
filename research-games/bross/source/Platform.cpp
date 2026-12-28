#include "Platform.h"

Platform::Platform(float y1, float y2, float x11, float x12, bool side, bool head, TYPE t) {
	y_1 = y1;
	y_2 = y2;
	vector<float> temp;
	temp.push_back(x11);
	temp.push_back(x12);
	x.push_back(temp);
	side_check = side;
	head_check = head;
	type = t;
}
Platform::Platform(float y1, float y2, float x11, float x12, float x21, float x22, bool side, bool head, TYPE t) {
	y_1 = y1;
	y_2 = y2;
	vector<float> temp_1;
	temp_1.push_back(x11);
	temp_1.push_back(x12);
	vector<float> temp_2;
	temp_2.push_back(x21);
	temp_2.push_back(x22);
	x.push_back(temp_1);
	x.push_back(temp_2);
	side_check = side;
	head_check = head;
	type = t;
}
Platform::Platform(float y1, float y2, float x11, float x12, float x21, float x22, float x31, float x32, bool side, bool head, TYPE t) {
	y_1 = y1;
	y_2 = y2;
	vector<float> temp_1;
	temp_1.push_back(x11);
	temp_1.push_back(x12);
	vector<float> temp_2;
	temp_2.push_back(x21);
	temp_2.push_back(x22);
	vector<float> temp_3;
	temp_3.push_back(x31);
	temp_3.push_back(x32);
	x.push_back(temp_1);
	x.push_back(temp_2);
	x.push_back(temp_3);
	side_check = side;
	head_check = head;
	type = t;
}


void Platform::draw() const {
	glBegin(GL_QUADS);
	if (type == PLATFORM) glColor3f(0.4, 0.2, 0);
	else if (type == WALL) glColor3f(0.3, 0.3, 0.3);
	for (auto& i : x) {
		glVertex2f(i[0], y_1);
		glVertex2f(i[1], y_1);
		glVertex2f(i[1], y_2);
		glVertex2f(i[0], y_2);
	}
	glEnd();
	if (type == WALL) {
		if (19.5 < y_2 - y_1 && y_2 - y_1 < 20.5) {
			for (auto& i : x) {
				for (int j = 1; j < (i[1] - i[0]) / 19; j++) {
					glColor3f(0, 0, 0);
					glBegin(GL_QUADS);
					glVertex2f(i[0] + j * 20 - 1, y_1);
					glVertex2f(i[0] + j * 20 + 1, y_1);
					glVertex2f(i[0] + j * 20 + 1, y_2);
					glVertex2f(i[0] + j * 20 - 1, y_2);
					glEnd();
					glBegin(GL_LINE_STRIP);
					glVertex2f(i[0] + j * 20 - 20.0 / 3, y_2 - 20.0 / 3);
					glVertex2f(i[0] + j * 20, y_2 - 20.0 / 3);
					glEnd();
					glBegin(GL_LINE_STRIP);
					glVertex2f(i[0] + j * 20 - 20.0 / 1.5, y_1);
					glVertex2f(i[0] + j * 20 - 20.0 / 6, y_2);
					glEnd();
					glBegin(GL_LINE_STRIP);
					glVertex2f(i[0] + j * 20 - 20.0 / 1.5, y_1);
					glVertex2f(i[0] + j * 20 - 20, y_1 + 20.0 / 3);
					glEnd();

				}
			}
		}
		else {
			for (int j = 1; j < (y_2 - y_1) / 19.9; j++) {
				glColor3f(0, 0, 0);
				glBegin(GL_QUADS);
				glVertex2f(x[0][0], y_1 + j * 20 - 1);
				glVertex2f(x[0][0], y_1 + j * 20 + 1);
				glVertex2f(x[0][1], y_1 + j * 20 + 1);
				glVertex2f(x[0][1], y_1 + j * 20 - 1);
				glEnd();
				glBegin(GL_LINE_STRIP);
				glVertex2f(x[0][1] - 20.0 / 3, y_1 + j * 20 - 20.0 / 3);
				glVertex2f(x[0][1], y_1 + j * 20 - 20.0 / 3);
				glEnd();
				glBegin(GL_LINE_STRIP);
				glVertex2f(x[0][1] - 20.0 / 1.5, y_1 + j * 20 - 20);
				glVertex2f(x[0][1] - 20.0 / 6, y_1 + j * 20);
				glEnd();
				glBegin(GL_LINE_STRIP);
				glVertex2f(x[0][1] - 20.0 / 1.5, y_1 + j * 20 - 20);
				glVertex2f(x[0][1] - 20, y_1 + j * 20 - 20.0 / 3);
				glEnd();
			}
		}
	}
	else {
		for (auto& i : x) {
			for (int j = 0; j < (i[1] - i[0]) / 21; j++) {
				glColor3f(0, 1, 0);
				glBegin(GL_POLYGON);
				glVertex2f(i[0] + 20 * j, y_2);
				if(j % 2 == 0) glVertex2f(i[0] + 20 * j + 10.0, y_2 - 20.0 / 2.5);
				else glVertex2f(i[0] + 20 * j + 10.0, y_2 - 20.0 / 4);
				glVertex2f(i[0] + 20 * j + 20.0, y_2);
				glEnd();
				if (j % 2 == 0) {
					glColor3f(0.6, 0.4, 0.2);
					glBegin(GL_POLYGON);
					glVertex2f(i[0] + 20 * j, y_1 + 1);
					glVertex2f(i[0] + 20 * j + 20, y_1 + 7);
					glVertex2f(i[0] + 20 * j + 20, y_1 + 15);
					glVertex2f(i[0] + 20 * j, y_1 + 9);
					glEnd();
					glColor3f(0, 0, 0);
					glBegin(GL_LINE_STRIP);
					glVertex2f(i[0] + 20 * j, y_1 + 1);
					glVertex2f(i[0] + 20 * j + 20, y_1 + 7);
					glEnd();
					glBegin(GL_LINE_STRIP);
					glVertex2f(i[0] + 20 * j + 20, y_1 + 15);
					glVertex2f(i[0] + 20 * j, y_1 + 9);
					glEnd();
				}
				else {
					glColor3f(0.5, 0.4, 0.2);
					glBegin(GL_POLYGON);
					glVertex2f(i[0] + 20 * j + 20, y_1 + 1);
					glVertex2f(i[0] + 20 * j, y_1 + 7);
					glVertex2f(i[0] + 20 * j, y_1 + 15);
					glVertex2f(i[0] + 20 * j + 20, y_1 + 9);
					glEnd();
					glColor3f(0, 0, 0);
					glBegin(GL_LINE_STRIP);
					glVertex2f(i[0] + 20 * j + 20, y_1 + 1);
					glVertex2f(i[0] + 20 * j, y_1 + 7);
					glEnd();
					glBegin(GL_LINE_STRIP);
					glVertex2f(i[0] + 20 * j, y_1 + 15);
					glVertex2f(i[0] + 20 * j + 20, y_1 + 9);
					glEnd();
				}
			}
		}
	}
}
bool Platform::left_check(Me& m) {
	if ((x[0][1] >= m.center[0] - OBJECT_SIZE_X / 2 && x[0][0] < m.center[0] - OBJECT_SIZE_X / 2) && (y_1 - OBJECT_SIZE_Y / 2 < m.center[1] && m.center[1] < y_2 + OBJECT_SIZE_Y / 2)) {
		m.center[0] = x[0][1] + OBJECT_SIZE_X / 2;
		return false;
	}
	else return true;
}
bool Platform::right_check(Me& m) {
	if ((x[0][0] <= m.center[0] + OBJECT_SIZE_X / 2 && x[0][1] > m.center[0] + OBJECT_SIZE_X / 2) && (y_1 - OBJECT_SIZE_Y / 2 < m.center[1] && m.center[1] < y_2 + OBJECT_SIZE_Y / 2)) {
		m.center[0] = x[0][0] - OBJECT_SIZE_X / 2;
		return false;
	}
	else return true;
}
void Platform::floor_check(Me& m) {
	if (m.verticalState != Me::VERTICAL_STATE::FLOOR && ((y_2 >= m.center[1] - OBJECT_SIZE_Y / 2 && y_1 < m.center[1] - OBJECT_SIZE_Y / 2) && m.vy <= 0)) {
		bool on_floor = false;
		for (auto& i : x) {
			if (i[0] - OBJECT_SIZE_X / 2 < m.center[0] && m.center[0] < i[1] + OBJECT_SIZE_X / 2) on_floor = true;
		}
		if (on_floor) {
			m.vy = 0;
			m.verticalState = Me::VERTICAL_STATE::FLOOR;
			m.center[1] = y_2 + OBJECT_SIZE_Y / 2;
		}
	}
	else return;
}
void Platform::fall_check(Me& m) {
	if (m.verticalState == Me::VERTICAL_STATE::FLOOR && m.center[1] - OBJECT_SIZE_Y / 2 == y_2) {
		bool can_fall = true;
		for (auto& i : x) {
			if (i[0] - OBJECT_SIZE_X / 2 < m.center[0] && m.center[0] < i[1] + OBJECT_SIZE_X / 2) can_fall = false;
		}
		if (can_fall) {
			m.vy = m.falling_speed;
			m.verticalState = Me::VERTICAL_STATE::FALL;
		}
	}
	else return;
}
void Platform::heading_check(Me& m) {
	if (m.verticalState == Me::VERTICAL_STATE::JUMP) {
		bool heading = false;
		for (auto& i : x) {
			if ((i[0] - OBJECT_SIZE_X / 2 < m.center[0] && m.center[0] < i[1] + OBJECT_SIZE_X / 2) && (m.center[1] + OBJECT_SIZE_Y / 2 >= y_1) && m.center[1] + OBJECT_SIZE_Y / 2 < y_2 && m.center[1] - OBJECT_SIZE_Y / 2 < y_1) heading = true;
		}
		if (heading) {
			m.vy = HEADING_SPEED;
			m.center[1] = y_1 - OBJECT_SIZE_Y / 2;
		}
	}
}