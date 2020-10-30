#version 420
#extension GL_ARB_separate_shader_objects : enable

layout(location = POSITION) in vec3 position;
layout(location = NORMAL) in vec3 normal;
layout(location = TEXCOORD) in vec2 texcoord;

layout(location = 0) out vec2 texcoord_fs;

layout(binding = 0) uniform Transform {
	mat4 mvp;
} transform;

void main()
{
    gl_Position = transform.mvp * vec4(position, 1.0);
	texcoord_fs = texcoord;
}

