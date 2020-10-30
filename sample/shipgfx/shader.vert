#version 420
#extension GL_ARB_separate_shader_objects : enable

layout(location = POSITION) in vec3 a_position;
layout(location = NORMAL) in vec3 a_normal;
layout(location = MATERIAL) in float a_materialID;

layout(location = 0) flat out float v_materialID;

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
    gl_Position = transform.mvp * vec4(a_position, 1.0);
	v_materialID = a_materialID;
}
