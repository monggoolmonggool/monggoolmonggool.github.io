#include "Cleared.h"

Cleared::Cleared() = default;
void Cleared::displayCharacters(void* font, string str, float x, float y) {
	glRasterPos2f(x, y);
	for (int i = 0; i < str.size(); i++)
		glutBitmapCharacter(font, str[i]);
}
void Cleared::initialize() {
	start_time = clock();
	fade_in = true;
	me_move = false;
	me_move_done = false;
	score_move = false;
	score_draw = false;
	score_value = false;
	time_move = false;
	time_draw = false;
	time_value = false;
	enter_name = false;
	enter_name_start = false;
	next_window = false;
	go_next = false;
	me.initializeTexture(me_1_img);
	ment.initializeTexture(ment_img);
	score_center[0] = 400;
	score_center[1] = -30;
	time_center[0] = 400;
	time_center[1] = -30;
	enter_counter = 0;
	size = OBJECT_SIZE_X;
	me_size_grad = (last_size - (float)(OBJECT_SIZE_X)) / done_2 * 1000 / 60;
	me_center_grad[0] = (float)(last_center[0] - me_center[0]) / done_2 * 1000 / 60;
	me_center_grad[1] = (float)(last_center[1] - me_center[1]) / done_2 * 1000 / 60;

}
void Cleared::stage_idle() {
	end_t = clock();
	if (end_t - start_t > 1000 / 60) {
		if (clock() - start_time > done_1 && clock() - start_time <= done_1 + done_2) {
			fade_in = false;
			me_move = true;
		}
		else if (clock() - start_time > done_1 + done_2 && clock() - start_time <= done_1 + done_2 + done_3) {
			me_move_done = true;
			score_move = true;
			score_draw = true;
		}
		else if (clock() - start_time > done_1 + done_2 + done_3 && clock() - start_time <= done_1 + done_2 + done_3 + done_4) {
			score_move = false;
			score_value = true;
		}
		else if (clock() - start_time > done_1 + done_2 + done_3 + done_4 && clock() - start_time <= done_1 + done_2 + done_3 + done_4 + done_5) {
			time_move = true;
			time_draw = true;
		}
		else if (clock() - start_time > done_1 + done_2 + done_3 + done_4 + done_5 && clock() - start_time <= done_1 + done_2 + done_3 + done_4 + done_5 + done_6) {
			time_move = false;
			time_value = true;
		}
		else if (clock() - start_time > done_1 + done_2 + done_3 + done_4 + done_5 + done_6 && clock() - start_time <= done_1 + done_2 + done_3 + done_4 + done_5 + done_6 + done_7) {
			enter_name = true;
		}
		else if (clock() - start_time > done_1 + done_2 + done_3 + done_4 + done_5 + done_6 + done_7) {
			enter_name_start = true;
			slash_counter += 1;
		}
		if(enter_counter >= 3) {
			enter_name_start = false;
			next_window = true;
		}
		if (me_move) {
			me_count += 1;
			if (me_count % 6 == 0) me.initializeTexture(me_1_img);
			else if (me_count % 6 == 3) me.initializeTexture(me_2_img);
			if (!me_move_done) {
				me_center[0] += me_center_grad[0];
				me_center[1] += me_center_grad[1];
				size += me_size_grad;
			}
			else {
				me_center[0] = last_center[0];
				me_center[1] = last_center[1];
				size = last_size;
			}
		}
		if (clock() - start_time > done_1 + done_2) {
			if (score_move) {
				score_center[1] += 450.0f / done_3 * 1000 / 60;
			}
			else {
				score_center[1] = 400;
			}
		}
		if (clock() - start_time > done_1 + done_2 + done_3 + done_4) {
			if (time_move) {
				time_center[1] += 400.0f / done_5 * 1000 / 60;
			}
			else {
				time_center[1] = 370;
			}
		}
		start_t = end_t;
	}
	glutPostRedisplay();
}
void Cleared::stage_display() {
	glClearColor(0.7f, 0.7f, 0.3f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT, -100, 100);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glDisable(GL_LIGHTING);
	glDisable(GL_DEPTH_TEST);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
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

	me.draw_texture(me_center[0], me_center[1], size, size);
	if (score_draw) {
		ment.draw_texture(110, 400, 500, 350);
		if (no_die_mode) {
			glColor3f(0.8, 0, 0);
			displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "<NO DIE MODE>", 400, 480);
		}
		else {
			glColor3f(0, 0.6, 0.6);
			displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "<NORMAL MODE>", 400, 480);
		}
		glColor3f(0.0f, 0.0f, 1.0f);
		displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "SCORE : ", score_center[0], score_center[1]);
	}
	if (score_value) {
		glColor4f(0.3f, 0.0f, 0.0f, (float)(clock() - start_time - done_1 - done_2 - done_3) / (1 + done_4));
		displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, to_string(final_score), 500, 400);
	}
	if (time_draw) {
		glColor3f(0.0f, 0.4f, 0.0f);
		displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "TIME : ", time_center[0], time_center[1]);
	}
	if (time_value) {
		glColor4f(0.3f, 0.0f, 0.0f, (float)(clock() - start_time - done_1 - done_2 - done_3 - done_4 - done_5) / (1 + done_6));
		displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, to_string(final_time), 500, 370);
	}
	if (enter_name) {
		glColor4f(0.0f, 0.4f, 0.4f, (float)(clock() - start_time - done_1 - done_2 - done_3 - done_4 - done_5 - done_6) / (1 + done_7));
		displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "NAME : ", 400, 320);

		glColor4f(0.0f, 0.0f, 0.0f, (float)(clock() - start_time - done_1 - done_2 - done_3 - done_4 - done_5 - done_6) / (1 + done_7));
		glBegin(GL_LINE_STRIP);
		glVertex2f(500, 320);
		glVertex2f(530, 320);
		glEnd();
		glBegin(GL_LINE_STRIP);
		glVertex2f(540, 320);
		glVertex2f(570, 320);
		glEnd();
		glBegin(GL_LINE_STRIP);
		glVertex2f(580, 320);
		glVertex2f(610, 320);
		glEnd();
	}
	if (enter_name_start) {
		if (slash_counter % 60 < 30) {
			glColor3f(0, 0, 0);
			glBegin(GL_LINE_STRIP);
			if (enter_counter == 0) {
				glVertex2f(515, 325);
				glVertex2f(515, 350);
			}
			else if (enter_counter == 1) {
				glVertex2f(555, 325);
				glVertex2f(555, 350);
			}
			else if (enter_counter == 2) {
				glVertex2f(595, 325);
				glVertex2f(595, 350);
			}
			glEnd();
		}
	}
	string s_1(1, name[0]);
	string s_2(1, name[1]);
	string s_3(1, name[2]);
	glColor3f(0, 0, 0);
	if (enter_counter >= 1) displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, s_1, 505, 327);
	if(enter_counter >= 2) displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, s_2, 547, 327);
	if(enter_counter >= 3) displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, s_3, 585, 327);

	if (next_window) {
		glColor3f(0.1f, 0.3f, 0.1f);
		displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "NEXT : spacebar", 530, 20);
	}

	glColor3f(1.0f, 0.0f, 0.0f);
	displayCharacters(GLUT_BITMAP_TIMES_ROMAN_24, "EXIT : esc", 600, WINDOW_HEIGHT - 30);

	if (fade_in) {
		glColor4f(0, 0, 0, 1.0f - (float)(clock() - start_time) / (1 + done_1));
		glBegin(GL_POLYGON);
		glVertex2f(0, 0);
		glVertex2f(720, 0);
		glVertex2f(720, 720);
		glVertex2f(0, 720);
		glEnd();
	}

	glDisable(GL_BLEND);

	glutSwapBuffers();
	glFinish();
}
void Cleared::specialKeyDownInput(int key, int x_1, int y_1) {
	return;
}
void Cleared::keyDownInput(unsigned char key, int x_1, int y_1) {
	switch (key) {
	case 27:
		glutLeaveMainLoop();
		break;
	case 32:
		if (next_window) go_next = true;
		break;
	default:
		break;
	}
	if (enter_name_start) {
		if ('A' <= (int)key && (int)key <= 'Z') {
			name[enter_counter] = (char)key;
			enter_counter += 1;
		}
		else if (97 <= (int)key && (int)key <= 122) {
			name[enter_counter] = (char)((int)key - 32);
			enter_counter += 1;
		}
		else if ((int)key == 8 && enter_counter >= 1) {
			name[enter_counter] == ' ';
			enter_counter -= 1;
		}
	}
}
void Cleared::keyUpInput(int key, int x_1, int y_1) {
	return;
}