#version 330 core

out vec4 FragColor;

in vec3 Normal;
in vec2 TexCoord;

uniform vec4 Color;

void main()
{
	// Iluminação simples (só para diferenciar as faces dos cubos)
	vec3 lightDir = normalize(vec3(0.5, 1.0, 0.7));
	float diff = max(dot(normalize(Normal), lightDir), 0.0);

	FragColor = vec4(Color.rgb * (0.45 + 0.55 * diff), Color.a);
}
