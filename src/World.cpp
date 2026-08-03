#include "ofMain.h"
#include "World.h"
#include "ofAppGLFWWindow.h"
#include "Rock.h"
#include "Player.h"

void World::setup() {
	cols = 300;
	rows = 300;
	scale = 40;

	terrain.resize(rows, vector<float>(cols));

	float peakHeight = scale * 55;
	float cx = cols / 2;
	float cy = rows / 2;
	float maxDist = sqrt(cx * cx + cy * cy);
	float plateauRadius = maxDist * 0.04f;
	float plateauBlend = maxDist * 0.05f;

	// Heightmap
	for (int y = 0; y < rows; y++) {
		for (int x = 0; x < cols; x++) {
			float dx = x - cx;
			float dy = y - cy;
			float d = sqrt(dx * dx + dy * dy);

			float base = peakHeight * pow(1 - d / maxDist, 3);

			// --- Flat top for peak platform
			if (d < plateauRadius + plateauBlend) {

				float t = ofMap(d, plateauRadius, plateauRadius + plateauBlend, 0.0f, 1.0f, true);

				base = ofLerp(peakHeight, base, t);
			}

			// --- Noise (reduced near summit)
			float noise = ofNoise(x * 0.08, y * 0.08) * 60 + ofNoise(x * 0.2, y * 0.2) * 20;
			noise *= ofMap(d, 0, plateauRadius * 2, 0.2, 1.0, true);

			float h = base + noise;

			float edgeDist = ofMin(
				ofMin(x, cols - x - 1),
				ofMin(y, rows - y - 1));

			float edgeFade = ofClamp(edgeDist / 30.0f, 0, 1);
			h *= edgeFade;
		

			terrain[y][x] = max(h, 0.0f);
		}
	}

	mountain.clear();
	mountain.setMode(OF_PRIMITIVE_TRIANGLES);

	for (int y = 0; y < rows - 1; y++) {
		for (int x = 0; x < cols - 1; x++) {
			ofVec3f v1(x * scale, terrain[y][x], y * scale);
			ofVec3f v2((x + 1) * scale, terrain[y][x + 1], y * scale);
			ofVec3f v3(x * scale, terrain[y + 1][x], (y + 1) * scale);
			ofVec3f v4((x + 1) * scale, terrain[y + 1][x + 1], (y + 1) * scale);

			// Triangle 1
			mountain.addVertex(v1);
			mountain.addVertex(v2);
			mountain.addVertex(v3);

			mountain.addColor(colorForHeight(terrain[y][x]));
			mountain.addColor(colorForHeight(terrain[y][x + 1]));
			mountain.addColor(colorForHeight(terrain[y + 1][x]));

			// Triangle 2
			mountain.addVertex(v2);
			mountain.addVertex(v4);
			mountain.addVertex(v3);

			mountain.addColor(colorForHeight(terrain[y][x + 1]));
			mountain.addColor(colorForHeight(terrain[y + 1][x + 1]));
			mountain.addColor(colorForHeight(terrain[y + 1][x]));
		}
	}

	computeNormals(mountain);


	material.setDiffuseColor(ofColor(200));
	material.setSpecularColor(ofColor(255));
	material.setShininess(30);

	groundY = 0;

	groundPlane.set(
		cols * scale * 3,
		rows * scale * 3,
		2,
		2);

	groundPlane.rotateDeg(-90, 1, 0, 0);
	groundPlane.setPosition(0, groundY, 0);

	
	grassMesh.clear(); // clear previous frame
	grassMesh.setMode(OF_PRIMITIVE_LINES); // Primitive lines for blades of grass
	int step = 6; // spacing between grass blades

	for (int y = 0; y < rows; y += step) {
		for (int x = 0; x < cols; x += step) {
			float h = terrain[y][x];

			if (h < scale * 25) {
				GrassBlade g;
				g.base.set(
					x * scale,
					h,
					y * scale);
				g.height = ofRandom(30, 60);
				g.bend = ofRandom(5, 20);
				grass.push_back(g);
			}
		}
	}

	rock.setup(ofVec3f(cols * scale * 0.5f, 1500, rows * scale * 0.5f));

	// Set goal at the peak (center, highest point)
	float peakTerrainHeight = terrain[(int)cy][(int)cx];
	goalPosition.set(0, peakTerrainHeight + 50, 0); // World space (centered)
	ofLogNotice() << "Goal positioned at: " << goalPosition;
}

