#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {

	ofSetFrameRate(25);
	ofSetWindowTitle("openFrameworks");

	ofBackground(39);
	ofSetLineWidth(1.5);
	ofEnableDepthTest();

	this->frame.setMode(ofPrimitiveMode::OF_PRIMITIVE_LINES);
}

//--------------------------------------------------------------
void ofApp::update() {

	ofSeedRandom(39);

	this->face.clear();
	this->frame.clear();

	int span = 10;
	int len = 50;
	ofColor face_color(0);
	ofColor line_color(255);

	glm::highp_mat4 rotation, twist;
	for (auto i = 0; i < 8; i++) {

		int z = ofMap(ofNoise(i * 0.4 + ofGetFrameNum() * 0.01), 0, 1, 0, 150);

		for (auto x = -len * 0.125; x <= len * 0.125; x += span) {

			for (auto y = -len * 8; y <= len * 8; y += span) {

				float angle = PI * 0.125 * i * 1.5;
				rotation = glm::rotate(glm::mat4(), angle, glm::vec3(0, 1, 0));

				auto index = this->face.getNumVertices();
				vector<glm::vec3> vertices;

				vertices.push_back(glm::vec4(x - span * 0.5, y - span * 0.5, z, 0) * rotation);
				vertices.push_back(glm::vec4(x + span * 0.5, y - span * 0.5, z, 0) * rotation);
				vertices.push_back(glm::vec4(x + span * 0.5, y + span * 0.5, z, 0) * rotation);
				vertices.push_back(glm::vec4(x - span * 0.5, y + span * 0.5, z, 0) * rotation);

				for (auto& vertex : vertices) {

					float deg = vertex.y + ofGetFrameNum() * 5;
					twist = glm::rotate(glm::mat4(), deg * (float)DEG_TO_RAD, glm::vec3(0, 1, 0));

					vertex = glm::vec4(vertex, 0) * twist;
				}

				this->face.addVertices(vertices);

				this->face.addIndex(index + 0); this->face.addIndex(index + 1); this->face.addIndex(index + 2);
				this->face.addIndex(index + 0); this->face.addIndex(index + 2); this->face.addIndex(index + 3);

				this->face.addColor(face_color);
				this->face.addColor(face_color);
				this->face.addColor(face_color);
				this->face.addColor(face_color);

				if (x == -len * 0.125) {

					this->frame.addVertex(vertices[0]);
					this->frame.addVertex(vertices[3]);

					this->frame.addColor(line_color);
					this->frame.addColor(line_color);

					this->frame.addIndex(this->frame.getNumVertices() - 1);
					this->frame.addIndex(this->frame.getNumVertices() - 2);
				}

				if (x >= len * 0.125 - span) {

					this->frame.addVertex(vertices[1]);
					this->frame.addVertex(vertices[2]);

					this->frame.addColor(line_color);
					this->frame.addColor(line_color);

					this->frame.addIndex(this->frame.getNumVertices() - 1);
					this->frame.addIndex(this->frame.getNumVertices() - 2);
				}
			}
		}
	}
}

//--------------------------------------------------------------
void ofApp::draw() {

	this->cam.begin();

	this->frame.drawWireframe();
	this->face.draw();

	this->cam.end();

	/*
	int start = 300;
	if (ofGetFrameNum() > start) {

		ostringstream os;
		os << setw(4) << setfill('0') << ofGetFrameNum() - start;
		ofImage image;
		image.grabScreen(0, 0, ofGetWidth(), ofGetHeight());
		image.saveImage("image/cap/img_" + os.str() + ".jpg");
		if (ofGetFrameNum() - start >= 25 * 20) {

			std::exit(1);
		}
	}
	*/
}

//--------------------------------------------------------------
int main() {

	ofSetupOpenGL(720, 720, OF_WINDOW);
	ofRunApp(new ofApp());
}