#include "../../build/shaders/shader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <glad/gl.h>

Shader::Shader(const string& path, GLenum shaderType) : id(0) {
		string code;
		ifstream file;
		file.exceptions(ifstream::failbit | ifstream::badbit);
		try {
				file.open(path);
				stringstream stream;
				stream << file.rdbuf();
				file.close();
				code = stream.str();
		} catch (ifstream::failure& e) {
				cerr << "ERREUR::SHADER::FICHIER_INTROUVABLE : " << path << endl;
		}
		const char* shaderCode = code.c_str();

		id = glCreateShader(shaderType);
		glShaderSource(id, 1, &shaderCode, NULL);
}

Shader::~Shader() {
		if (id != 0) {
				glDeleteShader(id);
		}
}

bool Shader::compile() {
		glCompileShader(id);
		int success;
		char infoLog[512];
		glGetShaderiv(id, GL_COMPILE_STATUS, &success);
		if (!success) {
				glGetShaderInfoLog(id, 512, NULL, infoLog);
				cerr << "ERREUR::SHADER::COMPILATION_ECHOUEE\n" << infoLog << endl;
				return false;
		}
		return true;
}

unsigned int Shader::getId() const { return id; }