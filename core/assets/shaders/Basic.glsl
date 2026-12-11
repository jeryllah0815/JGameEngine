#type vertex
#version 450

layout(location = 0) in vec2 inPosition;
layout(location = 1) in vec3 inColor;
layout(location = 2) in vec2 inTexCoord;

layout(std140, set = 0, binding = 0) uniform UniformBufferObject
{
    mat4 Model;
    mat4 View;
    mat4 Projection;
} ubo;

layout(location = 0) out vec3 fragColor;
layout(location = 1) out vec2 fragTexCoord;

void main()
{
    gl_Position =
        ubo.Projection *
        ubo.View *
        ubo.Model *
        vec4(inPosition, 0.0, 1.0);

    fragColor = inColor;
    fragTexCoord = inTexCoord;
}

#type fragment
#version 450

layout(location = 0) in vec3 fragColor;
layout(location = 1) in vec2 fragTexCoord;

layout(set = 0, binding = 1) uniform sampler2D texSampler;

layout(location = 0) out vec4 outColor;

void main()
{
    outColor =
        texture(texSampler, fragTexCoord) *
        vec4(fragColor, 1.0);
}