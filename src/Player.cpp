#include "Player.h"
#include "World.h"

void Player::setup() {

	position.x = 0;
	position.z = world->getHalfDepth() - 50; // near edge of map
	float groundY = world->getHeightAt(position.x, position.z);
	position.y = groundY + eyeHeight;

	// SET SPAWN POINT
	spawn = position;

	yaw = -90;
	pitch = -20;
	camera.setNearClip(0.1f);
	camera.setFarClip(3500.f);

	
}

void Player::update() {

	float margin = 2000;

	// --- Movement direction (yaw only)
	ofVec3f moveForwardyaw(
		cos(ofDegToRad(yaw)),
		0,
		sin(ofDegToRad(yaw)));

	ofVec3f right = moveForwardyaw.getCrossed(ofVec3f(0, 1, 0));

	moveForwardyaw.normalize();
	right.normalize();

	// --- Apply movement
	if (moveForward) position += moveForwardyaw * moveSpeed;
	if (moveBackward) position -= moveForwardyaw * moveSpeed;
	if (moveLeft) position -= right * moveSpeed;
	if (moveRight) position += right * moveSpeed;

	// --- Look direction (yaw + pitch)
	ofVec3f lookDir(
		cos(ofDegToRad(yaw)) * cos(ofDegToRad(pitch)),
		sin(ofDegToRad(pitch)),
		sin(ofDegToRad(yaw)) * cos(ofDegToRad(pitch)));

	lookDir.normalize();

	// --- Camera follows player
	camera.setPosition(position);
	camera.lookAt(position + lookDir);

	if (world) {
		float halfW = world->getHalfWidth();
		float halfD = world->getHalfDepth();

		position.x = ofClamp(position.x, -halfW, halfW);
		position.z = ofClamp(position.z, -halfD, halfD);

		float groundY = world->getHeightAt(position.x, position.z);
		position.y = groundY + eyeHeight;
	}
}


void Player::draw() {
	ofPushMatrix();
	ofTranslate(position);
	ofSetColor(255, 0, 0);
	ofDrawBox(position, 1.0f);
	ofPopMatrix();
}

void Player::begin() {
	camera.begin();
}

void Player::end() {
	camera.end();
}

void Player::keyPressed(int key) {
	if (key == 'w') moveForward = true;
	if (key == 's') moveBackward = true;
	if (key == 'a') moveLeft = true;
	if (key == 'd') moveRight = true;
}

void Player::keyReleased(int key) {
	if (key == 'w') moveForward = false;
	if (key == 's') moveBackward = false;
	if (key == 'a') moveLeft = false;
	if (key == 'd') moveRight = false;
}

void Player::mouseMoved(int x, int y) {
	static bool first = true;
	static int lastX;
	static int lastY;

	if (first) {
		lastX = x;
		lastY = y;
		first = false;
		return;
	}

	int dx = x - lastX;
	int dy = y - lastY;

	yaw += dx * mouseSensitivity;
	pitch -= dy * mouseSensitivity;

	pitch = ofClamp(pitch, -89, 89);

	lastX = x;
	lastY = y;
}

void Player::setWorld(World * w) {
	world = w;
}

const ofVec3f& Player::getPosition() const {
    return position;
}
