#pragma once
#include "ofMain.h"

class World;

class Player {
public:
	
	float radius = 10.0f; // collision size
	const ofVec3f & getPosition() const;

	void setup();
	void update();
	void draw();
	void begin();
	void end();
	void keyPressed(int key);
	void keyReleased(int key);
	void mouseMoved(int x, int y);
	void setWorld(World * w);	

	void resetToSpawn() {
		position = spawn;
	}

	private:
	World * world = nullptr;

	ofVec3f position;
	ofCamera camera;
	ofVec3f spawn;

	float pitch;
	float yaw;
	float eyeHeight = 50.0f;
	float moveSpeed = 5.0f;
	float mouseSensitivity = 0.4f;

	bool moveForward = false;
	bool moveBackward = false;
	bool moveLeft = false;
	bool moveRight = false;

};
