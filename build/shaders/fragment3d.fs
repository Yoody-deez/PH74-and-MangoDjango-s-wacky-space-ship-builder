#version 460 core

in vec2 TexCoord;
out vec4 FragColor;

uniform sampler2D uTexture;
uniform vec3 uColor;
uniform bool uUseTexture;

void main()
{
    vec3 baseColor = vec3(1.0);
    float alpha = 1.0;

    if (uUseTexture) {
        vec4 texColor = texture(uTexture, TexCoord);
        baseColor = texColor.rgb;
        alpha = texColor.a;
    }

    FragColor = vec4(baseColor * uColor, alpha);
}