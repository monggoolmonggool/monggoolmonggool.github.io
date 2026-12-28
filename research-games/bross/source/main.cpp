#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
#include "MainWindow.h"
#include "HowToPlay.h"
#include "Leaderboard.h"
#include "Restart.h"
#include "Intro.h"
#include "Pause.h"
#include "Intermission.h";
#include "Stage.h"
#include "Stage_1.h";
#include "Stage_2.h"
#include "Stage_3.h"
#include "Stage_4.h"
#include "Stage_5.h"
#include "Cleared.h"
#include "End.h"

using namespace std;

enum WINDOW { MAIN, HELP, LEADERBOARD, RESTART, INTRO, PAUSE, INTERMISSION, STAGE_1, STAGE_2, STAGE_3, STAGE_4, STAGE_5, CLEARED, END };

MainWindow mw;
HowToPlay htp;
Leaderboard lea;
Restart res;
Intro intr;
Pause pau;
Intermission inter;
Stage_1 s_1;
Stage_2 s_2;
Stage_3 s_3;
Stage_4 s_4;
Stage_5 s_5;
Cleared cle;
End ending;
WINDOW window = MAIN;
WINDOW before_window;
int stage = 0;
bool no_die = false;

const char* intro_music = "sound/carmen_overture.wav";
const char* background_music = "sound/festival_overture.wav";

void initialize() {
	mw.initialize();
}

