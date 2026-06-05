
// glm
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtc/random.hpp>
#include <glm/gtx/quaternion.hpp>

// std
#include <random>

// project
#include "scene.hpp"
#include "shape.hpp"
#include "light.hpp"
#include "material.hpp"
#include "path_tracer.hpp"


using namespace std;
using namespace glm;


vec3 SimplePathTracer::sampleRay(const Ray &ray, int) {
	// intersect ray with the scene
	RayIntersection intersect = m_scene->intersect(ray);

	// if ray hit something
	if (intersect.m_valid) {

		// simple grey shape shading
		float f = abs(dot(-ray.direction, intersect.m_normal));
		vec3 grey(0.5, 0.5, 0.5);
		return mix(grey / 2.0f, grey, f);
	}

	// no intersection - return background color
	return { 0.3f, 0.3f, 0.4f };
}



vec3 CorePathTracer::sampleRay(const Ray &ray, int) {
	//-------------------------------------------------------------
	// [Assignment 4] :
	// Implement a PathTracer that calculates the ambient, diffuse
	// and specular, for the given ray in the scene, using the 
	// Phong lighting model. Give special consideration to objects
	// that occluded from direct lighting (shadow rays). You do
	// not need to use the depth argument for this implementation.
	//-------------------------------------------------------------

	// YOUR CODE GOES HERE
	// ...

	// no intersection - return background color

	RayIntersection intersect = m_scene->intersect(ray);
	if(!intersect.m_valid) return { 0.3f, 0.3f, 0.4f };

	glm::vec3 total_ambient = glm::vec3(0.0f);
	glm::vec3 total_diffuse = glm::vec3(0.0f);
	glm::vec3 total_specular = glm::vec3(0.0f);

	Material* obj_material = intersect.m_material;


	//loop through lights and iteratively add their color effect onto each object using phong shader
	for (std::shared_ptr<Light> light : m_scene->lights()) {

		glm::vec3 approx_ambient = obj_material->diffuse() * light->ambience();

		glm::vec3 normal = intersect.m_normal;
		glm::vec position = intersect.m_position;
		glm::vec3 light_dir = glm::normalize(-light->incidentDirection(position));

		//create shadows by ignoring diffuse and specular if occluded
		if (light->occluded(m_scene, position + normal * 0.001f)) {
			total_ambient += approx_ambient;
			continue;
		}

		//phong shader to calculate color
		float diff = std::max(glm::dot(normal, light_dir), 0.0f);
		total_diffuse += diff * obj_material->diffuse();

		glm::vec3 reflection_dir = glm::reflect(-light_dir, normal);
		glm::vec3 view_dir = glm::normalize(-ray.direction);

		float spec = std::pow(std::max(glm::dot(view_dir, reflection_dir), 0.0f), obj_material->shininess());
		total_specular += spec * obj_material->specular();

		total_ambient += approx_ambient;
	}

	return total_ambient + total_diffuse + total_specular;

	
}



