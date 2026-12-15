#pragma once
#include <glad/gl.h>
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <cstddef>
#include <utility>

using namespace std;

struct Vertex {
    float position[3];
    float texCoords[2];
    float normal[3];
};

class Mesh {
private:
    GLuint VAO = 0, VBO = 0;
    int vertexCount = 0;
    vector<Vertex> rawVertices;

    void uploadToGPU(const vector<Vertex>& vertices);

public:
    Mesh();

    explicit Mesh(const string& path);

    static Mesh makeQuad(float halfSize, float uvRepeat);

    Mesh(Mesh&& other) noexcept;

    Mesh& operator=(Mesh&& other) noexcept;

    const vector<Vertex>& getVertices() const;

    void draw() const;

    ~Mesh();
};