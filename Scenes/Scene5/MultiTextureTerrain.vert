#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec3 Normal;
out vec2 TexCoord0;
out vec2 TexCoord1;
out vec2 TexCoord2;

void main()
{
	Normal = aNormal;

	// Grama (Grass)
	TexCoord0 = vec2(aTexCoord.s * 2.0, aTexCoord.t * 2.0);
	// Máscara (Mask)
	TexCoord1 = aTexCoord;
	// Terra (Mud)
	TexCoord2 = vec2(aTexCoord.s * 2.0, aTexCoord.t * 2.0);

	gl_Position = projection * view * model * vec4(aPos, 1.0);
}
