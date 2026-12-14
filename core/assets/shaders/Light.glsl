#type vertex
#version 450

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inColor;
layout(location = 2) in vec2 inTexCoord;
layout(location = 3) in vec3 inNormal;

layout(std140, set = 0, binding = 0) uniform UniformBufferObject
{
    mat4 View;
    mat4 Projection;
    vec4 LightDirectionAmbient;
    vec4 LightColorIntensity;
    vec4 CameraPosition;
} ubo;

layout(push_constant) uniform ObjectPushConstants
{
    mat4 Model;
} objectData;

layout(location = 0) out vec3 fragColor;
layout(location = 1) out vec2 fragTexCoord;
layout(location = 2) out vec3 fragWorldNormal;
layout(location = 3) out vec3 fragWorldPosition;

void main()
{
    vec4 worldPosition = objectData.Model * vec4(inPosition, 1.0);

    gl_Position = ubo.Projection * ubo.View * worldPosition;

    mat3 normalMatrix = transpose(inverse(mat3(objectData.Model)));
    fragWorldPosition = worldPosition.xyz;
    fragWorldNormal = normalMatrix * inNormal;

    fragColor = inColor;
    fragTexCoord = inTexCoord;
}

#type fragment
#version 450

layout(location = 0) in vec3 fragColor;
layout(location = 1) in vec2 fragTexCoord;
layout(location = 2) in vec3 fragWorldNormal;
layout(location = 3) in vec3 fragWorldPosition;

layout(std140, set = 0, binding = 0) uniform UniformBufferObject
{
    mat4 View;
    mat4 Projection;
    vec4 LightDirectionAmbient;
    vec4 LightColorIntensity;
    vec4 CameraPosition;
} ubo;

layout(set = 1, binding = 0) uniform sampler2D texSampler;

layout(location = 0) out vec4 outColor;

layout(push_constant) uniform MaterialPushConstants
{
    layout(offset = 64) vec4 SurfaceParameters;
} materialData;

void main()
{
    vec3 normal = normalize(fragWorldNormal);
    vec3 towardLight = normalize(-ubo.LightDirectionAmbient.xyz);
    vec3 towardCamera = normalize(ubo.CameraPosition.xyz - fragWorldPosition);

    float diffuse = max(dot(normal, towardLight), 0.0);

    const float specularStrength = materialData.SurfaceParameters.x;
    const float shininess = materialData.SurfaceParameters.y;
    float specular = 0.0;

    if (diffuse > 0.0)
    {
        vec3 reflectedLight =
            reflect(-towardLight, normal);

        specular = specularStrength * pow(
            max(dot(towardCamera, reflectedLight), 0.0),
            shininess);
    }
    vec3 lightRadiance =
        ubo.LightColorIntensity.rgb *
        ubo.LightColorIntensity.w;

    vec3 ambient = vec3(ubo.LightDirectionAmbient.w);

    vec4 albedo =
        texture(texSampler, fragTexCoord) *
        vec4(fragColor, 1.0);

    vec3 color =
        albedo.rgb * (ambient + lightRadiance * diffuse) +
        lightRadiance * specular;

    outColor = vec4(color, albedo.a);
}