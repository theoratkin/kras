#version 420
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) flat in float v_materialID;

layout(location = 0) out vec4 FragColor;

layout(binding = 1) uniform Colors {
	vec4 colors[6];
} colors;

void main()
{
	FragColor = colors.colors[uint(v_materialID)];
	//FragColor = vec4(1.0f, 1.0f, 1.0f, 1.0f);
}
