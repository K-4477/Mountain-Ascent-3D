#pragma once

#include "ofMain.h"
#include "Player.h"
#include "Rock.h"
#include "GameManager.h"
#include "World.h"

class ofApp : public ofBaseApp{

	public:

		
		void setup();
		void update();
		void draw();

	
	
		World world;
		Player player;
		GameManager game;
		ofMesh horizon;
		ofEasyCam cam;

		int currentLevel = 1; 
		bool showWinMessage = false; 
		float winMessageTimer = 0; 


		void keyPressed(int key);
		void keyReleased(int key);
		void mouseMoved(int x, int y );
		void mouseDragged(int x, int y, int button);
		void mousePressed(int x, int y, int button);
		void mouseReleased(int x, int y, int button);
		void mouseEntered(int x, int y);
		void mouseExited(int x, int y);
		void windowResized(int w, int h);
		void dragEvent(ofDragInfo dragInfo);
		void gotMessage(ofMessage msg);

		private:
		
};

