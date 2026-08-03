#pragma once
#include "Rock.h"
#include "ofMain.h"

class World {
	struct GrassBlade {
		ofVec3f base;
		ofColor baseCol = ofColor(50, 200, 50);
		ofColor tipCol = ofColor(150, 255, 150);
		float height;
		float bend;
	};

public:
	void setup();
	void update();
	void draw();
	void updateRocks(const ofVec3f & playerPos, int level);
	float getHeightAt(float worldX, float worldZ);
	float getHalfWidth() const;
	float getHalfDepth() const;
	RockSystem & getRocks();bool checkGoalCollision(const ofVec3f & playerPos, float playerRadius);
	ofVec3f getGoalPosition() const { return goalPosition;}

private:
	int cols, rows;
	float scale;
	vector<vector<float>> terrain;
	void computeNormals(ofMesh & mesh);
	ofMesh mountain;
	ofMesh grassMesh;
	ofLight light;
	ofMaterial material;
	ofPlanePrimitive groundPlane;
	float groundY;
	ofColor colorForHeight(float h);
	vector<GrassBlade> grass;
	RockSystem rock;
	
	ofVec3f goalPosition; // Goal at peak
	float goalRadius = 100.0f; 
};
