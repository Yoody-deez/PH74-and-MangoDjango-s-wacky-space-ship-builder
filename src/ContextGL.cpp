#include "ContextGL.h"
#include <glad/gl.h>
#include <iostream>

ContextGL::~ContextGL() {
    shutdown();
}

void ContextGL::shutdown() {
    if (m_context) {
        SDL_GL_DestroyContext(m_context);
        m_context = nullptr;
    }
}

ContextGL& ContextGL::getInstance() {
		static ContextGL instance;
		return instance;
}

bool ContextGL::init(SDL_Window* masterWindow) {
		m_context = SDL_GL_CreateContext(masterWindow);
		if (!m_context) {
				cerr << "Erreur de création du contexte GL : " << SDL_GetError() << endl;
				return false;
		}

		if (!gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress)) {
				cerr << "Échec de l'initialisation de GLAD" << endl;
				return false;
		}

		return true;
}

SDL_GLContext ContextGL::getGLContext() const { return m_context; }