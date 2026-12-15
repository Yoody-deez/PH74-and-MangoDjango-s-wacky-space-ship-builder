#include "shaderProgram.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <glad/gl.h>

ShaderProgram::ShaderProgram() : id(0) {
		id = glCreateProgram();
}

ShaderProgram::~ShaderProgram() {
		if (id != 0) {
				glDeleteProgram(id);
		}
}

void ShaderProgram::attach(Shader* shader) {
		if (shader) {
				glAttachShader(id, shader->getId());
		}
}

bool ShaderProgram::link() {
		glLinkProgram(id);
		int success;
		char infoLog[512];
		glGetProgramiv(id, GL_LINK_STATUS, &success);
		if (!success) {
				glGetProgramInfoLog(id, 512, NULL, infoLog);
				cerr << "ERREUR::SHADER::PROGRAMME::LINK_ECHOE\n" << infoLog << endl;
				return false;
		}
		return true;
}

void ShaderProgram::use() {
		glUseProgram(id);
}

int ShaderProgram::getUniformLocation(const string& name) const {
		return glGetUniformLocation(id, name.c_str());
}

bool ShaderProgram::saveBinary(const string& path) {
		GLint length = 0;
		glGetProgramiv(id, GL_PROGRAM_BINARY_LENGTH, &length);
		if (length <= 0) {
				cerr << "ERREUR::SHADER::BINARY : Taille du binaire invalide." << endl;
				return false;
		}

		vector<unsigned char> buffer(length);
		GLenum binaryFormat = 0;
		glGetProgramBinary(id, length, NULL, &binaryFormat, buffer.data());

		ofstream file(path, ios::binary);
		if (!file.is_open()) {
				cerr << "ERREUR::SHADER::BINARY : Impossible d'ouvrir le fichier en écriture : " << path << endl;
				return false;
		}

		file.write(reinterpret_cast<const char*>(&binaryFormat), sizeof(binaryFormat));
		file.write(reinterpret_cast<char*>(buffer.data()), length);
		file.close();

		return true;
}

bool ShaderProgram::loadBinary(const string& path) {
		ifstream file(path, ios::binary);
		if (!file.is_open()) {
				return false;
		}

		GLenum binaryFormat;
		file.read(reinterpret_cast<char*>(&binaryFormat), sizeof(binaryFormat));

		file.seekg(0, ios::end);
		streamsize length = file.tellg();
		file.seekg(sizeof(binaryFormat), ios::beg);

		streamsize dataLength = length - sizeof(binaryFormat);
		vector<unsigned char> buffer(dataLength);
		file.read(reinterpret_cast<char*>(buffer.data()), dataLength);
		file.close();

		glProgramBinary(id, binaryFormat, buffer.data(), dataLength);

		GLint success = 0;
		glGetProgramiv(id, GL_LINK_STATUS, &success);
		if (!success) {
				char infoLog[512];
				glGetProgramInfoLog(id, 512, NULL, infoLog);
				cerr << "ERREUR::SHADER::BINARY::LOAD_ECHOE\n" << infoLog << endl;
				return false;
		}

		return true;
}

unsigned int ShaderProgram::getId() const { return id; }