void World::update() {
}

void World::draw() {
	// --- Ground plane
	ofPushStyle();
	ofSetColor(34, 139, 34);
	groundPlane.draw();
	ofPopStyle();

	ofPushMatrix();
	ofTranslate(-cols * scale / 2, 0, -rows * scale / 2);

	// --- Terrain
	mountain.draw();

	// --- Grass
	grassMesh.clear();
	float time = ofGetElapsedTimef();
	int steps = 5;

	for (auto & g : grass) {
		float wind = sin(time + g.base.x * 0.02f) * g.bend;
		ofVec3f p0 = g.base + ofVec3f(0, 0.5f, 0);
		ofVec3f p1 = g.base + ofVec3f(wind * 0.3f, g.height * 0.6f, 0);
		ofVec3f p2 = g.base + ofVec3f(wind, g.height, 0);

		for (int i = 0; i < steps; i++) {
			float t1 = float(i) / steps;
			float t2 = float(i + 1) / steps;
			ofVec3f v1 = (1 - t1) * (1 - t1) * p0 + 2 * (1 - t1) * t1 * p1 + t1 * t1 * p2;
			ofVec3f v2 = (1 - t2) * (1 - t2) * p0 + 2 * (1 - t2) * t2 * p1 + t2 * t2 * p2;
			ofColor c1 = g.baseCol.getLerped(g.tipCol, t1);
			ofColor c2 = g.baseCol.getLerped(g.tipCol, t2);
			grassMesh.addVertex(v1);
			grassMesh.addColor(c1);
			grassMesh.addVertex(v2);
			grassMesh.addColor(c2);
		}
	}

	grassMesh.draw();

	ofPopMatrix();
	rock.draw();

	// Draw goal at peak (golden glowing sphere)
	ofPushStyle();
	ofSetColor(255, 215, 0); // Gold
	ofFill();
	ofDrawSphere(goalPosition, goalRadius);


	ofNoFill();
	float pulse = sin(ofGetElapsedTimef() * 3) * 20 + 30;
	ofSetColor(255, 215, 0, 150);
	ofDrawSphere(goalPosition, goalRadius + pulse);
	ofPopStyle();
}

bool World::checkGoalCollision(const ofVec3f & playerPos, float playerRadius) {
	float dist = playerPos.distance(goalPosition);
	return (dist < goalRadius + playerRadius);
}

ofColor World::colorForHeight(float h) {
	if (h > 750)
		return ofColor(245);
	else if (h > 225)
		return ofColor(120, 120, 120);
	else
		return ofColor(34, 139, 34);
}

void World::computeNormals(ofMesh & mesh) {
	vector<ofVec3f> normals(mesh.getNumVertices(), ofVec3f(0, 0, 0));

	for (int i = 0; i < mesh.getNumIndices(); i += 3) {
		int ia = mesh.getIndex(i);
		int ib = mesh.getIndex(i + 1);
		int ic = mesh.getIndex(i + 2);

		ofVec3f a = mesh.getVertex(ia);
		ofVec3f b = mesh.getVertex(ib);
		ofVec3f c = mesh.getVertex(ic);

		ofVec3f normal = (b - a).cross(c - a).normalize();

		normals[ia] += normal;
		normals[ib] += normal;
		normals[ic] += normal;
	}

	mesh.clearNormals();
	for (auto & n : normals) {
		mesh.addNormal(n.normalize());
	}
}

void World::updateRocks(const ofVec3f & playerPos, int level) {
	rock.update(this, playerPos, level);
}

float World::getHeightAt(float worldX, float worldZ){

	float halfW = cols * scale * 0.5f;
	float halfH = rows * scale * 0.5f;

	int x = (worldX + halfW) / scale;
	int z = (worldZ + halfH) / scale;

	x = ofClamp(x, 0, cols - 1);
	z = ofClamp(z, 0, rows - 1);

	float height = terrain[z][x];

	static int debugCount = 0;
	if (debugCount++ % 120 == 0) {
		ofLogNotice() << "getHeightAt(" << worldX << ", " << worldZ << ")"
					  << " -> grid[" << z << "][" << x << "]"
					  << " = " << height
					  << " | halfW=" << halfW << ", halfH=" << halfH;
	}

	return height;
}

float World::getHalfWidth() const {
	return cols * scale * 0.5f;
}

float World::getHalfDepth() const {
	return rows * scale * 0.5f;
}

RockSystem & World::getRocks() {
	return rock;
}
