#include "Intermission.h"

Intermission::Intermission() = default;
void Intermission::initialize(int t, vector<Platform> n_plat, vector<Enemy> n_enemy, int st) {
	now_stage = st;
	game_time = t;
	p_m.health = HEALTH;
	p_m.score = 0;
	p_m.initialize();
	p_m.center[0] = 500;
	p_m.center[1] = 500;
	me_vx = (INIT_X - OBJECT_SIZE_X / 2 - p_m.center[0]) * (1000 / 60.0) / me_time;
	me_vy = (INIT_Y - OBJECT_SIZE_Y / 2 - p_m.center[1]) * (1000 / 60.0) / me_time;

	n_p = n_plat;
	n_p_temp = n_plat;
	n_e = n_enemy;
	n_e_temp = n_enemy;
	stage_num_draw = false;
	animation_done = false;
	intermission_start = clock();
	pause_state = false;

	for (auto& i : n_p) {
		i.y_1 -= Y_MAX;
		i.y_2 -= Y_MAX;
	}
	for (auto& i : n_e) {
		i.center[1] = WINDOW_HEIGHT;
	}
}
void Intermission::initialize(int t, vector<Platform> p_plat, Me p_me, vector<Platform> n_plat, vector<Enemy> n_enemy, int st) {
	now_stage = st;
	game_time = t;
	p_p = p_plat;
	p_m.initialize();
	p_m.center[0] = p_me.center[0];
	p_m.center[1] = p_me.center[1];
	p_m.health = p_me.health;
	p_m.score = p_me.score;
	me_vx = (INIT_X - OBJECT_SIZE_X / 2 - p_m.center[0]) * (1000 / 60.0) / me_time;
	me_vy = (INIT_Y - OBJECT_SIZE_Y / 2 - p_m.center[1]) * (1000 / 60.0) / me_time;

	n_p = n_plat;
	n_p_temp = n_plat;
	n_e = n_enemy;
	n_e_temp = n_enemy;
	p_plat_draw = true;
	stage_num_draw = false;
	animation_done = false;
	intermission_start = clock();

	for (auto& i : n_p) {
		i.y_1 -= Y_MAX;
		i.y_2 -= Y_MAX;
	}
	for (auto& i : n_e) {
		i.center[1] = WINDOW_HEIGHT;
	}
}
void Intermission::displayCharacters(void* font, string str, float x, float y) {
	glRasterPos2f(x, y);
	for (int i = 0; i < str.size(); i++)
		glutBitmapCharacter(font, str[i]);
}
void Intermission::stage_idle() {
	end_t = clock();
	if (end_t - start_t > 1000 / 60 && clock() - intermission_start > waiting_time) {
		if (now_stage != 1) {
			if (clock() - intermission_start <= waiting_time + platform_time) {
				for (auto& i : p_p) {
					i.y_1 += (WINDOW_HEIGHT + 5) / platform_time * (1000 / 60.0);
					i.y_2 += (WINDOW_HEIGHT + 5) / platform_time * (1000 / 60.0);
				}
				for (auto& i : n_p) {
					i.y_1 += (WINDOW_HEIGHT + 5) / platform_time * (1000 / 60.0);
					i.y_2 += (WINDOW_HEIGHT + 5) / platform_time * (1000 / 60.0);
				}
			}
			else if (clock() - intermission_start <= waiting_time + platform_time + me_time) {
				n_p = n_p_temp;
				p_plat_draw = false;
				p_m.center[0] += me_vx;
				p_m.center[1] += me_vy;
			}
			else if (clock() - intermission_start <= waiting_time + platform_time + me_time + enemy_time) {
				p_m.center[0] = INIT_X;
				p_m.center[1] = INIT_Y;
				for (int j = 0; j < n_e.size(); j++) {
					if (n_e[j].center[1] > n_e_temp[j].center[1]) n_e[j].center[1] -= (WINDOW_HEIGHT + 5) / enemy_time * (1000 / 60.0);
					else n_e[j].center[1] = n_e_temp[j].center[1];
				}
			}
			else if (clock() - intermission_start <= waiting_time + platform_time + me_time + enemy_time + stage_notice_time) stage_num_draw = true;
			else animation_done = true;
		}
		else {
			if (clock() - intermission_start <= waiting_time + platform_time) {
				for (auto& i : n_p) {
					i.y_1 += (WINDOW_HEIGHT + 5) / platform_time * (1000 / 60.0);
					i.y_2 += (WINDOW_HEIGHT + 5) / platform_time * (1000 / 60.0);
				}
			}
			else if (clock() - intermission_start <= waiting_time + platform_time + me_time) {
				n_p = n_p_temp;
				p_m.center[0] += me_vx;
				p_m.center[1] += me_vy;
			}
			else if (clock() - intermission_start <= waiting_time + platform_time + me_time + enemy_time) {
				p_m.center[0] = INIT_X;
				p_m.center[1] = INIT_Y;
				for (int j = 0; j < n_e.size(); j++) {
					if (n_e[j].center[1] > n_e_temp[j].center[1]) n_e[j].center[1] -= (WINDOW_HEIGHT + 5) / enemy_time * (1000 / 60.0);
					else n_e[j].center[1] = n_e_temp[j].center[1];
				}
			}
			else if (clock() - intermission_start <= waiting_time + platform_time + me_time + enemy_time + stage_notice_time) stage_num_draw = true;
			else animation_done = true;
		}
		start_t = end_t;
	}
	glutPostRedisplay();
}
void Intermission::stage_display() {
	glClearColor(0.02f, 0.1f, 0.03f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT, -100, 100);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	glDisable(GL_LIGHTING);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glColor3f(0.3, 0.15, 0.08);
	glBegin(GL_POLYGON);
	glVertex2f(0, 0);
	glVertex2f(720, 0);
	glVertex2f(720, 20);
	glVertex2f(0, 20);
	glEnd();

	glColor3f(0.2, 0.1, 0.05);
	glBegin(GL_POLYGON);
	glVertex2f(500, 20);
	glVertex2f(550, 20);
	glVertex2f(550, 220);
	glVertex2f(500, 220);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex2f(570, 20);
	glVertex2f(610, 20);
	glVertex2f(630, 170);
	glVertex2f(590, 170);
	glEnd();

	glColor3f(0, 0.16, 0);
	glBegin(GL_POLYGON);
	glVertex2f(450, 100);
	glVertex2f(525, 250);
	glVertex2f(600, 100);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex2f(475, 200);
	glVertex2f(525, 350);
	glVertex2f(575, 200);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex2f(540, 100);
	glVertex2f(615, 200);
	glVertex2f(650, 80);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex2f(570, 170);
	glVertex2f(620, 250);
	glVertex2f(650, 150);
	glEnd();

	glColor3f(0, 0.24, 0);
	glBegin(GL_POLYGON);
	glVertex2f(535, 20);
	glVertex2f(545, 20);
	glVertex2f(540, 35);
	glVertex2f(530, 35);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex2f(530, 35);
	glVertex2f(520, 70);
	glVertex2f(540, 35);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex2f(540, 20);
	glVertex2f(550, 20);
	glVertex2f(550, 50);
	glVertex2f(540, 50);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex2f(540, 50);
	glVertex2f(560, 80);
	glVertex2f(550, 50);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex2f(550, 20);
	glVertex2f(560, 40);
	glVertex2f(570, 40);
	glVertex2f(560, 20);
	glEnd();
	glBegin(GL_POLYGON);
	glVertex2f(560, 40);
	glVertex2f(600, 60);
	glVertex2f(570, 40);
	glEnd();

	if(p_plat_draw) for (auto& i : p_p) i.draw();
	for (auto& i : n_p) i.draw();
	for (auto& i : n_e) i.draw();
	p_m.draw();

	glBegin(GL_QUADS);
	glColor3f(SYSTEM_RED, SYSTEM_GREEN, SYSTEM_BLUE);
	glVertex2f(0, Y_MAX);
	glVertex2f(720, Y_MAX);
	glVertex2f(720, WINDOW_HEIGHT);
	glVertex2f(0, WINDOW_HEIGHT);
	glEnd();
	p_m.health_draw();
	glColor3f(1.0f, 0.0f, 0.0f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "time: ", 290, WINDOW_HEIGHT - 30);
	glColor3f(1.0f, 1.0f, 1.0f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, to_string(game_time / 60), 360, WINDOW_HEIGHT - 30);
	glColor3f(0.0f, 1.0f, 0.0f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "score: ", 450, WINDOW_HEIGHT - 30);
	glColor3f(1.0f, 1.0f, 1.0f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, to_string(p_m.score), 530, WINDOW_HEIGHT - 30);
	glColor3f(1.0f, 1.0f, 0.0f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "EXIT : esc", 600, WINDOW_HEIGHT - 30);

	if (stage_num_draw) {
		glBegin(GL_QUADS);
		glColor4f(0.2, 0.2, 0, 0.7);
		glVertex2f(300, 340);
		glVertex2f(420, 340);
		glVertex2f(420, 380);
		glVertex2f(300, 380);
		glEnd();
		glColor3f(0.9, 0.9, 0.9);
		displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "Stage:  ", 315, 352);
		displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, to_string(now_stage), 395, 352);
	}

	glDisable(GL_BLEND);

	glutSwapBuffers();
	glFinish();
}
void Intermission::specialKeyDownInput(int key, int x_1, int y_1) {
	return;
}
void Intermission::keyDownInput(unsigned char key, int x_1, int y_1) {
	switch (key) {
	case 27:
		glutLeaveMainLoop();
		break;
	default:
		break;
	}
}
void Intermission::keyUpInput(int key, int x_1, int y_1) {
	return;
}
