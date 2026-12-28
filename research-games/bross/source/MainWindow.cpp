#include "MainWindow.h"

void MainWindow::displayCharacters(void* font, string str, float x, float y) {
	glRasterPos2f(x, y);
	for (int i = 0; i < str.size(); i++)
		glutBitmapCharacter(font, str[i]);
}
void MainWindow::initialize() {
	intro.initializeTexture(intro_img);
	intro_size[0] = 110;
	intro_size[1] = 400;
	intro_size[2] = 500;
	intro_size[3] = 200;
	me_1.initializeTexture(me_img);
	me_2.initializeTexture(me_img);
	ment.initializeTexture(never_die_img);

	mtl.setEmission(0.1f, 0.1f, 0.1f, 1.0f);
	mtl.setDiffuse(0.7f, 0.7f, 0.7f, 1.0f);
	mtl.setSpecular(1.0f, 1.0f, 1.0f, 1.0f);
	mtl.setShininess(10.0f);

	bubbles.clear();

	bubble_color[0] = rand() / (1 + RAND_MAX);
	bubble_color[1] = rand() / (1 + RAND_MAX);
	bubble_color[2] = rand() / (1 + RAND_MAX);
	bubble_x = 50;

	goto_help = false;
	goto_stage = false;
	goto_leaderboard = false;
	goto_fade = false;
	fade_time = 0;
}
void MainWindow::stage_idle() {
	end_t = clock();
	if (end_t - start_t > 1000 / 60) {
		intro_size[0] -= 3 * sin(sin_count);
		intro_size[1] -= 3 * sin(sin_count);
		intro_size[2] += 6 * sin(sin_count);
		intro_size[3] += 6 * sin(sin_count);
		sin_count += 0.2;
		button_theta += 0.05;
		if (rotate_theta > 15) rotate_direction = -1;
		else if (rotate_theta < -15) rotate_direction = 1;
		rotate_theta += 0.2 * rotate_direction;

		if (no_die_mode) {
			me_1.initializeTexture(me_no_die_img);
			me_2.initializeTexture(me_no_die_img);
		}
		else {
			me_1.initializeTexture(me_img);
			me_2.initializeTexture(me_img);
		}

		bubble_timer += 1;
		if (bubble_timer % 10 == 0) {
			srand(clock() * 100000);
			bubble_radius = 20 + 60 * (float)rand() / (1 + RAND_MAX);
			bubble_x = 720 * (float)rand() / (1 + RAND_MAX);
			bubble_color[0] = bubble_color[1];
			bubble_color[1] = bubble_color[2];
			bubble_color[2] = (float)rand() / (1 + RAND_MAX);
			Sphere sphere(bubble_radius, 50, 50);
			mtl.setAmbient(bubble_color[0], bubble_color[1], bubble_color[2], 1.0f);
			sphere.setVelocity(0, 5, 0);
			sphere.setCenter(bubble_x, 0, 0);
			sphere.setMTL(mtl);
			bubbles.push_back(sphere);
		}

		for (auto& i : bubbles) i.move();

		vector<Sphere> bubbles_temp;
		vector<int> bubble_test;
		for (int i = 0; i < bubbles.size(); i++) {
			if (bubbles[i].getCenterY() > 720 + bubbles[i].getRadius()) bubble_test.push_back(0);
			else bubble_test.push_back(1);
		}
		for (int i = 0; i < bubbles.size(); i++) {
			if (bubble_test[i]) bubbles_temp.push_back(bubbles[i]);
		}
		bubbles = bubbles_temp;

		if (goto_fade && clock() - fade_time > fade_long) {
			goto_stage = true;
		}

		start_t = end_t;
	}
	glutPostRedisplay();
}
void MainWindow::stage_display() {
	Light light(WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2, WINDOW_WIDTH / 4, GL_LIGHT0);
	light.setAmbient(0.5f, 0.5f, 0.5f, 1.0f);
	light.setDiffuse(0.7f, 0.7f, 0.7f, 1.0f);
	light.setSpecular(1.0f, 1.0f, 1.0f, 1.0f);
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

	glEnable(GL_DEPTH_TEST);
	light.draw();
	for (auto& i : bubbles) i.draw();
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_LIGHTING);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glPushMatrix();
	glTranslatef(WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2, 0);
	glRotatef(rotate_theta, 0, 0, 1);
	glTranslatef(-WINDOW_WIDTH / 2, -WINDOW_HEIGHT / 2, 0);
	intro.draw_texture(intro_size[0], intro_size[1], intro_size[2], intro_size[3]);
	glPopMatrix();

	glPushMatrix();
	glRotatef(rotate_theta, 0, 0, 1);
	me_1.draw_texture(20, 20, 120, 200);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(WINDOW_WIDTH, 0, 0);
	glRotatef(rotate_theta, 0, 0, 1);
	glTranslatef(-WINDOW_WIDTH, 0, 0);
	me_2.draw_texture(700, 20, -120, 200);
	glPopMatrix();

	if(no_die_mode) ment.draw_texture(155, 250, 400, 100);

	glPushMatrix();
	glTranslatef(45 * cos(button_theta), 15 * sin(button_theta), 0);
	glColor3f(0.05f, 0.05f, 0.3f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "GAME START : spacebar", 217, 200);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "HOW TO PLAY : H", 245, 140);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "LEADERBOARD : L", 245, 80);
	glPopMatrix();

	glColor3f(1.0f, 0.0f, 0.0f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "EXIT : esc", 600, WINDOW_HEIGHT - 30);

	if (goto_fade) {
		glColor4f(0, 0, 0, (clock() - fade_time) / (fade_long + 3.0));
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
void MainWindow::specialKeyDownInput(int key, int x_1, int y_1) {
	return;
}
void MainWindow::keyDownInput(unsigned char key, int x_1, int y_1) {
	switch (key) {
	case 32:
		if (!goto_fade) {
			goto_fade = true;
			fade_time = clock();
		}
		break;
	case 27:
		glutLeaveMainLoop();
		break;
	case 'h':
		goto_help = true;
		break;
	case 'i':
		no_die_mode = !no_die_mode;
		break;
	case 'l':
		goto_leaderboard = true;
		break;
	default:
		break;
	}
}
void MainWindow::keyUpInput(int key, int x_1, int y_1) {
	return;
}