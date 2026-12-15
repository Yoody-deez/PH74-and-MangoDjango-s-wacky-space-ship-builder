#include "texture.h"
#include <iostream>
#include <cstring>
#include <SDL3/SDL.h>
#include <glad/gl.h>


Texture::Texture(const std::string& path, bool pixelArt = false, bool repeat = false)
		: Resource(path), id(0), width(0), height(0) {
		SDL_Surface* surface = SDL_LoadSurface(path.c_str());
		if (!surface) {
				std::cerr << "Erreur de chargement d'image (" << path << "): " << SDL_GetError() << std::endl;
				return;
		}

		SDL_Surface* formattedSurface = SDL_ConvertSurface(surface, SDL_PIXELFORMAT_RGBA32);
		SDL_DestroySurface(surface);

		if (!formattedSurface) {
				std::cerr << "Erreur lors de la conversion de la surface (" << path << "): " << SDL_GetError() << std::endl;
				return;
		}

		width = formattedSurface->w;
		height = formattedSurface->h;

		int pitch = formattedSurface->pitch;
		void* pixels = formattedSurface->pixels;

		char* tempRow = new char[pitch];
		char* row1 = (char*)pixels;
		char* row2 = (char*)pixels + (height - 1) * pitch;

		for (int i = 0; i < height / 2; ++i) {
				std::memcpy(tempRow, row1, pitch);
				std::memcpy(row1, row2, pitch);
				std::memcpy(row2, tempRow, pitch);

				row1 += pitch;
				row2 -= pitch;
		}
		delete[] tempRow;

		glGenTextures(1, &id);
		glBindTexture(GL_TEXTURE_2D, id);

		GLint wrapMode = repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE;
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapMode);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapMode);

		GLint filter = pixelArt ? GL_NEAREST : GL_LINEAR;
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);

		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, formattedSurface->pixels);

		SDL_DestroySurface(formattedSurface);
}

Texture::Texture(unsigned int existingId, int w, int h)
		: Resource("glyph"), id(existingId), width(w), height(h) {}

Texture::~Texture() {
		if (id != 0) {
				glDeleteTextures(1, &id);
		}
}

void Texture::bind() const { glBindTexture(GL_TEXTURE_2D, id); }
void Texture::unbind() const { glBindTexture(GL_TEXTURE_2D, 0); }

unsigned int Texture::getId() const { return id; }
int Texture::getWidth() const { return width; }
int Texture::getHeight() const { return height; }