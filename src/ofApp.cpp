#include "ofApp.h"
#include "ofAppGLFWWindow.h"

void ofApp::setup() {
	ofSetVerticalSync(true);
	ofSetFullscreen(true);
	ofEnableDepthTest();
	ofHideCursor();
	world.setup();
	player.setWorld(&world);
	player.setup();
	cam.setDistance(3000); // Distance from target
	cam.setNearClip(1);
	cam.setFarClip(50000);
	cam.setTarget(ofVec3f(0, 500, 0));

	horizon.setMode(OF_PRIMITIVE_TRIANGLE_STRIP);

	float radius = 9000; // far beyond terrain
	float height = 600;

	 for (int i = 0; i <= 360; i += 5) {
		float rad = ofDegToRad(i);

		float x = cos(rad) * radius;
		float z = sin(rad) * radius;

		float noise = ofNoise(i * 0.1) * 400;

		horizon.addVertex(ofVec3f(x, noise + height, z));
		horizon.addVertex(ofVec3f(x, -2000, z));

		horizon.addColor(ofColor(80, 90, 100));
		horizon.addColor(ofColor(80, 90, 100));
	}
}

void ofApp::update() {
	world.update();
	player.update();
	world.updateRocks(player.getPosition(), currentLevel);

	// Check rock collision
	if (world.getRocks().checkCollision(player.getPosition(), player.radius)) {
		player.resetToSpawn();
		ofLogNotice() << "Player reset! Level " << currentLevel;
	}
	// Check goal collision
	if (world.checkGoalCollision(player.getPosition(), player.radius)) {
		currentLevel++;
		showWinMessage = true;
		winMessageTimer = ofGetElapsedTimef();
		player.resetToSpawn();
		ofLogNotice() << "LEVEL COMPLETE! Now on level " << currentLevel;
	}

	// Hide win message after 3 seconds
	if (showWinMessage && ofGetElapsedTimef() - winMessageTimer > 3.0f) {
		showWinMessage = false;
	}
}

void ofApp::draw() {
	ofEnableDepthTest(); 
	ofBackgroundGradient(
		ofColor(120, 140, 160), // horizon color
		ofColor(30, 40, 60),
		OF_GRADIENT_LINEAR);
	player.begin();

	horizon.draw();
	world.draw();
	player.end();
	ofDrawAxis(500);
	player.draw();
	
	// HUD
	ofDisableDepthTest();
	ofSetColor(255);
	string altitude = "Altitude: " + ofToString((int)player.getPosition().y);
	string rocks = "Active Rocks: " + ofToString(world.getRocks().getActiveCount());
	string controls = "W,A,S,D to move player";
	ofDrawBitmapString(altitude, 20, 20);
	ofDrawBitmapString(rocks, 20, 40);
	ofDrawBitmapString("Reach the peak at 2000m to win!", 20, 60);
	ofDrawBitmapString(controls, 20, 80);
	// Win message
	if (showWinMessage) {
		ofPushStyle();
		ofSetColor(255, 215, 0); // Gold
		string msg = "LEVEL " + ofToString(currentLevel - 1) + " COMPLETE!";
		string msg2 = "Starting Level " + ofToString(currentLevel);
		ofDrawBitmapString(msg, ofGetWidth() / 2 - 100, ofGetHeight() / 2);
		ofDrawBitmapString(msg2, ofGetWidth() / 2 - 100, ofGetHeight() / 2 + 20);
		ofPopStyle();
	}
	
}


//--------------------------------------------------------------
void ofApp::keyPressed(int key){
	player.keyPressed(key);
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){
	player.keyReleased(key);
}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){
	player.mouseMoved(x, y);
}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}
