#version 420
#extension GL_ARB_separate_shader_objects : enable

layout(location = POSITION) in vec3 position;
layout(location = NORMAL) in vec3 normal;
layout(location = MATERIAL) in float material;

layout(location = 0) flat out float material_fs;

layout(binding = 0) uniform Transform {
	mat4 mvp;
	mat4 model;
} transform;

layout(binding = 1) uniform Camera {
	mat4 view;
	mat4 projection;
} camera;

void main()
{
    gl_Position = transform.mvp * vec4(position, 1.0);
	material_fs = material;
}
