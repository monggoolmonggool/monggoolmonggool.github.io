#include "Restart.h"

Restart::Restart() = default;
void Restart::displayCharacters(void* font, string str, float x, float y) {
	glRasterPos2f(x, y);
	for (int i = 0; i < str.size(); i++)
		glutBitmapCharacter(font, str[i]);
}
void Restart::initialize() {
	goto_main = false;
	restart = false;
	theif.initializeTexture(theif_img);
	ment.initializeTexture(ment_img);
	beer_man.initializeTexture(beer_man_img);
	think.initializeTexture(think_img);
	bike.initializeTexture(bike_img);
	princess.initializeTexture(princess_img);
	rotate = 0;
}
void Restart::stage_idle() {
	end_t = clock();
	if (end_t - start_t > 1000 / 60) {
		rotate += 3;
		start_t = end_t;
	}
	glutPostRedisplay();
}
void Restart::stage_display() {
	glClearColor(0.02f, 0.1f, 0.03f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT, -100, 100);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	
	Light light(WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2, WINDOW_WIDTH / 4, GL_LIGHT0);
	light.setAmbient(0.5f, 0.5f, 0.5f, 1.0f);
	light.setDiffuse(0.7f, 0.7f, 0.7f, 1.0f);
	light.setSpecular(1.0f, 1.0f, 1.0f, 1.0f);

	glEnable(GL_DEPTH_TEST);
	glEnable(GL_LIGHTING);
	glShadeModel(GL_SMOOTH);
	Material mtl;
	mtl.setEmission(0.1f, 0.1f, 0.1f, 1.0f);
	mtl.setDiffuse(0.7f, 0.7f, 0.7f, 1.0f);
	mtl.setSpecular(1.0f, 1.0f, 1.0f, 1.0f);
	mtl.setShininess(10.0f);
	mtl.setAmbient(0.7f, 0.3f, 0.1f, 1.0f);
	glMaterialfv(GL_FRONT, GL_EMISSION, mtl.getEmission());
	glMaterialfv(GL_FRONT, GL_AMBIENT, mtl.getAmbient());
	glMaterialfv(GL_FRONT, GL_DIFFUSE, mtl.getDiffuse());
	glMaterialfv(GL_FRONT, GL_SPECULAR, mtl.getSpecular());
	glMaterialfv(GL_FRONT, GL_SHININESS, mtl.getShininess());

	glPushMatrix();
	glTranslatef(450, 650, 0);
	glRotatef(rotate, 1, 2, 3);
	glutSolidTeapot(50);
	glPopMatrix();

	mtl.setAmbient(0.9f, 0.9f, 0.9f, 1.0f);
	glMaterialfv(GL_FRONT, GL_AMBIENT, mtl.getAmbient());

	glPushMatrix();
	glTranslatef(600, 625, 0);
	glRotatef(rotate * 2.1, 3, 2, 1);
	glutSolidTeacup(50);
	glPopMatrix();
	
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_LIGHTING);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glColor4f(0, 0, 0, 0.1);
	glBegin(GL_POLYGON);
	glVertex2f(350, 200);
	glVertex2f(700, 200);
	glVertex2f(700, 620);
	glVertex2f(350, 620);
	glEnd();

	theif.draw_texture(20, 200, 300, 420);
	ment.draw_texture(350, 200, 350, 420);
	beer_man.draw_texture(20, -30, 150, 200);
	think.draw_texture(175, 70, 250, 125);
	bike.draw_texture(680 - (clock() % (30 * 870)) / 30.0, -10, 150, 200);
	bike.draw_texture(720 - (clock() % (30 * 870)) / 30.0, 0, 150, 200);
	for(int i = 0; i < 4; i++) princess.draw_texture(80 * i, 620, 80, 100);

	glDisable(GL_BLEND);

	glColor3f(1.0f, 1.0f, 1.0f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "EXIT : esc", 600, WINDOW_HEIGHT - 30);

	glutSwapBuffers();
	glFinish();
}
void Restart::specialKeyDownInput(int key, int x_1, int y_1) {
	return;
}
void Restart::keyDownInput(unsigned char key, int x_1, int y_1) {
	switch (key) {
	case 27:
		glutLeaveMainLoop();
		break;
	case 'r':
		restart = true;
		break;
	case 'm':
		goto_main = true;
		break;
	default:
		break;
	}
}
void Restart::keyUpInput(int key, int x_1, int y_1) {
	return;
}