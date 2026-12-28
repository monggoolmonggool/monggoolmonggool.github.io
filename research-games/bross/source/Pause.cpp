#include "Pause.h"

Pause::Pause() = default;
void Pause::displayCharacters(void* font, string str, float x, float y) {
	glRasterPos2f(x, y);
	for (int i = 0; i < str.size(); i++)
		glutBitmapCharacter(font, str[i]);
}
void Pause::initialize() {
	goback_stage = false;
	goto_main = false;
	mal.initializeTexture(dodo_img);
	mal_count = 0;
	mi.initializeTexture(dodo_img);
	mi_count = 0;
	dodo.initializeTexture(dodo_img);
	jun.initializeTexture(dodo_img);
	da.initializeTexture(dodo_img);
}
void Pause::stage_idle() {
	end_t = clock();
	if (end_t - start_t > 1000 / 60) {
		mal_count += 1;
		if (mal_count % 12 == 0) mal.initializeTexture(dodo_img);
		else if (mal_count % 12 == 3) mal.initializeTexture(dodo_img);
		else if (mal_count % 12 == 6) mal.initializeTexture(dodo_img);
		else if (mal_count % 12 == 9) mal.initializeTexture(dodo_img);
		mi_count += 1;
		if (mi_count % 16 == 0) mi.initializeTexture(dodo_img);
		else if (mi_count % 16 == 3) mi.initializeTexture(dodo_img);
		else if (mi_count % 16 == 8) mi.initializeTexture(dodo_img);
		else if (mi_count % 16 == 13) mi.initializeTexture(dodo_img);

		start_t = end_t;
	}
	glutPostRedisplay();
}
void Pause::stage_display() {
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

	mal.draw_texture(20, 20, 400, 250);
	mi.draw_texture(500, 350, 200, 150);
	dodo.draw_texture(520, 100, 150, 150);
	jun.draw_texture(30, 400, 250, 150);
	da.draw_texture(240, 300, 100, 100);


	glColor4f(0, 0, 0, 0.8);
	glBegin(GL_POLYGON);
	glVertex2f(200, 300);
	glVertex2f(520, 300);
	glVertex2f(520, 420);
	glVertex2f(200, 420);
	glEnd();

	glColor3f(0.3f, 0.3f, 1.0f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "PAUSE", 320, 380);

	glColor3f(1.0f, 1.0f, 0.3f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "RETURN : R", 220, 320);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "MAIN : M", 390, 320);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "EXIT : esc", 600, WINDOW_HEIGHT - 30);

	glDisable(GL_BLEND);

	glColor3f(0, 1, 0);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "do do do do dodododo do", 217, 200);

	glutSwapBuffers();
	glFinish();
}
void Pause::specialKeyDownInput(int key, int x_1, int y_1) {
	return;
}
void Pause::keyDownInput(unsigned char key, int x_1, int y_1) {
	switch (key) {
	case 'r':
		goback_stage = true;
		break;
	case 'm':
		goto_main = true;
		break;
	case 27:
		glutLeaveMainLoop();
		break;
	default:
		break;
	}
}
void Pause::keyUpInput(int key, int x_1, int y_1) {
	return;
}