#type vertex
#version 450

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inColor;
layout(location = 2) in vec2 inTexCoord;

layout(std140, set = 0, binding = 0) uniform UniformBufferObject
{
    mat4 View;
    mat4 Projection;
} ubo;

layout(push_constant) uniform ObjectPushConstants
{
    mat4 Model;
} objectData;

layout(location = 0) out vec3 fragColor;
layout(location = 1) out vec2 fragTexCoord;

void main()
{
    gl_Position =
        ubo.Projection *
        ubo.View *
        objectData.Model *
        vec4(inPosition, 1.0);

    fragColor = inColor;
    fragTexCoord = inTexCoord;
}

#type fragment
#version 450

layout(location = 0) in vec3 fragColor;
layout(location = 1) in vec2 fragTexCoord;

layout(set = 1, binding = 0) uniform sampler2D texSampler;

layout(location = 0) out vec4 outColor;

void main()
{
    outColor =
        texture(texSampler, fragTexCoord) *
        vec4(fragColor, 1.0);
}