void idle() {
	if (window == MAIN) {
		mw.stage_idle();
		no_die = mw.no_die_mode;
		htp.no_die_mode = no_die;
		lea.no_die_mode = no_die;
		intr.no_die_mode = no_die;
		cle.no_die_mode = no_die;
		ending.no_die_mode = no_die;
	}
	else if (window == HELP) htp.stage_idle();
	else if (window == LEADERBOARD) lea.stage_idle();
	else if (window == RESTART) res.stage_idle();
	else if (window == INTRO) intr.stage_idle();
	else if (window == PAUSE) pau.stage_idle();
	else if (window == INTERMISSION) inter.stage_idle();
	else if (window == STAGE_1) s_1.stage_idle();
	else if (window == STAGE_2) s_2.stage_idle();
	else if (window == STAGE_3) s_3.stage_idle();
	else if (window == STAGE_4) s_4.stage_idle();
	else if (window == STAGE_5) s_5.stage_idle();
	else if (window == CLEARED) cle.stage_idle();
	else if (window == END) ending.stage_idle();

	if (mw.goto_help == true && window == MAIN) {
		htp.initialize();
		window = HELP;
	}
	else if (mw.goto_stage == true && window == MAIN) {
		intr.initialize();
		window = INTRO;
	}
	else if (mw.goto_leaderboard == true && window == MAIN) {
		lea.initialize();
		window = LEADERBOARD;
	}
	else if (htp.goto_main && window == HELP) {
		mw.initialize();
		window = MAIN;
	}
	else if (lea.goto_main && window == LEADERBOARD) {
		mw.initialize();
		window = MAIN;
	}
	else if (intr.goto_main && window == INTRO) {
		mw.initialize();
		window = MAIN;
	}
	else if (intr.goto_stage && window == INTRO) {

		PlaySound(background_music, NULL, SND_ASYNC | SND_LOOP);
		stage = 1;
		s_1.initialize();
		s_1.no_die_mode = no_die;
		s_1.me.health = HEALTH;
		s_1.timef60 = 0;
		s_1.me.score = 0;
		inter.initialize(0, s_1.p, s_1.e, stage);
		window = INTERMISSION;
	}
	else if (s_1.cleared && window == STAGE_1) {
		stage = 2;
		s_2.initialize();
		s_2.no_die_mode = no_die;
		s_2.me.health = s_1.me.health;
		s_2.timef60 = s_1.timef60;
		s_2.me.score = s_1.me.score;
		inter.initialize(s_1.timef60, s_1.p, s_1.me, s_2.p, s_2.e, stage);
		window = INTERMISSION;
	}
	else if (s_2.cleared && window == STAGE_2) {
		stage = 3;
		s_3.initialize();
		s_3.no_die_mode = no_die;
		s_3.me.health = s_2.me.health;
		s_3.timef60 = s_2.timef60;
		s_3.me.score = s_2.me.score;
		inter.initialize(s_2.timef60, s_2.p, s_2.me, s_3.p, s_3.e, stage);
		window = INTERMISSION;
	}
	else if (s_3.cleared && window == STAGE_3) {
		stage = 4;
		s_4.initialize();
		s_4.no_die_mode = no_die;
		s_4.me.health = s_3.me.health;
		s_4.timef60 = s_3.timef60;
		s_4.me.score = s_3.me.score;
		inter.initialize(s_3.timef60, s_3.p, s_3.me, s_4.p, s_4.e, stage);
		window = INTERMISSION;
	}
	else if (s_4.cleared && window == STAGE_4) {
		stage = 5;
		s_5.initialize();
		s_5.no_die_mode = no_die;
		s_5.me.health = s_4.me.health;
		s_5.timef60 = s_4.timef60;
		s_5.me.score = s_4.me.score;
		inter.initialize(s_4.timef60, s_4.p, s_4.me, s_5.p, s_5.e, stage);
		window = INTERMISSION;
	}
	else if (s_5.cleared && window == STAGE_5) {
		cle.final_score = s_5.me.score;
		cle.final_time = (float)s_5.timef60 / 60;
		cle.me_center[0] = s_5.me.center[0];
		cle.me_center[1] = s_5.me.center[1];
		cle.initialize();
		window = CLEARED;
	}
	else if(cle.go_next && window == CLEARED){
		string temp(cle.name);
		ending.new_name = temp;
		ending.new_time = cle.final_time;
		ending.initialize();
		window = END;
	}
	else if (ending.goto_main && window == END) {
		mw.initialize();
		s_1.initialize();
		s_2.initialize();
		s_3.initialize();
		s_4.initialize();
		s_5.initialize();

		s_1.no_die_mode = no_die;
		s_1.me.health = HEALTH;
		s_1.timef60 = 0;
		s_1.me.score = 0;

		s_1.time_spending = true;
		s_2.time_spending = true;
		s_3.time_spending = true;
		s_4.time_spending = true;
		s_5.time_spending = true;

		s_1.me.dead = false;
		s_2.me.dead = false;
		s_3.me.dead = false;
		s_4.me.dead = false;
		s_5.me.dead = false;
		PlaySound(intro_music, NULL, SND_ASYNC | SND_LOOP);
		window = MAIN;
	}
	else if (STAGE_1 <= window && window <= STAGE_5 && (s_1.pause_state || s_2.pause_state || s_3.pause_state || s_4.pause_state || s_5.pause_state)) {
		before_window = window;
		pau.initialize();
		pau.goback_stage = false;
		window = PAUSE;
	}
	else if (pau.goback_stage == true && window == PAUSE) {
		window = before_window;
		s_1.pause_state = false;
		s_2.pause_state = false;
		s_3.pause_state = false;
		s_4.pause_state = false;
		s_5.pause_state = false;
	}
	else if (pau.goto_main == true && window == PAUSE) {
		s_1.pause_state = false;
		s_2.pause_state = false;
		s_3.pause_state = false;
		s_4.pause_state = false;
		s_5.pause_state = false;
		mw.initialize();
		window = MAIN;
	}

	else if (STAGE_1 <= window && window <= STAGE_5 && (s_1.me.dead || s_2.me.dead || s_3.me.dead || s_4.me.dead || s_5.me.dead)) {
		res.initialize();
		window = RESTART;
	}
	else if (window == RESTART && (res.goto_main || res.restart)) {
		s_1.initialize();
		s_2.initialize();
		s_3.initialize();
		s_4.initialize();
		s_5.initialize();

		s_1.no_die_mode = no_die;
		s_1.me.health = HEALTH;
		s_1.timef60 = 0;
		s_1.me.score = 0;

		s_1.time_spending = true;
		s_2.time_spending = true;
		s_3.time_spending = true;
		s_4.time_spending = true;
		s_5.time_spending = true;

		s_1.me.dead = false;
		s_2.me.dead = false;
		s_3.me.dead = false;
		s_4.me.dead = false;
		s_5.me.dead = false;

		mw.initialize();
		if (res.goto_main) {
			PlaySound(intro_music, NULL, SND_ASYNC | SND_LOOP);
			window = MAIN;
		}
		else {
			stage = 1;
			inter.initialize(0, s_1.p, s_1.e, stage);
			window = INTERMISSION;
		}
	}
	else if (window == INTERMISSION) {
		if (inter.animation_done) {
			switch (stage)
			{
			case 1:
				window = STAGE_1;
				break;
			case 2:
				window = STAGE_2;
				break;
			case 3:
				window = STAGE_3;
				break;
			case 4:
				window = STAGE_4;
				break;
			case 5:
				window = STAGE_5;
				break;
			default:
				break;
			}
		}
	}
}

void display() {
	if (window == MAIN) mw.stage_display();
	else if (window == HELP) htp.stage_display();
	else if (window == LEADERBOARD) lea.stage_display();
	else if (window == RESTART) res.stage_display();
	else if (window == INTRO) intr.stage_display();
	else if (window == PAUSE) pau.stage_display();
	else if (window == INTERMISSION) inter.stage_display();
	else if (window == STAGE_1) s_1.stage_display();
	else if (window == STAGE_2) s_2.stage_display();
	else if (window == STAGE_3) s_3.stage_display();
	else if (window == STAGE_4) s_4.stage_display();
	else if (window == STAGE_5) s_5.stage_display();
	else if (window == CLEARED) cle.stage_display();
	else if (window == END) ending.stage_display();
}

