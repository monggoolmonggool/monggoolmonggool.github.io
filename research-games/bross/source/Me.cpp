#include "Me.h"
#include "CollisionDetector.h"
#include <queue>

Me::Me(int h) {
	health = h;
}
void Me::initialize() {
	t.initializeTexture(walk_1);
	health_t.initializeTexture(health_img);
	face = RIGHT;
	horizontalState = STOP;
	verticalState = FALL;
}
void Me::draw() {
	if(face == RIGHT) t.draw_texture(center[0] - OBJECT_SIZE_X / 2, center[1] - OBJECT_SIZE_Y / 2, OBJECT_SIZE_X, OBJECT_SIZE_Y);
	else t.draw_texture(center[0] + OBJECT_SIZE_X / 2, center[1] - OBJECT_SIZE_Y / 2, -OBJECT_SIZE_X, OBJECT_SIZE_Y);
	if (verticalState == FLOOR && grace) {
		stop_image += 1;
		if (stop_image % 12 == 0) t.initializeTexture(crash_1);
		else if (stop_image % 12 == 6) t.initializeTexture(crash_2);
	}
}
void Me::move() {
	if (face == RIGHT) {
		if(right_movable) center[0] += moving_speed;
		if (center[0] > 720) center[0] = center[0] - 720;
	}
	else {
		if(left_movable) center[0] -= moving_speed;
		if (center[0] < 0) center[0] = center[0] + 720;
	}
	if (verticalState == FLOOR && !grace) {
		moving_image += 1;
		if (moving_image % 12 == 0) t.initializeTexture(walk_1);
		else if (moving_image % 12 == 6) t.initializeTexture(walk_2);
	}
	else if (verticalState == FLOOR && grace) {
		moving_image += 1;
		if (moving_image % 24 == 0) t.initializeTexture(crash_1);
		else if (moving_image % 24 == 6) t.initializeTexture(crash_2);
		else if (moving_image % 24 == 12) t.initializeTexture(crash_3);
		else if (moving_image % 24 == 18) t.initializeTexture(crash_4);
	}
}
void Me::vertical_move() {
	center[1] += vy;
	if (verticalState == JUMP) {
		if(vy > - 15) vy += gravity;
	}
	if (center[1] < 0) {
		verticalState = FALL;
		vy = falling_speed;
		center[1] = Y_MAX + center[1];
	}
	else if (center[1] > Y_MAX) center[1] = center[1] - Y_MAX;
}
void Me::health_draw() const {
	if (health <= 0) return;
	else {
		for (int i = 0; i < health; i++) {
			health_t.draw_texture(30 + 30 * i, Y_MAX + 5, HEALTH_X, HEALTH_Y);
		}
	}
}
void Me::make_bubble() {
	t.initializeTexture(attack);
	Sphere sphere(BUBBLE_START_RADIUS, 50, 50);
	Material mtl;
	mtl.setEmission(0.1f, 0.1f, 0.1f, 1.0f);
	mtl.setAmbient(0.4f, 0.4f, 0.1f, 1.0f);
	mtl.setDiffuse(0.7f, 0.7f, 0.7f, 1.0f);
	mtl.setSpecular(1.0f, 1.0f, 1.0f, 1.0f);
	mtl.setShininess(10.0f);
	sphere.setCenter(center[0], center[1], 0);
	if(face == LEFT) sphere.setVelocity(-BUBBLE_HORIZONTAL_SPEED, 0.0f, 0.0f);
	else sphere.setVelocity(BUBBLE_HORIZONTAL_SPEED, 0.0f, 0.0f);
	sphere.setMTL(mtl);
	bubbles.push_back(sphere);
}
void Me::bubble_move() {
	for (auto& i : bubbles) {
		if (i.getRadius() < BUBBLE_RADIUS) i.setRadius(i.getRadius() + 0.5);
		else if (i.getRadius() > BUBBLE_RADIUS) i.setRadius(BUBBLE_RADIUS);

		if (i.getRadius() >= BUBBLE_RADIUS) {
			if(i.getCenterY() < Y_MAX - BUBBLE_RADIUS * 2) i.setVelocity(0.0f, BUBBLE_VERTICAL_SPEED, 0.0f);
			else {
				i.setCenter(i.getCenterX(), Y_MAX - BUBBLE_RADIUS * 2, i.getCenterZ());
				i.setVelocity(0, 0, 0);
			}
		}
		else if (i.getCenterX() <= 20 + i.getRadius()) {
			i.setCenter(20 + i.getRadius(), i.getCenterY(), i.getCenterZ());
			i.setVelocity(0, 0, 0);
		}
		else if (i.getCenterX() >= WINDOW_WIDTH - 20 - i.getRadius()) {
			i.setCenter(WINDOW_WIDTH - 20 - i.getRadius(), i.getCenterY(), i.getCenterZ());
			i.setVelocity(0, 0, 0);
		}
		i.move();
	}
	for (int j = 0; j < pop_time.size(); j++) {
		for (int i = 0; i < 8; i++) {
			pop_bubble[8 * j + i].setCenter(pop_bubble[8 * j + i].getCenterX() + 2 * sin(i * 3.14 / 4), pop_bubble[8 * j + i].getCenterY() + 2 * cos(i * 3.14 / 4) + (pop_time[j] - clock()) * 0.0098, pop_bubble[8 * j + i].getCenterZ());
		}
		if (clock() - pop_time[j] > 200) {
			pop_time.erase(pop_time.begin());
			for(int i = 0; i < 7; i++) pop_bubble.erase(pop_bubble.begin());
			if (pop_bubble.size() == 1) pop_bubble.clear();
			else pop_bubble.erase(pop_bubble.begin());
		}
	}
}
void Me::bubble_draw() {
	glEnable(GL_DEPTH_TEST);
	for (auto& i : bubbles) i.draw();
	for (auto& i : pop_bubble) i.draw();
	glDisable(GL_DEPTH_TEST);
}
void Me::bubble_crash() {
	vector<Sphere> new_bubbles;
	vector<int> temp;
	CollisionDetector chain;

	temp.resize(bubbles.size());

	for (int i = 0; i < bubbles.size(); i++) {
		float x = bubbles[i].getCenterX();
		float y = bubbles[i].getCenterY();
		float r = bubbles[i].getRadius();
		if ((x - r - OBJECT_SIZE_X / 2 <= center[0] && center[0] <= x + r + OBJECT_SIZE_X / 2) && (y - r - OBJECT_SIZE_Y / 2 <= center[1] && center[1] <= y + r + OBJECT_SIZE_Y / 2) && r > 15) {
			queue<Sphere> for_chain_reaction;
			for_chain_reaction.push(bubbles[i]);
			temp[i] = 0;

			for (int j = 0; j < 8; j++) {
				Sphere s(4, 50, 50);
				s.setCenter(bubbles[i].getCenterX(), bubbles[i].getCenterY(), 0);
				Material mtl;
				mtl.setEmission(0.1f, 0.1f, 0.1f, 1.0f);
				mtl.setDiffuse(0.7f, 0.7f, 0.7f, 1.0f);
				mtl.setSpecular(1.0f, 1.0f, 1.0f, 1.0f);
				mtl.setShininess(10.0f);
				mtl.setAmbient(0.6f, 0.6f, 1.0f, 1.0f);
				s.setMTL(mtl);
				pop_bubble.push_back(s);
			}
			pop_time.push_back(clock());

			while (for_chain_reaction.size() != 0) {
				for (int j = 0; j < bubbles.size(); j++) {
					if (chain(for_chain_reaction.front(), bubbles[j]) && temp[j] != 2) {
						for_chain_reaction.push(bubbles[j]);
						temp[j] = 2;
						for (int k = 0; k < 8; k++) {
							Sphere s(4, 50, 50);
							s.setCenter(bubbles[j].getCenterX(), bubbles[j].getCenterY(), 0);
							Material mtl;
							mtl.setEmission(0.1f, 0.1f, 0.1f, 1.0f);
							mtl.setDiffuse(0.7f, 0.7f, 0.7f, 1.0f);
							mtl.setSpecular(1.0f, 1.0f, 1.0f, 1.0f);
							mtl.setShininess(10.0f);
							mtl.setAmbient(0.6f, 0.6f, 1.0f, 1.0f);
							s.setMTL(mtl);
							pop_bubble.push_back(s);
						}
						pop_time.push_back(clock());
					}
				}
				for_chain_reaction.pop();
			}
		}

		else if (temp[i] != 2) {
			temp[i] = 1;
		}
	}
	for (int i = 0; i < bubbles.size(); i++) {
		if (temp[i] == 1) new_bubbles.push_back(bubbles[i]);
	}
	bubbles = new_bubbles;
}