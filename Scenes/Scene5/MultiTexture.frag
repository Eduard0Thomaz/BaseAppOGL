#version 330 core

out vec4 FragColor;

in vec3 Normal;
in vec2 TexCoord0;
in vec2 TexCoord1;

uniform sampler2D Texture0;
uniform sampler2D Texture1;

void main()
{
	// Cor do fragmento da textura na camada 0
	vec4 Tex0 = texture(Texture0, TexCoord0);
	// Cor do fragmento da textura na camada 1
	vec4 Tex1 = texture(Texture1, TexCoord1);

	FragColor = Tex0 * Tex1;
}