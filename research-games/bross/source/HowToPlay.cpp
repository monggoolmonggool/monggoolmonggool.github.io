#include "HowToPlay.h"

HowToPlay::HowToPlay() = default;
void HowToPlay::displayCharacters(void* font, string str, float x, float y) {
	glRasterPos2f(x, y);
	for (int i = 0; i < str.size(); i++)
		glutBitmapCharacter(font, str[i]);
}
void HowToPlay::initialize() {
	goto_main = false;
	/*ya.initializeTexture(ya_img);*/
	/*na.initializeTexture(na_img);*/
	how_to_play.initializeTexture(how_to_play_img);
	ment.initializeTexture(ment_img);
	bike.initializeTexture(bike_img);
	/*gen.initializeTexture(gen_img);*/
	brahms.initializeTexture(brahms_img);
	/*kid.initializeTexture(kid_img);*/
}
void HowToPlay::stage_idle() {
	end_t = clock();
	if (end_t - start_t > 1000 / 60) {
		if (na_cycle) na_rotate += 1.5;
		else na_rotate -= 1.5;
		if (na_rotate > 15) na_cycle = false;
		else if (na_rotate < -15) na_cycle = true;

		gen_reverse_period += 1;
		if(gen_reverse_period % 10 == 0) gen_reverse = !gen_reverse;

		start_t = end_t;
	}
	glutPostRedisplay();
}
void HowToPlay::stage_display() {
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

	ya.draw_texture(450 + 300 * sin(clock() / 1000.0), 450 - 300 * sin(clock() / 1000.0), 100, 100);

	glPushMatrix();
	glTranslatef(WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2, 0);
	glRotatef(na_rotate + 30, 0, 0, 1);
	glTranslatef(-WINDOW_WIDTH / 2, -WINDOW_HEIGHT / 2, 0);
	na.draw_texture(100, -50, 300, 300);
	glPopMatrix();

	bike.draw_texture(360 + 200 * cos(clock() / 1000.0), 350 + 200 * sin(clock() / 1000.0), 200, 150);
	if(gen_reverse) gen.draw_texture(-25 + 150 * sin(clock() / 1000.0), 560, 150, 200);
	else gen.draw_texture(125 + 150 * sin(clock() / 1000.0), 560, -150, 200);
	brahms.draw_texture(0, 0, 200, 275);
	kid.draw_texture(400 + 200 * cos(clock() / 1234.0), 200 * sin(clock() / 1234.0), 300, 275);

	glBegin(GL_QUADS);
	glColor4f(0, 0, 0, 0.7);
	glVertex2f(20, 120);
	glVertex2f(700, 120);
	glVertex2f(700, 600);
	glVertex2f(20, 600);
	glEnd();

	how_to_play.draw_texture(30, 300, 300, 300);

	glColor3f(1.0f, 0.0f, 0.0f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "EXIT : esc", 600, WINDOW_HEIGHT - 30);
	glColor3f(0.05f, 0.05f, 0.3f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "RETURN : R", 550, 20);
	glColor3f(1, 1, 1);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "^  (UP ARROW) : JUMP", 350, 520);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "<  >  (LEFT, RIGHT ARROW) : MOVE", 285, 470);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "Spacebar : ATTACK", 385, 360);

	ment.draw_texture(30, 150, 650, 100);

	glDisable(GL_BLEND);

	glutSwapBuffers();
	glFinish();
}
void HowToPlay::specialKeyDownInput(int key, int x_1, int y_1) {
	return;
}
void HowToPlay::keyDownInput(unsigned char key, int x_1, int y_1) {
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
void HowToPlay::keyUpInput(int key, int x_1, int y_1) {
	return;
}