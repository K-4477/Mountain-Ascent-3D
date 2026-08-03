#pragma once
#include "ofMain.h"

class World;

struct Rock {
	ofVec3f position;
	ofVec3f velocity;
	float radius;
	bool active = true;
};

class RockSystem {
public:
	void setup(const ofVec3f & spawnCenter);
	void update(World * world, const ofVec3f & playerPos, int level);
	void draw();

	bool checkCollision(const ofVec3f & playerPos, float playerRadius);

	int getActiveCount() const;

private:
	vector<Rock> rocks;
	ofVec3f spawnCenter;
};
