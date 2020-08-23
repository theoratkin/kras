#version 420
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) in vec3 a_position;
layout(location = 1) in vec3 a_normal;
layout(location = 2) in float a_materialID;

layout(location = 0) flat out float v_materialID;

layout(binding = 0) uniform UniformBuffer {
	mat4 transform;
} ubo;

void main()
{
    gl_Position = ubo.transform * vec4(a_position, 1.0);
	v_materialID = a_materialID;
}
