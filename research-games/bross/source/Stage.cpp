#include "Stage.h"

Stage::Stage(int h, int t, int s) {
	start_health = h;
	int timef60 = t;
	me.score = s;
}
void Stage::displayCharacters(void* font, string str, float x, float y) {
	glRasterPos2f(x, y);
	for (int i = 0; i < str.size(); i++)
		glutBitmapCharacter(font, str[i]);
}
void Stage::initialize() {
	return;
}

void Stage::stage_idle() {
	end_t = clock();

	bool cleared_test = true;
	for (auto& i : e) cleared_test = cleared_test && i.dead;
	cleared = cleared_test;
	if (cleared) {
		time_spending = false;
	}
	if (!no_die_mode) {
		if (me.health <= 0) me.dead = true;
		else me.dead = false;
	}

	if (end_t - start_t > 1000 / 60 && !me.dead) {
		bool left_movable = true;
		bool right_movable = true;
		for (auto& e : p) {
			if (e.side_check) {
				left_movable = left_movable && e.left_check(me);
				right_movable = right_movable && e.right_check(me);
			}
			if (e.head_check) {
				e.heading_check(me);
			}
			e.floor_check(me);
			e.fall_check(me);
		}
		me.left_movable = left_movable;
		me.right_movable = right_movable;
		if (bPress[0] || bPress[1]) me.move();
		me.vertical_move();
		for (auto& i : e) i.move();
		for (auto& i : e) i.crash(me, (float)clock());
		for (auto& i : e) {
			if (i.enemyType == Enemy::ENEMY_TYPE::HYEOK && i.lasor_setting) i.lasor_set(me);
		}
		if (me.grace) {
			if (clock() - me.hit_time > GRACE_PERIOD) me.grace = false;
		}
		me.bubble_move();
		me.bubble_crash();
		for (auto& i : e) i.bubble_crash(me);
		if (time_spending) timef60 += 1;
		start_t = end_t;
	}
	glutPostRedisplay();
}
void Stage::stage_display() {
	Light light(WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2, WINDOW_WIDTH / 4, GL_LIGHT0);
	light.setAmbient(0.5f, 0.5f, 0.5f, 1.0f);
	light.setDiffuse(0.7f, 0.7f, 0.7f, 1.0f);
	light.setSpecular(1.0f, 1.0f, 1.0f, 1.0f);

	glClearColor(0.02f, 0.1f, 0.03f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glDisable(GL_LIGHTING);
	glOrtho(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT, -100, 100);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glDisable(GL_DEPTH_TEST);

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

	for (auto& e : p) e.draw();
	for (auto& i : e) i.draw();
	me.draw();

	glBegin(GL_QUADS);
	glColor3f(SYSTEM_RED, SYSTEM_GREEN, SYSTEM_BLUE);
	glVertex2f(0, Y_MAX);
	glVertex2f(720, Y_MAX);
	glVertex2f(720, WINDOW_HEIGHT);
	glVertex2f(0, WINDOW_HEIGHT);
	glEnd();

	me.health_draw();

	glColor3f(1.0f, 0.0f, 0.0f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "time: ", 290, WINDOW_HEIGHT - 30);
	glColor3f(1.0f, 1.0f, 1.0f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, to_string(timef60 / 60), 360, WINDOW_HEIGHT - 30);
	glColor3f(0.0f, 1.0f, 0.0f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "score: ", 450, WINDOW_HEIGHT - 30);
	glColor3f(1.0f, 1.0f, 1.0f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, to_string(me.score), 530, WINDOW_HEIGHT - 30);
	glColor3f(1.0f, 1.0f, 0.0f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "PAUSE : P", 600, WINDOW_HEIGHT - 30);

	glDisable(GL_BLEND);
	glEnable(GL_DEPTH_TEST);
	light.draw();
	me.bubble_draw();

	glutSwapBuffers();
	glFinish();
}
void Stage::specialKeyDownInput(int key, int x_1, int y_1) {
	switch (key) {
	case GLUT_KEY_LEFT:
		bPress[0] = true;
		me.face = Me::FACE::LEFT;
		break;
	case GLUT_KEY_RIGHT:
		bPress[1] = true;
		me.face = Me::FACE::RIGHT;
		break;
	case GLUT_KEY_UP:
		if (me.verticalState == Me::VERTICAL_STATE::FLOOR) {
			me.vy = me.jumping_speed;
			me.verticalState = Me::VERTICAL_STATE::JUMP;
		}
		break;
	default:
		break;
		glutPostRedisplay();
	}
}

void Stage::keyDownInput(unsigned char key, int x_1, int y_1) {
	switch (key) {
	case 32:
		me.make_bubble();
		break;
	case 27:
		glutLeaveMainLoop();
		break;
	case 'p':
		pause_state = true;
	default:
		break;
	}
}

void Stage::keyUpInput(int key, int x_1, int y_1) {
	switch (key) {
	case GLUT_KEY_LEFT:
		bPress[0] = false;
		break;
	case GLUT_KEY_RIGHT:
		bPress[1] = false;
		break;
	default:
		break;
	}
}