#pragma once

#pragma once

#include <vector>
#include <math.h>
#include "Me.h"
#include "Enemy.h"
#include "Sphere.h"

using namespace std;

class CollisionDetector
{
public:
	bool operator()(const Me& player, const Sphere& bubble);
	// for chain reaction
	bool operator()(const Sphere& bubble1, const Sphere& bubble2);
};

