#pragma once
#include <string>
#include "resource.h"
#include "stb_truetype.h"

using namespace std;

class Font : public Resource {
private:
    unsigned char* ttfBuffer;
    stbtt_fontinfo fontInfo;
    stbtt_bakedchar cdata[224];
    unsigned int atlasTextureID;
    int atlasWidth;
    int atlasHeight;

public:
    Font(const string& path);

    ~Font() override;

    void bindAtlas() const;

    void unbindAtlas() const;

    const stbtt_bakedchar* getBakedChars() const;

    bool isLoaded() const;
};