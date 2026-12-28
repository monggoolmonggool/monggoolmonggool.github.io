#include "CollisionDetector.h"

bool CollisionDetector::operator()(const Me& player, const Sphere& bubble) {
	float x = bubble.getCenterX();
	float y = bubble.getCenterY();
	float player_center_x = player.center[0];
	float player_center_y = player.center[1];
	float r = bubble.getRadius();

	if ((x - r - OBJECT_SIZE_X / 2 <= player_center_x && player_center_x <= x + r + OBJECT_SIZE_X / 2) && (y - r - OBJECT_SIZE_Y / 2 <= player_center_y 
		&& player_center_y <= y + r + OBJECT_SIZE_Y / 2) && r > 15) {
		return true;
	}

	else {
		return false;
	}
}

bool CollisionDetector::operator()(const Sphere& bubble1, const Sphere& bubble2) {
	float dx = bubble1.getCenterX() - bubble2.getCenterX();
	float dy = bubble1.getCenterY() - bubble2.getCenterY();
	float dz = bubble1.getCenterZ() - bubble2.getCenterZ();
	float radiusplusradius = bubble1.getRadius() + bubble2.getRadius();

	if (dx * dx + dy * dy + dz * dz <= radiusplusradius * radiusplusradius) {
		return true;
	}

	else {
		return false;
	}
}