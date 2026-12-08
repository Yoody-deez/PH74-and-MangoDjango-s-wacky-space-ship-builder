#pragma once
#include "vector3.h"
#include "mesh.h"
#include "texture.h"

class Platform
{
private:
	Vector3 position;
	Vector3 size;
	texture texture;
	Mesh mesh;
public:
	Platform(/* args */);
	~Platform();
};