vec3 CompletionPathTracer::sampleRay(const Ray &ray, int depth) {
	//-------------------------------------------------------------
	// [Assignment 4] :
	// Using the same requirements for the CorePathTracer add in 
	// a recursive element to calculate perfect specular reflection.
	// That is compute the reflection ray off your intersection and
	// sample a ray in that direction, using the result to additionally
	// light your object. To make this more realistic you may weight
	// the incoming light by the (1 - (1/shininess)).
	//-------------------------------------------------------------

	// YOUR CODE GOES HERE
	// ...

	// no intersection - return background color
	RayIntersection intersect = m_scene->intersect(ray);
	glm::vec3 color(0.3f, 0.3f, 0.4f);

	//early exits based on non-intersections and max depth of recursion
	if (!intersect.m_valid) return { color };
	if (depth <= 0) return color;

	glm::vec3 total_ambient = glm::vec3(0.0f);
	glm::vec3 total_diffuse = glm::vec3(0.0f);
	glm::vec3 total_specular = glm::vec3(0.0f);

	Material* obj_material = intersect.m_material;

	//iteratively add lights effects on object, same as core using phong shading
	for (std::shared_ptr<Light> light : m_scene->lights()) {

		glm::vec3 approx_ambient = obj_material->diffuse() * light->ambience();

		glm::vec3 normal = intersect.m_normal;
		glm::vec position = intersect.m_position;
		glm::vec3 light_dir = glm::normalize(-light->incidentDirection(position));

		if (light->occluded(m_scene, position + normal * 0.001f)) {
			total_ambient += approx_ambient;
			continue;
		}

		float diff = std::max(glm::dot(normal, light_dir), 0.0f);
		total_diffuse += diff * obj_material->diffuse();

		glm::vec3 reflection_dir = glm::reflect(-light_dir, normal);
		glm::vec3 view_dir = glm::normalize(-ray.direction);

		float base_spec = std::pow(std::max(glm::dot(view_dir, reflection_dir), 0.0f), obj_material->shininess());
		total_specular += base_spec * obj_material->specular();

		total_ambient += approx_ambient;
	}

	//ray tracing part to add on to specular effect to give color of reflections onto shiny objects
	glm::vec3 view_dir = glm::normalize(-ray.direction);
	glm::vec3 reflection_dir = glm::reflect(-view_dir, intersect.m_normal);

	//recursive call to keep bouncing rays to get realistic reflections
	glm::vec3 spec = sampleRay(Ray(intersect.m_position + 0.001f * intersect.m_normal, reflection_dir), depth - 1);
	total_specular += spec * (1.f- 1.f/(obj_material->shininess()));


	color = total_ambient + total_diffuse + total_specular;
	return color;

}

//helper method to calculate a texture material color by converting world coordinates to uv coordinates
glm::vec3 get_texture_color(glm::vec3 normal, const Texture& tex) {
	//convert to spherical coordinates
	float theta = glm::acos(-normal.y);
	float phi = glm::atan(-normal.z, normal.x);

	//convert to uv coordinates to get texture color
	float u = phi / (2 * glm::pi<float>()) + 0.5;
	float v = theta / glm::pi<float>();

	return tex.sample(u, v);
}

