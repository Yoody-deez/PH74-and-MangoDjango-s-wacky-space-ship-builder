#pragma once
#include <SDL3/SDL.h>

using namespace std;

class ContextGL {
private:
    SDL_GLContext m_context = nullptr;

    ContextGL() = default;

public:
    ~ContextGL();

    ContextGL(const ContextGL&) = delete;
    ContextGL& operator=(const ContextGL&) = delete;

    static ContextGL& getInstance();

    bool init(SDL_Window* masterWindow);

    void shutdown();

    SDL_GLContext getGLContext() const;
};