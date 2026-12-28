#include "Leaderboard.h"

Leaderboard::Leaderboard() = default;
void Leaderboard::displayCharacters(void* font, string str, float x, float y) {
	glRasterPos2f(x, y);
	for (int i = 0; i < str.size(); i++)
		glutBitmapCharacter(font, str[i]);
}
void Leaderboard::initialize() {
	goto_main = false;
	lea_map.clear();
	if (no_die_mode) ifs.open(no_die_txt);
	else ifs.open(normal_txt);
	float temp_float;
	string temp_string;
	string s;
	while (ifs >> s) {
		temp_float = stof(s);
		ifs >> temp_string;
		lea_map.insert(pair<float, string>(temp_float, temp_string));
	}
	ifs.close();
	leader_num = (lea_map.size() < 10) ? lea_map.size() : 10;
}
void Leaderboard::stage_idle() {
	end_t = clock();
	if (end_t - start_t > 1000 / 60) {

		start_t = end_t;
	}
	glutPostRedisplay();
}
void Leaderboard::stage_display() {
	glClearColor(0.7f, 0.7f, 0.3f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT, -100, 100);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	if (no_die_mode) glColor3f(0.9, 0.4, 0.4);
	else glColor3f(0.7f, 0.7f, 0.3f);
	glBegin(GL_POLYGON);
	glVertex2f(0, 0);
	glVertex2f(WINDOW_WIDTH, 0);
	glVertex2f(WINDOW_WIDTH, WINDOW_HEIGHT);
	glVertex2f(0, WINDOW_HEIGHT);
	glEnd();

	if (no_die_mode) glColor3f(0.8, 0.32, 0.32);
	else glColor3f(0.6f, 0.6f, 0.25f);
	for (int i = 0; i < 6; i++) {
		glBegin(GL_POLYGON);
		glVertex2f(500 + 150 * i, 1400 - 150 * i);
		glVertex2f(600 + 150 * i, 1300 - 150 * i);
		glVertex2f(-600 + 150 * i, 200 - 150 * i);
		glVertex2f(-500 + 150 * i, 100 - 150 * i);
		glEnd();
	}

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glColor4f(0, 0, 0, 0.7);
	glBegin(GL_POLYGON);
	glVertex2f(100 ,60);
	glVertex2f(620, 60);
	glVertex2f(620, 660);
	glVertex2f(100, 660);
	glEnd();

	if (no_die_mode) {
		glColor3f(0.8f, 0.0f, 0.0f);
		displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "<NO DIE MODE>", 270, 630);
	}
	else {
		glColor3f(0.0f, 0.6f, 0.6f);
		displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "<NORMAL MODE>", 270, 630);
	}
	glColor3f(0.5f, 0.5f, 0.5f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "LEADERBOARD", 280, 590);

	glColor3f(1.0f, 0.0f, 0.0f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "EXIT : esc", 600, WINDOW_HEIGHT - 30);
	glColor3f(0.05f, 0.05f, 0.3f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "RETURN : R", 550, 20);

	glColor3f(0.7, 0.7, 0.7);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "NAME", 220, 550);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "TIME", 350, 550);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "SCORE", 480, 550);

	for (int i = 0; i < leader_num; i++) {
		if (i == 0) glColor3f(0.6, 0.7, 0);
		else if (i == 1) glColor3f(0.6, 0.6, 0.6);
		else if (i == 2) glColor3f(0.5, 0.5, 0);
		else glColor3f(1, 1, 1);
		displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "#" + to_string(i + 1), 120, 510 - 40 * i);
	}
	int print_num = 0;
	for (auto it = lea_map.begin(); it != lea_map.end(); ++it) {
		if (print_num >= leader_num) break;
		displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, (*it).second, 227, 510 - 40 * print_num);
		displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, to_string((*it).first), 330, 510 - 40 * print_num);
		displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "6100", 493, 510 - 40 * print_num);
		print_num += 1;
	}

	glDisable(GL_BLEND);

	glutSwapBuffers();
	glFinish();
}
void Leaderboard::specialKeyDownInput(int key, int x_1, int y_1) {
	return;
}
void Leaderboard::keyDownInput(unsigned char key, int x_1, int y_1) {
	switch (key) {
	case 27:
		glutLeaveMainLoop();
		break;
	case 'r':
		goto_main = true;
		break;
	default:
		break;
	}
}
void Leaderboard::keyUpInput(int key, int x_1, int y_1) {
	return;
}