vec3 ChallengePathTracer::sampleRay(const Ray &ray, int depth) {
	//-------------------------------------------------------------
	// [Assignment 4] :
	// Implement a PathTracer that calculates the diffuse and 
	// specular, for the given ray in the scene, using the 
	// Phong lighting model. Give special consideration to objects
	// that occluded from direct lighting (shadow rays).
	// Implement support for textured materials (using a texture
	// for the diffuse portion of the material).
	//
	// EXTRA FOR EXPERTS :
	// Additionally implement indirect diffuse and specular instead
	// of using the ambient lighting term.
	// The diffuse is sampled from the surface hemisphere and the
	// specular is sampled from a cone of the phong lobe (which
	// gives a glossy look). For best results you need to normalize
	// the lighting (see http://www.thetenthplanet.de/archives/255)
	//-------------------------------------------------------------

	// YOUR CODE GOES HERE
	// ...

	// no intersection - return background color
	RayIntersection intersect = m_scene->intersect(ray);
	glm::vec3 color(0.3f, 0.3f, 0.4f);
	if (!intersect.m_valid) return { color };
	if (depth <= 0) return color;

	glm::vec3 total_ambient = glm::vec3(0.0f);
	glm::vec3 phong_diffuse = glm::vec3(0.0f);
	glm::vec3 phong_specular = glm::vec3(0.0f);

	glm::vec3 stochastic_diffuse(0.0f);
	glm::vec3 stochastic_specular(0.0f);

	Material* obj_material = intersect.m_material;

	for (std::shared_ptr<Light> light : m_scene->lights()) {

		glm::vec3 approx_ambient = obj_material->diffuse() * light->ambience();

		glm::vec3 normal = intersect.m_normal;
		glm::vec position = intersect.m_position;
		glm::vec3 light_dir = glm::normalize(-light->incidentDirection(position));

		if (light->occluded(m_scene, position + normal * 0.001f)) {
			total_ambient += approx_ambient;
			continue;
		}

		//if textured get texture color else get the normal diffuse color
		glm::vec3 texture_col;
		if (obj_material->texture().m_size.x <= 0 && obj_material->texture().m_size.y <=0) {
			texture_col = obj_material->diffuse();
		}
		else {
			texture_col = get_texture_color(normal, obj_material->texture());

		}

		float diff = std::max(glm::dot(normal, light_dir), 0.0f);
		phong_diffuse += diff * texture_col;

		glm::vec3 reflection_dir = glm::reflect(-light_dir, normal);
		glm::vec3 view_dir = glm::normalize(-ray.direction);

		float base_spec = std::pow(std::max(glm::dot(view_dir, reflection_dir), 0.0f), obj_material->shininess());
		phong_specular += base_spec * obj_material->specular();

		total_ambient += approx_ambient;
	}

	glm::vec3 view_dir = glm::normalize(-ray.direction);

	//calculate stochastic diffuse part
	float diffuse_yaw = diffuse_yaw_distr(rand);
	float diffuse_pitch = diffuse_pitch_distr(rand);

	float reflect_x = sin(radians(diffuse_yaw)) * cos(radians(diffuse_pitch));
	float reflect_z = cos(radians(diffuse_yaw)) * cos(radians(diffuse_pitch));
	float reflect_y = sin(radians(diffuse_yaw));

	glm::vec3 diffuse_reflect_dir(reflect_x, reflect_y, reflect_z);

	//if ray is going back towards object flip it
	if (glm::dot(diffuse_reflect_dir, intersect.m_normal) < 0.0f) {
		diffuse_reflect_dir = -diffuse_reflect_dir;
	}
	//apply cosine to final color calculation to model lighting angle
	float cosine = glm::dot(diffuse_reflect_dir, intersect.m_normal);
	stochastic_diffuse += sampleRay(Ray(intersect.m_position + 0.001f * intersect.m_normal, diffuse_reflect_dir), depth - 1) * cosine;




	glm::vec3 reflection_dir = glm::reflect(-view_dir, intersect.m_normal);

	//calculate pitch for specular component around the normal
	std::uniform_real_distribution<float> spec_pitch_distr(0,
		glm::asin(glm::pow(o_and_one(rand), obj_material->shininess())) / 2);

	float spec_yaw = diffuse_yaw_distr(rand);
	float spec_pitch = spec_pitch_distr(rand);

	float spec_x = sin(radians(spec_yaw)) * cos(radians(spec_pitch));
	float spec_z = cos(radians(spec_yaw)) * cos(radians(spec_pitch));
	float spec_y = sin(radians(spec_yaw));

	glm::vec3 specular_reflect_dir(spec_x, spec_y, spec_z);

	if (glm::dot(specular_reflect_dir, intersect.m_normal) < 0.0f) {
		specular_reflect_dir = -specular_reflect_dir;
	}

	//rotate the secondary ray around the direction of the normal perfect reflection angle
	glm::quat rotate = glm::rotation(intersect.m_normal, reflection_dir);

	specular_reflect_dir = glm::normalize(rotate * specular_reflect_dir);

	stochastic_specular += sampleRay(Ray(intersect.m_position + 0.001f * intersect.m_normal, specular_reflect_dir), depth - 1) * (1.f - 1.f / (obj_material->shininess()));
	
	//weighted sum of terms (weighting of phong parts are done in lighting calculation and are defined in the material)
	glm::vec3 total_diffuse = 0.5f * stochastic_diffuse  + phong_diffuse;
	glm::vec3 total_specular = 0.2f * stochastic_specular + phong_specular;


	color = total_ambient + total_diffuse + total_specular;
	return color;
}