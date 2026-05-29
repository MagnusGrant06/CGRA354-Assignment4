
#include <iostream>

// glm
#include <glm/gtc/matrix_transform.hpp>

// project
#include "camera.hpp"
#include "opengl.hpp"


using namespace std;
using namespace glm;


void Camera::setPositionOrientation(const vec3 &pos, float yaw, float pitch) {
	m_position = pos;
	m_yaw = yaw;
	m_pitch = pitch;

	// update rotation matrix (based on yaw and pitch)
	m_rotation = rotate(mat4(1), m_yaw, vec3(0, 1, 0)) * rotate(mat4(1), m_pitch, vec3(1, 0, 0));
}


Ray Camera::generateRay(const vec2 &pixel) {
	//-------------------------------------------------------------
	// [Assignment 4] :
	// Generate a ray in the scene using the camera position,
	// rotation field of view on the y axis (fovy) and the image
	// size. The pixel is given in image coordinates [0, imagesize]
	// This COULD be done by first creating the ray in ViewSpace
	// then transforming it by the position and rotation to get
	// it into worldspace.
	//-------------------------------------------------------------
	

	// YOUR CODE GOES HERE
	// ...


	vec2 ndc = glm::vec2(2.0f, 2.0f) * (pixel / m_image_size) - glm::vec2(1.0f);

	float aspect_ratio = float(m_image_size.x) / float(m_image_size.y);

	float py = tan(m_fovy / 2.0f);
	float px = py * aspect_ratio;

	glm::vec3 d = glm::vec3(ndc * glm::vec2(px, py), -1.0f);

	d = glm::mat3(m_rotation)*d;
	d = glm::normalize(d);
	
	return Ray(m_position,d);
}
