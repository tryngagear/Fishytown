#version 330 core
out vec3 FragColor;

in vec3 ourNormal;
in vec2 TexCoord;

uniform vec3 uColor;
uniform sampler2D texture1;

void main()
{
    FragColor = texture(texture1, TexCoord).xyz;
}