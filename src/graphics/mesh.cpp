#include "mesh.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstddef>
#include <utility>


void Mesh::uploadToGPU(const vector<Vertex>& vertices) {
		rawVertices = vertices;
		vertexCount = static_cast<int>(vertices.size());
		if (vertices.empty()) return;

		glGenVertexArrays(1, &VAO);
		glGenBuffers(1, &VBO);

		glBindVertexArray(VAO);
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
		glEnableVertexAttribArray(0);

		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoords));
		glEnableVertexAttribArray(1);

		glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
		glEnableVertexAttribArray(2);

		glBindVertexArray(0);
}

Mesh::Mesh() = default;

explicit Mesh::Mesh(const string& path) {
		vector<Vertex> vertices;
		ifstream file(path);
		if (!file.is_open()) {
				cerr << "[MESH] Impossible d'ouvrir le fichier OBJ : " << path << endl;
				return;
		}

		vector<float> temp_positions;
		vector<float> temp_texcoords;
		vector<float> temp_normals;

		string line;
		while (getline(file, line)) {
				stringstream ss(line);
				string prefix;
				ss >> prefix;

				if (prefix == "v") {
						float x, y, z;
						ss >> x >> y >> z;
						temp_positions.insert(temp_positions.end(), {x, y, z});
				} else if (prefix == "vt") {
						float u, v;
						ss >> u >> v;
						temp_texcoords.insert(temp_texcoords.end(), {u, v});
				} else if (prefix == "vn") {
						float nx, ny, nz;
						ss >> nx >> ny >> nz;
						temp_normals.insert(temp_normals.end(), {nx, ny, nz});
				} else if (prefix == "f") {
						string vertexStr;
						for (int i = 0; i < 3; ++i) {
								ss >> vertexStr;
								stringstream vss(vertexStr);
								string indexStr;
								int pIdx = 0, tIdx = 0, nIdx = 0;

								if (getline(vss, indexStr, '/') && !indexStr.empty()) pIdx = stoi(indexStr);
								if (getline(vss, indexStr, '/') && !indexStr.empty()) tIdx = stoi(indexStr);
								if (getline(vss, indexStr) && !indexStr.empty()) nIdx = stoi(indexStr);

								Vertex vert = {};
								if (pIdx > 0) {
										int idx = (pIdx - 1) * 3;
										vert.position[0] = temp_positions[idx];
										vert.position[1] = temp_positions[idx + 1];
										vert.position[2] = temp_positions[idx + 2];
								}
								if (tIdx > 0) {
										int idx = (tIdx - 1) * 2;
										vert.texCoords[0] = temp_texcoords[idx];
										vert.texCoords[1] = temp_texcoords[idx + 1];
								}
								if (nIdx > 0) {
										int idx = (nIdx - 1) * 3;
										vert.normal[0] = temp_normals[idx];
										vert.normal[1] = temp_normals[idx + 1];
										vert.normal[2] = temp_normals[idx + 2];
								}
								vertices.push_back(vert);
						}
				}
		}

		uploadToGPU(vertices);
}

Mesh Mesh::makeQuad(float halfSize, float uvRepeat) {
		Mesh m;
		float n[3] = {0.0f, 1.0f, 0.0f};
		vector<Vertex> vertices = {
				{{-halfSize, 0.0f, -halfSize}, {0.0f,     0.0f},     {n[0], n[1], n[2]}},
				{{-halfSize, 0.0f,  halfSize}, {0.0f,     uvRepeat}, {n[0], n[1], n[2]}},
				{{ halfSize, 0.0f,  halfSize}, {uvRepeat, uvRepeat}, {n[0], n[1], n[2]}},

				{{-halfSize, 0.0f, -halfSize}, {0.0f,     0.0f},     {n[0], n[1], n[2]}},
				{{ halfSize, 0.0f,  halfSize}, {uvRepeat, uvRepeat}, {n[0], n[1], n[2]}},
				{{ halfSize, 0.0f, -halfSize}, {uvRepeat, 0.0f},     {n[0], n[1], n[2]}}
		};

		m.uploadToGPU(vertices);
		return m;
}

Mesh::Mesh(Mesh&& other) noexcept
		: VAO(other.VAO), VBO(other.VBO), vertexCount(other.vertexCount), rawVertices(move(other.rawVertices)) {
		other.VAO = 0;
		other.VBO = 0;
		other.vertexCount = 0;
}

Mesh& Mesh::operator=(Mesh&& other) noexcept {
		if (this != &other) {
				if (VBO != 0) glDeleteBuffers(1, &VBO);
				if (VAO != 0) glDeleteVertexArrays(1, &VAO);

				VAO = other.VAO;
				VBO = other.VBO;
				vertexCount = other.vertexCount;
				rawVertices = move(other.rawVertices);

				other.VAO = 0;
				other.VBO = 0;
				other.vertexCount = 0;
		}
		return *this;
}

const vector<Vertex>& Mesh::getVertices() const { return rawVertices; }

void Mesh::draw() const {
		if (VAO == 0) return;
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, vertexCount);
		glBindVertexArray(0);
}

Mesh::~Mesh() {
		if (VBO != 0) glDeleteBuffers(1, &VBO);
		if (VAO != 0) glDeleteVertexArrays(1, &VAO);
}