void specialKeyDownInput(int key, int x_1, int y_1) {
	if (window == MAIN) mw.specialKeyDownInput(key, x_1, y_1);
	else if (window == HELP) htp.specialKeyDownInput(key, x_1, y_1);
	else if (window == LEADERBOARD) lea.specialKeyDownInput(key, x_1, y_1);
	else if (window == RESTART) res.specialKeyDownInput(key, x_1, y_1);
	else if (window == INTRO) intr.specialKeyDownInput(key, x_1, y_1);
	else if (window == PAUSE) pau.specialKeyDownInput(key, x_1, y_1);
	else if (window == INTERMISSION) inter.specialKeyDownInput(key, x_1, y_1);
	else if (window == STAGE_1) s_1.specialKeyDownInput(key, x_1, y_1);
	else if (window == STAGE_2) s_2.specialKeyDownInput(key, x_1, y_1);
	else if (window == STAGE_3) s_3.specialKeyDownInput(key, x_1, y_1);
	else if (window == STAGE_4) s_4.specialKeyDownInput(key, x_1, y_1);
	else if (window == STAGE_5) s_5.specialKeyDownInput(key, x_1, y_1);
	else if (window == CLEARED) cle.specialKeyDownInput(key, x_1, y_1);
	else if (window == END) ending.specialKeyDownInput(key, x_1, y_1);
}

void keyDownInput(unsigned char key, int x_1, int y_1) {
	if (window == MAIN) mw.keyDownInput(key, x_1, y_1);
	else if (window == HELP) htp.keyDownInput(key, x_1, y_1);
	else if (window == LEADERBOARD) lea.keyDownInput(key, x_1, y_1);
	else if (window == RESTART) res.keyDownInput(key, x_1, y_1);
	else if (window == INTRO) intr.keyDownInput(key, x_1, y_1);
	else if (window == PAUSE) pau.keyDownInput(key, x_1, y_1);
	else if (window == INTERMISSION) inter.keyDownInput(key, x_1, y_1);
	else if (window == STAGE_1) s_1.keyDownInput(key, x_1, y_1);
	else if (window == STAGE_2) s_2.keyDownInput(key, x_1, y_1);
	else if (window == STAGE_3) s_3.keyDownInput(key, x_1, y_1);
	else if (window == STAGE_4) s_4.keyDownInput(key, x_1, y_1);
	else if (window == STAGE_5) s_5.keyDownInput(key, x_1, y_1);
	else if (window == CLEARED) cle.keyDownInput(key, x_1, y_1);
	else if (window == END) ending.keyDownInput(key, x_1, y_1);
}

void keyUpInput(int key, int x_1, int y_1) {
	if (window == MAIN) mw.keyUpInput(key, x_1, y_1);
	else if (window == HELP) htp.keyUpInput(key, x_1, y_1);
	else if (window == LEADERBOARD) lea.keyUpInput(key, x_1, y_1);
	else if (window == RESTART) res.keyUpInput(key, x_1, y_1);
	else if (window == INTRO) intr.keyUpInput(key, x_1, y_1);
	else if (window == PAUSE) pau.keyUpInput(key, x_1, y_1);
	else if (window == INTERMISSION) inter.keyUpInput(key, x_1, y_1);
	else if (window == STAGE_1) s_1.keyUpInput(key, x_1, y_1);
	else if (window == STAGE_2) s_2.keyUpInput(key, x_1, y_1);
	else if (window == STAGE_3) s_3.keyUpInput(key, x_1, y_1);
	else if (window == STAGE_4) s_4.keyUpInput(key, x_1, y_1);
	else if (window == STAGE_5) s_5.keyUpInput(key, x_1, y_1);
	else if (window == CLEARED) cle.keyUpInput(key, x_1, y_1);
	else if (window == END) ending.keyUpInput(key, x_1, y_1);
}
void main(int argc, char** argv) {
	// init GLUT and create Window
	PlaySound(intro_music, NULL , SND_ASYNC | SND_LOOP);
	//PlaySound(background_music, NULL, SND_ASYNC | SND_LOOP);

	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DEPTH | GLUT_SINGLE | GLUT_RGBA);
	glutInitWindowPosition(WINDOW_X, WINDOW_Y);
	glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
	glutCreateWindow("Bross");

	initialize();

	// register callbacks
	glutDisplayFunc(display);
	glutIdleFunc(idle);

	glutSpecialFunc(specialKeyDownInput);
	glutKeyboardFunc(keyDownInput);
	glutSpecialUpFunc(keyUpInput);

	// enter GLUT event processing cycle
	glutMainLoop();

	system("pause");
}