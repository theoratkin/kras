#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) in vec2 texcoord_fs;

layout(location = 0) out vec4 FragColor;

layout(binding = 1) uniform sampler2D texsampler;

void main()
{
    FragColor = texture(texsampler, texcoord_fs);
}

