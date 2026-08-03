#pragma once
#include "ofMain.h"
#include <vector>

class World {
public:
	void setup(float width, float height);
	void update();
	void draw();

private:
	float worldWidth;
	float worldHeight;

	// Mountain points
	ofPoint peak;
	ofPoint leftBase;
	ofPoint rightBase;
};
