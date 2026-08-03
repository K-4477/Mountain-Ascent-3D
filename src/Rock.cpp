#include "Rock.h"
#include "ofMain.h"
#include "World.h"

// Initialize the rock spawn system with a center point
void RockSystem::setup(const ofVec3f & spawnCenter) {
	this->spawnCenter = spawnCenter;// Store the spawn center position
	ofLogNotice() << "RockSystem initialized at: " << spawnCenter;
}

void RockSystem::update(World * world, const ofVec3f & playerPos, int level) {
	// --- Spawn new rocks occasionally
	ofLogNotice() << "RockSystem::update running, rocks = " << rocks.size();

	// Calculate difficulty multipliers based on current level
	float sizeMultiplier = 1.0f + (level - 1) * 0.15f; // Rocks grow 15% bigger per level
	float speedMultiplier = 1.0f + (level - 1) * 0.2f; // Rocks fall 20% faster per level
	float spawnRate = 0.08f + (level - 1) * 0.01f; // Spawn rate increases by 1% per level

	// Randomly spawn new rocks based on spawn rate
	 if (ofRandom(1.0f) < spawnRate) { // Random check against spawn rate threshold
		Rock r; // Create new rock object
		r.radius = ofRandom(25, 50) * sizeMultiplier; // Set random size, scaled by level

		// Spawn rocks in a circle around the player
		float angle = ofRandom(TWO_PI); // Random angle (0 to 2π radians)
		float dist = ofRandom(300, 600); // Random X distance close to player

		float offsetX = cos(angle) * dist; // Calculate X offset using cosine
		float offsetZ = sin(angle) * dist; // Calculate Z offset using sine

		// Set rock's initial position
		r.position.set(
			playerPos.x + offsetX, // X: player position + horizontal offset
			playerPos.y + ofRandom(500, 700), // Y: spawn above player at random height
			playerPos.z + offsetZ); // Z: player position + depth offset

		r.velocity.set(0, 0, 0); // Initialize with zero velocity
		r.active = true; // Mark rock as active (visible and collidable)
		rocks.push_back(r); // Add rock to the collection

		// Log spawn details for debugging, issues with rocks not spawning or spawning away from player/under terrain
		ofLogNotice() << " Rock spawned at: " << r.position
					  << " | Player at: " << playerPos
					  << " | Distance: " << sqrt(offsetX * offsetX + offsetZ * offsetZ); 
	}

	
	for (auto & r : rocks) {
		if (!r.active) continue;

		
		r.velocity.y -= 0.05f * speedMultiplier; // Gravity of rocks

		
		r.velocity.y = ofClamp(r.velocity.y, -4 * speedMultiplier, 0);// Terminal velocity of rocks increases on level up

		// Update position
		r.position += r.velocity;

		// Log position every few frames
		static int logCounter = 0;
		if (logCounter++ % 30 == 0) {
			ofLogNotice() << "Rock falling: Y=" << r.position.y << ", velocity=" << r.velocity.y;
		}

		// Remove rock when it reaches Y=0
		if (r.position.y <= 0) {
			r.active = false;
			ofLogNotice() << "Rock reached Y=0, removed";
		}
	}

	ofLogNotice() << "Active rocks: " << getActiveCount();
}

void RockSystem::draw() {
	ofPushStyle();

	for (auto & r : rocks) {
		if (!r.active) continue;

		ofPushMatrix();
		ofTranslate(r.position);

		// Draw rock with rough texture
		ofSetColor(70, 60, 55); // Dark gray-brown
		ofFill();
		ofDrawSphere(0, 0, 0, r.radius);// Main rock sphere

		for (int i = 0; i < 5; i++) {
			float angle = ofRandom(TWO_PI);
			ofDrawCircle(
				cos(angle) * r.radius * 0.3,
				sin(angle) * r.radius * 0.3,
				0,
				r.radius * ofRandom(0.15, 0.3));
		}

		ofPopMatrix();
	}

	ofPopStyle();
}

bool RockSystem::checkCollision(const ofVec3f & playerPos, float playerRadius) {
	for (auto & r : rocks) {
		if (!r.active) continue;

		// Check distance between player and rock
		float dist = playerPos.distance(r.position);

		// Log if rock is nearby
		if (dist < 500) {
			ofLogNotice() << "Rock nearby! Distance: " << dist
						  << " | Rock Y: " << r.position.y
						  << " | Player Y: " << playerPos.y;
		}

		if (dist < playerRadius + r.radius) {
			r.active = false;
			ofLogNotice() << "★★★ COLLISION! ★★★ Distance: " << dist;
			return true;
		}
	}
	return false;
}

int RockSystem::getActiveCount() const {
	int count = 0;
	for (const auto & r : rocks) {
		if (r.active) count++;
	}
	return count;
}
