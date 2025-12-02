#version 330 core
in vec4 chCol;
out vec4 outCol;

uniform bool klimaOn;

void main()
{
	outCol = klimaOn ? vec4(1.0, 0.0, 0.0, 1.0) : vec4(0.2, 0.0, 0.0, 1.0);
} 