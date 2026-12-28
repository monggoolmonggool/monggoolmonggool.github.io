#include "Intro.h"

Intro::Intro() = default;
void Intro::displayCharacters(void* font, string str, float x, float y) {
	glRasterPos2f(x, y);
	for (int i = 0; i < str.size(); i++)
		glutBitmapCharacter(font, str[i]);
}
void Intro::initialize() {
	goto_stage = false;
	goto_main = false;
	int_goto_fade = true;
	int_fade_time = clock();
	out_goto_fade = false;
	out_fade_time = 0;
	ment.initializeTexture(ment_img);
	turk.initializeTexture(turk_img);
	siu.initializeTexture(siu_img);
}
void Intro::stage_idle() {
	end_t = clock();
	if (end_t - start_t > 1000 / 60) {
		if (clock() - int_fade_time > int_fade_long) int_goto_fade = false;
		if (out_goto_fade && clock() - out_fade_time > out_fade_long) goto_stage = true;
		rotate += 1;
		start_t = end_t;
	}
	glutPostRedisplay();
}
void Intro::stage_display() {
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

	turk.draw_texture(40, 150, 300, 420);
	siu.draw_texture(380, 150, 300, 420);

	glDisable(GL_BLEND);

	glEnable(GL_DEPTH_TEST);
	glEnable(GL_LIGHTING);
	glShadeModel(GL_SMOOTH);
	Material mtl;
	mtl.setEmission(0.1f, 0.1f, 0.1f, 1.0f);
	mtl.setDiffuse(0.7f, 0.7f, 0.7f, 1.0f);
	mtl.setSpecular(1.0f, 1.0f, 1.0f, 1.0f);
	mtl.setShininess(10.0f);
	glMaterialfv(GL_FRONT, GL_EMISSION, mtl.getEmission());
	glMaterialfv(GL_FRONT, GL_AMBIENT, mtl.getAmbient());
	glMaterialfv(GL_FRONT, GL_DIFFUSE, mtl.getDiffuse());
	glMaterialfv(GL_FRONT, GL_SPECULAR, mtl.getSpecular());
	glMaterialfv(GL_FRONT, GL_SHININESS, mtl.getShininess());

	for (int i = 0; i < 20; i++) {
		mtl.setAmbient(1 - 0.05 * i, 0.01 * (100 - (i - 10) * (i - 10)), 0.05 * i, 1.0f);
		glMaterialfv(GL_FRONT, GL_AMBIENT, mtl.getAmbient());
		glPushMatrix();
		glTranslatef(360 * (1 + cos(i)), 360 * (1 + sin(i)), 0);
		glRotatef(rotate * sin(i), sin(i), cos(i), tan(i));
		glutSolidTeaspoon(200);
		glPopMatrix();
	}

	glDisable(GL_DEPTH_TEST);
	glDisable(GL_LIGHTING);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	turk.draw_texture(40, 150, 300, 420);
	siu.draw_texture(380, 150, 300, 420);

	glBegin(GL_QUADS);
	glColor4f(1, 1, 1, 0.3);
	glVertex2f(20, 60);
	glVertex2f(700, 60);
	glVertex2f(700, 660);
	glVertex2f(20, 660);
	glEnd();

	glColor3f(0.0f, 0.5f, 0.0f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "BACK : B", 20, WINDOW_HEIGHT - 30);
	glColor3f(1.0f, 0.0f, 0.0f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "EXIT : esc", 600, WINDOW_HEIGHT - 30);

	ment.draw_texture(30, 60, 650, 600);

	if (!int_goto_fade) {
		glBegin(GL_QUADS);
		glColor4f(1, 0, 1, 0.3);
		glVertex2f(510, 20);
		glVertex2f(700, 20);
		glVertex2f(700, 54);
		glVertex2f(510, 54);
		glEnd();
		glColor3f(0.0f, 0.2f, 0.0f);
		displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "NEXT : spacebar", 520, 30);
	}

	if (int_goto_fade) {
		glColor4f(0, 0, 0, 1 - (clock() - int_fade_time) / (int_fade_long + 3.0));
		glBegin(GL_POLYGON);
		glVertex2f(0, 0);
		glVertex2f(WINDOW_WIDTH, 0);
		glVertex2f(WINDOW_WIDTH, WINDOW_HEIGHT);
		glVertex2f(0, WINDOW_HEIGHT);
		glEnd();
	}

	if (out_goto_fade) {
		glColor4f(0, 0, 0, (clock() - out_fade_time) / (out_fade_long + 3.0));
		glBegin(GL_POLYGON);
		glVertex2f(0, 0);
		glVertex2f(WINDOW_WIDTH, 0);
		glVertex2f(WINDOW_WIDTH, WINDOW_HEIGHT);
		glVertex2f(0, WINDOW_HEIGHT);
		glEnd();
	}

	glDisable(GL_BLEND);

	glutSwapBuffers();
	glFinish();
}
void Intro::specialKeyDownInput(int key, int x_1, int y_1) {
	return;
}
void Intro::keyDownInput(unsigned char key, int x_1, int y_1) {
	switch (key) {
	case 32:
		if (!out_goto_fade && !int_goto_fade) {
			out_goto_fade = true;
			out_fade_time = clock();
		}
		break;
	case 27:
		glutLeaveMainLoop();
		break;
	case 'b':
		goto_main = true;
		break;
	default:
		break;
	}
}
void Intro::keyUpInput(int key, int x_1, int y_1) {
	return;
}