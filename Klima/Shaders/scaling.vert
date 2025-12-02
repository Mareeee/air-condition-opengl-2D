#version 330 core

layout(location = 0) in vec2 inPos;
layout(location = 1) in vec4 inCol;
out vec4 chCol;

uniform float uA;
uniform float yTop;
uniform float height;

void main()
{
    float scaledY = yTop + (inPos.y - yTop) / height * (height * (1.0 + 2.0 * uA));
    gl_Position = vec4(inPos.x, scaledY, 0.0, 1.0);
    chCol = inCol;
}
