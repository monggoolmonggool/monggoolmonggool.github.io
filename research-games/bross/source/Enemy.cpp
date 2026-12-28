#include "Enemy.h"

Enemy::Enemy(float x, float y, float r, FACE f, ENEMY_TYPE e) {
	center[0] = x + OBJECT_SIZE_X;
	center[1] = y + OBJECT_SIZE_Y;
	range = r;
	face = f;
	enemyType = e;
}
Enemy::Enemy(float x, float y, float r, FACE f, ENEMY_TYPE e, int a) {
	center[0] = x + OBJECT_SIZE_X;
	center[1] = y + OBJECT_SIZE_Y;
	range = r;
	face = f;
	enemyType = e;
	attack_period = a;
}
void Enemy::initialize() {
	vector<vector<const char*>> ya;
	vector<const char*> ya_move;
	vector<const char*> ya_bubble;
	ya_move.push_back(ya_move_1);
	ya_move.push_back(ya_move_2);
	ya_move.push_back(ya_move_3);
	ya_move.push_back(ya_move_4);
	ya_bubble.push_back(ya_bubbled);
	ya.push_back(ya_move);
	ya.push_back(ya_bubble);

	vector<vector<const char*>> byung;
	vector<const char*> byung_move;
	vector<const char*> byung_bubble;
	byung_move.push_back(byung_move_1);
	byung_move.push_back(byung_move_2);
	byung_bubble.push_back(byung_bubbled);
	byung.push_back(byung_move);
	byung.push_back(byung_bubble);

	vector<vector<const char*>> gen;
	vector<const char*> gen_move;
	vector<const char*> gen_bubble;
	gen_move.push_back(gen_move_1);
	gen_move.push_back(gen_move_2);
	gen_move.push_back(gen_move_3);
	gen_move.push_back(gen_move_4);
	gen_bubble.push_back(gen_bubbled);
	gen.push_back(gen_move);
	gen.push_back(gen_bubble);

	vector<vector<const char*>> hyeoks;
	vector<const char*> hyeok_move;
	vector<const char*> hyeok_bubble;
	hyeok_move.push_back(hyeok);
	hyeok_bubble.push_back(hyeok);
	hyeoks.push_back(hyeok_move);
	hyeoks.push_back(hyeok_bubble);

	img.push_back(ya);
	img.push_back(byung);
	img.push_back(gen);
	img.push_back(hyeoks);

	t.initializeTexture(img[enemyType][0][0]);

	last_attack = clock();
	attack = false;
	can_attack = true;
	if (enemyType == GEN) {
		moving_speed = GEN_MOVING_SPEED;
		during_attack = GEN_ATTACK_TIME;
	}
	else if (enemyType == BYUNG) {
		moving_speed = BYUNG_MOVING_SPEED;
		during_attack = BYUNG_ATTACK_TIME;
	}
	else if (enemyType == HYEOK) {
		moving_speed = HYEOK_MOVING_SPEED;
		during_attack = HYEOK_ATTACK_TIME;
		hyeok_line_draw = false;
		hyeok_lasor_draw = false;
		lasor_calculate_counter = 0;
	}
}
void Enemy::draw() const {
	if (!bubbled && !dead) {
		if (face == RIGHT) t.draw_texture(center[0] - OBJECT_SIZE_X / 2, center[1] - OBJECT_SIZE_Y / 2, OBJECT_SIZE_X, OBJECT_SIZE_Y);
		else t.draw_texture(center[0] + OBJECT_SIZE_X / 2, center[1] - OBJECT_SIZE_Y / 2, -OBJECT_SIZE_X, OBJECT_SIZE_Y);
	}
	else if (bubbled && !dead) {
		Sphere sphere(BUBBLE_RADIUS, 50, 50);
		Material mtl;
		mtl.setEmission(0.1f, 0.1f, 0.1f, 1.0f);
		mtl.setAmbient(0.4f, 0.4f, 0.1f, 1.0f);
		mtl.setDiffuse(0.7f, 0.7f, 0.7f, 1.0f);
		mtl.setSpecular(1.0f, 1.0f, 1.0f, 1.0f);
		mtl.setShininess(10.0f);
		sphere.setCenter(center[0], center[1], -BUBBLE_RADIUS);
		sphere.setMTL(mtl);
		glEnable(GL_DEPTH_TEST);
		glEnable(GL_LIGHTING);
		sphere.draw();
		glDisable(GL_LIGHTING);

		glPushMatrix();
		glTranslatef(center[0], center[1], 0);
		glRotatef(clock() / 5, 0, 0, 1);
		glTranslatef(-center[0], -center[1], 0);
		t.draw_texture(center[0] - OBJECT_SIZE_X / 3, center[1] - OBJECT_SIZE_Y / 3, OBJECT_SIZE_X / 1.5, OBJECT_SIZE_Y / 1.5);
		glPopMatrix();
		glDisable(GL_DEPTH_TEST);
	}
	else if (dead && clock() - dead_time < 1000) {
		glEnable(GL_DEPTH_TEST);
		glEnable(GL_LIGHTING);
		for (int i = 0; i < 8; i++) dead_bubble[i].draw();
		glDisable(GL_LIGHTING);
		glDisable(GL_DEPTH_TEST);
	}
	if (enemyType == GEN && attack) {
		glEnable(GL_DEPTH_TEST);
		glEnable(GL_LIGHTING);
		for (auto& i : tear) i.draw();
		glDisable(GL_LIGHTING);
		glDisable(GL_DEPTH_TEST);
	}
	if (enemyType == BYUNG && attack) {
		if (face == RIGHT) tornado.draw_texture(tornado_center[0] - OBJECT_SIZE_X / 2, center[1] - OBJECT_SIZE_Y / 2, OBJECT_SIZE_X, OBJECT_SIZE_Y);
		else tornado.draw_texture(tornado_center[0] + OBJECT_SIZE_X / 2, center[1] - OBJECT_SIZE_Y / 2, -OBJECT_SIZE_X, OBJECT_SIZE_Y);
	}
	if (enemyType == HYEOK && attack && (!bubbled && !dead)) {
		if (hyeok_line_draw) {
			glColor3f(1, 0, 0);
			glBegin(GL_LINE_STRIP);
			glVertex2f(center[0], center[1] + 5);
			if(me_x > center[0]) glVertex2f(center[0] + 720 * 1.5, center[1] + lasor_incl * 720 * 1.5 + 5);
			else if(me_x == center[0]) glVertex2f(center[0], center[1] + lasor_incl * 720 * 1.5 + 5);
			else glVertex2f(center[0] - 720 * 1.5, center[1] - lasor_incl * 720 * 1.5 + 5);
			glEnd();
		}
		else if (hyeok_lasor_draw) {
			if (me_y != center[1]) {
				glColor3f(1, 0, 0);
				glBegin(GL_POLYGON);
				glVertex2f(lasor_x_1, lasor_y_1 + 5);
				if (me_x > center[0]) {
					glVertex2f(lasor_x_1 + 720 * 1.5, lasor_y_1 + lasor_incl * 720 * 1.5 + 5);
					glVertex2f(lasor_x_2 + 720 * 1.5, lasor_y_2 + lasor_incl * 720 * 1.5 + 5);
				}
				else {
					glVertex2f(lasor_x_1 - 720 * 1.5, lasor_y_1 - lasor_incl * 720 * 1.5 + 5);
					glVertex2f(lasor_x_2 - 720 * 1.5, lasor_y_2 - lasor_incl * 720 * 1.5 + 5);
				}
				glVertex2f(lasor_x_2, lasor_y_2 + 5);
				glEnd();

				glColor3f(1, 1, 1);
				glBegin(GL_POLYGON);
				glVertex2f(lasor_xi_1, lasor_yi_1 + 5);
				if (me_x > center[0]) {
					glVertex2f(lasor_xi_1 + 720 * 1.5, lasor_yi_1 + lasor_incl * 720 * 1.5 + 5);
					glVertex2f(lasor_xi_2 + 720 * 1.5, lasor_yi_2 + lasor_incl * 720 * 1.5 + 5);
				}
				else {
					glVertex2f(lasor_xi_1 - 720 * 1.5, lasor_yi_1 - lasor_incl * 720 * 1.5 + 5);
					glVertex2f(lasor_xi_2 - 720 * 1.5, lasor_yi_2 - lasor_incl * 720 * 1.5 + 5);
				}
				glVertex2f(lasor_xi_2, lasor_yi_2 + 5);
				glEnd();
			}
			else {
				glColor3f(1, 0, 0);
				glBegin(GL_POLYGON);
				glVertex2f(center[0], center[1] + lasor_half_width + 5);
				if (me_x > center[0]) {
					glVertex2f(center[0] + 720 * 1.5, center[1] + lasor_half_width + 5);
					glVertex2f(center[0] + 720 * 1.5, center[1] - lasor_half_width + 5);
				}
				else {
					glVertex2f(center[0] - 720 * 1.5, center[1] + lasor_half_width + 5);
					glVertex2f(center[0] - 720 * 1.5, center[1] - lasor_half_width + 5);
				}
				glVertex2f(center[0], center[1] - lasor_half_width + 5);
				glEnd();

				glColor3f(1, 1, 1);
				glBegin(GL_POLYGON);
				glVertex2f(center[0], center[1] + inside_lasor_half_width + 5);
				if (me_x > center[0]) {
					glVertex2f(center[0] + 720 * 1.5, center[1] + inside_lasor_half_width + 5);
					glVertex2f(center[0] + 720 * 1.5, center[1] - inside_lasor_half_width + 5);
				}
				else {
					glVertex2f(center[0] - 720 * 1.5, center[1] + inside_lasor_half_width + 5);
					glVertex2f(center[0] - 720 * 1.5, center[1] - inside_lasor_half_width + 5);
				}
				glVertex2f(center[0], center[1] - inside_lasor_half_width + 5);
				glEnd();
			}
		}
	}
}
void Enemy::move() {
	if ((!bubbled && !dead) && (attack && can_attack)) {
		if (enemyType == GEN) {
			moving_image_counter += 1;
			if (moving_image_counter % 6 == 0) t.initializeTexture(gen_tear_1);
			else if (moving_image_counter % 6 == 3) t.initializeTexture(gen_tear_2);
		}
		else if (enemyType == BYUNG) {
			moving_image_counter += 1;
			if(moving_image_counter % 4 == 0) t.initializeTexture(img[enemyType][0][0]);
			else if(moving_image_counter % 4 == 2) t.initializeTexture(img[enemyType][0][1]);
		}
		else if (enemyType == HYEOK) {
			t.initializeTexture(hyeok_attack);
		}
		if (clock() - attack_start > during_attack) {
			last_attack = clock();
			attack = false;
		}
	}
	else if(!bubbled && !dead) {
		if (enemyType == HYEOK) {
			hyeok_move_vertical += 1;
			if (hyeok_move_vertical % 10 < 5) center[1] += 1;
			else center[1] -= 1;
		}
		if (face == RIGHT) {
			center[0] += moving_speed;
			delta += moving_speed;
			if (center[0] > 720) center[0] = center[0] - 720;
		}
		else {
			center[0] -= moving_speed;
			delta -= moving_speed;
			if (center[0] < 0) center[0] = center[0] + 720;
		}

		moving_image_counter += 1;
		if (moving_image_counter % 6 == 0) moving_image += 1;
		if (moving_image >= img[enemyType][0].size()) moving_image = 0;
		t.initializeTexture(img[enemyType][0][moving_image]);

		if (delta <= -range) face = RIGHT;
		if (delta >= range) face = LEFT;
		if (clock() - last_attack > attack_period) {
			attack_start = clock();
			attack = true;
		}
		if (enemyType == GEN) {
			new_tear = true;
			next_tear[0] = true;
			next_tear[1] = true;
		}
	}
	else if(bubbled && !dead) {
		if (center[0] < 20) center[0] = 20;
		else if (center[0] > 700) center[0] = 700;
		if (center[1] >= Y_MAX - BUBBLE_RADIUS * 2) {
			center[1] = Y_MAX - BUBBLE_RADIUS * 2;
		}
		else {
			center[1] += BUBBLE_VERTICAL_SPEED;
		}
	}
	else if (dead && clock() - dead_time < 1000) {
		int delta = clock() - dead_time;
		for (int i = 0; i < 8; i++) {
			dead_bubble[i].setCenter(dead_bubble[i].getCenterX() + 2 * sin(i * 3.14 / 4), dead_bubble[i].getCenterY() + 2 * cos(i * 3.14 / 4) - delta * 0.0098, dead_bubble[i].getCenterZ());
		}
	}
	if (enemyType == GEN && attack) {
		int delta = clock() - attack_start;
		Material mtl;
		mtl.setEmission(0.1f, 0.1f, 0.1f, 1.0f);
		mtl.setDiffuse(0.7f, 0.7f, 0.7f, 1.0f);
		mtl.setAmbient(0.3f, 0.6f, 1.0f, 1.0f);
		mtl.setSpecular(1.0f, 1.0f, 1.0f, 1.0f);
		mtl.setShininess(10.0f);
		if (new_tear) {
			tear.clear();
			for (int i = 0; i < 2; i++) {
				Sphere sphere(TEAR_RADIUS, 50, 50);
				sphere.setCenter(center[0], center[1], 0);
				sphere.setVelocity(TEAR_SPEED_X * (1 + (-2) * i), TEAR_SPEED_Y, 0);
				sphere.setMTL(mtl);
				tear.push_back(sphere);
			new_tear = false;
			}
		}
		if (clock() - attack_start > GEN_ATTACK_TIME / 8 && next_tear[0] && (!bubbled && !dead)) {
			for (int i = 0; i < 2; i++) {
				Sphere sphere(TEAR_RADIUS, 50, 50);
				sphere.setCenter(center[0], center[1], 0);
				sphere.setVelocity(TEAR_SPEED_X * (1 + (-2) * i), TEAR_SPEED_Y, 0);
				sphere.setMTL(mtl);
				tear.push_back(sphere);
				next_tear[0] = false;
			}
		}
		if (clock() - attack_start > GEN_ATTACK_TIME / 4 && next_tear[1] && (!bubbled && !dead)) {
			for (int i = 0; i < 2; i++) {
				Sphere sphere(TEAR_RADIUS, 50, 50);
				sphere.setCenter(center[0], center[1], 0);
				sphere.setVelocity(TEAR_SPEED_X * (1 + (-2) * i), TEAR_SPEED_Y, 0);
				sphere.setMTL(mtl);
				tear.push_back(sphere);
				next_tear[1] = false;
			}
		}
		for (auto& i : tear) {
			i.move();
			i.setVelocity(i.getVelocityX(), i.getVelocityY() + GRAVITY, i.getVelocityZ());
		}
	}
	else if (enemyType == BYUNG && attack) {
		float torando_speed = 0.5;
		if (face == RIGHT) tornado_center[0] = center[0] + (clock() - attack_start) * torando_speed;
		else tornado_center[0] = center[0] - (clock() - attack_start) * torando_speed;
		tornado_center[1] = center[1];
		if (moving_image_counter % 4 == 0) tornado.initializeTexture(byung_tornado_1);
		else if (moving_image_counter % 4 == 2) tornado.initializeTexture(byung_tornado_2);
	}
	else if (enemyType == HYEOK && attack && (!bubbled || !dead)) {
		lasor_calculate_counter += 1;
		if (lasor_calculate_counter % LASOR_CALCULATE_PERIOD == 1) {
			if (me_x == center[0] && me_y > center[1]) lasor_incl = 100000;
			else if(me_x == center[0]) lasor_incl = -100000;
			else lasor_incl = (me_y - center[1] - 5) / (me_x - center[0]);
			lasor_x_1 = center[0] - lasor_half_width / pow(1 + 1 / (lasor_incl * lasor_incl), 0.5);
			lasor_x_2 = center[0] + lasor_half_width / pow(1 + 1 / (lasor_incl * lasor_incl), 0.5);
			lasor_y_1 = center[1] - (1 / lasor_incl) * (lasor_x_1 - center[0]);
			lasor_y_2 = center[1] - (1 / lasor_incl) * (lasor_x_2 - center[0]);
			lasor_xi_1 = center[0] - inside_lasor_half_width / pow(1 + 1 / (lasor_incl * lasor_incl), 0.5);
			lasor_xi_2 = center[0] + inside_lasor_half_width / pow(1 + 1 / (lasor_incl * lasor_incl), 0.5);
			lasor_yi_1 = center[1] - (1 / lasor_incl) * (lasor_xi_1 - center[0]);
			lasor_yi_2 = center[1] - (1 / lasor_incl) * (lasor_xi_2 - center[0]);
		}

		if (clock() - attack_start < HYEOK_LASOR_READY) {
			lasor_setting = true;
		}
		if (clock() - attack_start < HYEOK_LASOR_SHOOT) {
			hyeok_line_draw = true;
		}
		else {
			hyeok_line_draw = false;
			hyeok_lasor_draw = true;
		}
	}

	if (enemyType == HYEOK && !attack && (!bubbled && !dead)) {
		hyeok_lasor_draw = false;
	}
}
void Enemy::crash(Me& m, float t) {
	float x = OBJECT_SIZE_X;
	float y = OBJECT_SIZE_Y;
	if ((m.center[0] - x <= center[0] && center[0] <= m.center[0] + x) && (m.center[1] - y <= center[1] && center[1] <= m.center[1] + y)) {
		if (!bubbled && !m.grace) {
			m.health -= 1;
			m.hit_time = t;
			m.grace = true;
		}
		else if(bubbled) {
			if (!dead) {
				if (enemyType == YA) m.score += 100;
				else if (enemyType == GEN) m.score += 200;
				else if (enemyType == BYUNG) m.score += 150;
				else if (enemyType == HYEOK) m.score += 250;
				else m.score += 100;
				dead_time = clock();
			}
			for (int i = 0; i < 8; i++) {
				Sphere s(2, 50, 50);
				s.setCenter(center[0], center[1], 0);
				Material mtl;
				mtl.setEmission(0.1f, 0.1f, 0.1f, 1.0f);
				mtl.setDiffuse(0.7f, 0.7f, 0.7f, 1.0f);
				mtl.setSpecular(1.0f, 1.0f, 1.0f, 1.0f);
				mtl.setShininess(10.0f);
				dead_bubble.push_back(s);
				dead_material.push_back(mtl);
			}
			dead_material[0].setAmbient(1.0f, 0.0f, 0.0f, 1.0f);
			dead_material[1].setAmbient(1.0f, 0.5f, 0.0f, 1.0f);
			dead_material[2].setAmbient(1.0f, 1.0f, 0.0f, 1.0f);
			dead_material[3].setAmbient(0.5f, 1.0f, 0.0f, 1.0f);
			dead_material[4].setAmbient(0.0f, 1.0f, 0.0f, 1.0f);
			dead_material[5].setAmbient(0.0f, 1.0f, 1.0f, 1.0f);
			dead_material[6].setAmbient(0.0f, 0.0f, 1.0f, 1.0f);
			dead_material[7].setAmbient(1.0f, 0.0f, 1.0f, 1.0f);
			for (int i = 0; i < 8; i++) dead_bubble[i].setMTL(dead_material[i]);
			dead = true;
		}
	}
	if (enemyType == GEN && attack) {
		x = OBJECT_SIZE_X + 2 * TEAR_RADIUS;
		y = OBJECT_SIZE_X + 2 * TEAR_RADIUS;
		float tear_center[2];
		for (auto& i : tear) {
			tear_center[0] = i.getCenterX();
			tear_center[1] = i.getCenterY();
			if ((m.center[0] - x <= tear_center[0] && tear_center[0] <= m.center[0] + x) && (m.center[1] - y <= tear_center[1] && tear_center[1] <= m.center[1] + y)) {
				if (!m.grace) {
					m.health -= 1;
					m.hit_time = t;
					m.grace = true;
				}
			}
		}
	}
	else if (enemyType == BYUNG && attack) {
		if ((m.center[0] - x <= tornado_center[0] && tornado_center[0] <= m.center[0] + x) && (m.center[1] - y <= tornado_center[1] && tornado_center[1] <= m.center[1] + y)) {
			if (!m.grace) {
				m.health -= 1;
				m.hit_time = t;
				m.grace = true;
			}
		}
	}
	else if (enemyType == HYEOK && (attack && clock() - attack_start >= HYEOK_LASOR_SHOOT) && (!bubbled && !dead)) {
		float distance = -1;
		if (me_y != center[1]) distance = abs(lasor_incl * m.center[0] - m.center[1] - lasor_incl * center[0] + center[1]) / pow((1 + lasor_incl * lasor_incl), 0.5);
		else distance = abs(m.center[0] - center[0]);
		if ((distance <= lasor_half_width + OBJECT_SIZE_X / 2) && !m.grace) {
			float lasor_delta_x = me_x - center[0];
			float lasor_delta_y = me_y - center[1];
			float delta_x = m.center[0] - center[0];
			float delta_y = m.center[1] - center[1];
			if (lasor_delta_x * delta_x + lasor_delta_y * delta_y > 0) {
				m.health -= 1;
				m.hit_time = t;
				m.grace = true;
			}
		}
	}
}
void Enemy::bubble_crash(Me& m) {
	vector<Sphere> new_bubble;
	int bubble_num = -1;
	for (int i = 0; i < m.bubbles.size(); i++) {
		float x = m.bubbles[i].getCenterX();
		float y = m.bubbles[i].getCenterY();
		float r = m.bubbles[i].getRadius();
		if ((x - r - OBJECT_SIZE_X / 2 <= center[0] && center[0] <= x + r + OBJECT_SIZE_X / 2) && (y - r - OBJECT_SIZE_Y / 2 <= center[1] && center[1] <= y + r + OBJECT_SIZE_Y / 2) && (!bubbled && r != BUBBLE_RADIUS) && !dead) {
			bubbled = true;
			/*m.enemy_bubbles.push_back(*this); *///// ¼öÁ¤Áß
			t.initializeTexture(img[enemyType][1][0]);
			bubble_num = i;
			break;
		}
	}
	for (int i = 0; i < m.bubbles.size(); i++) {
		if (i != bubble_num) new_bubble.push_back(m.bubbles[i]);
	}
	m.bubbles = new_bubble;
}
void Enemy::lasor_set(Me& m) {
	if (!bubbled && !dead) {
		me_x = m.center[0];
		me_y = m.center[1];
		lasor_setting = false;
	}
}