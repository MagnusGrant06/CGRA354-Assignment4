
#pragma once

#include <iostream>
// glm
#include <glm/glm.hpp>

// project
#include "ray.hpp"
#include "scene.hpp"


class Shape {
public:
	virtual RayIntersection intersect(const Ray &ray) = 0;
};


class AABB : public Shape {
private:
	glm::vec3 m_center;
	glm::vec3 m_halfsize;

public:
	AABB(const glm::vec3 &c, float hs) : m_center(c), m_halfsize(hs) { }
	AABB(const glm::vec3 &c, const glm::vec3 &hs) : m_center(c), m_halfsize(hs) { }
	virtual RayIntersection intersect(const Ray &ray) override;
};


class Sphere : public Shape {
private:
	glm::vec3 m_center;
	float m_radius;

public:
	Sphere(const glm::vec3 &c, float radius) : m_center(c), m_radius(radius) { }
	virtual RayIntersection intersect(const Ray &ray) override;
};

//-------------------------------------------------------------
// [Assignment 4] :
// Implement the following additional Shapes :
// - Plane
// - Disk
// - Triangle
// Follow the pattern shown by AABB and Sphere for implementing
// a class that subclasses Shape making sure that you implement
// the intersect method for each new Shape.
//-------------------------------------------------------------

// YOUR CODE GOES HERE
// ...

class Plane : public Shape {
private:
	glm::vec3 m_center;
	glm::vec3 normal;

public:
	Plane(const glm::vec3& c, const glm::vec3& n) : m_center(c), normal(n) {}
	virtual RayIntersection intersect(const Ray& ray) override;
};

class Disk : public Plane {
private:
	glm::vec3 m_center;
	glm::vec3 normal;
	float m_radius;

public:
	Disk(const glm::vec3& c, const glm::vec3& n, float radius) : Plane(c,n), m_center(c), m_radius(radius) {}
	virtual RayIntersection intersect(const Ray& ray) override;
};

class Triangle : public Plane {
private:
	glm::vec3 vertex1;
	glm::vec3 vertex2;
	glm::vec3 vertex3;

public:
	Triangle(const glm::vec3& v1, const glm::vec3& v2, const glm::vec3& v3) :
		Plane(v1, glm::normalize(glm::cross((v2 - v1), (v3 - v1)))),
		vertex1(v1),
		vertex2(v2), 
		vertex3(v3) {
		std::cout <<"normal of plane int rtrialagn" <<  glm::normalize(glm::cross((v2 - v1), (v3 - v1))).x << glm::normalize(glm::cross((v2 - v1), (v3 - v1))).y << glm::normalize(glm::cross((v2 - v1), (v3 - v1))).z << std::endl;
		std::cout << "normal of plane v1" << v1.x << v1.y << v1.z << std::endl;
	}
	virtual RayIntersection intersect(const Ray& ray) override;
};
