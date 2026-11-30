#ifndef HOST_DEVICE
#define HOST_DEVICE

#ifdef __cplusplus
#include <glm/glm.hpp>
    #define VEC2 glm::vec2
    #define VEC3 glm::vec3
    #define VEC4 glm::vec4
    #define MAT4 glm::mat4
    #define UINT32 uint32_t
    #define NS_BEGIN(name) namespace name {
    #define NS_END }
#else
    #define VEC2 vec2
    #define VEC3 vec3
    #define VEC4 vec4
    #define MAT4 mat4
    #define UINT32 uint
    //#define NS_BEGIN(name)
    //#define NS_END
#endif

struct Vertex {
    VEC3 pos;
    VEC3 color;
    VEC2 texture;
    VEC3 normal;
};

struct Material {
    VEC4 emissiveFactor;
    VEC4 baseColorFactor;
    VEC4 specularColorFactor;

    int baseColorTexture;
    int normalTexture;
    int metallicRoughnessTexture;
    int occlusionTexture;
    int emissiveTexture;
    int specularColorTexture;

    float metallicFactor;
    float roughnessFactor;
    float transmissionFactor;
    float emissiveStrength;

    int _pad0;
    int _pad1;
};

struct EmissiveTriangle {
    VEC3 v0;
    VEC3 v1;
    VEC3 v2;
    VEC2 u0; // texture coordinate of triangle corners
    VEC2 u1;
    VEC2 u2;
    UINT32 materialIndex;
    float cdfWeight;
};

struct PushConstants {
    MAT4 viewInverse;
    MAT4 projInverse;
    VEC3 cameraPos;
    UINT32 frameIndex;
    VEC4 clearColor;
    VEC4 lightPos;
    float lightIntensity;
    UINT32 textureCount;
    UINT32 maxBounces;
    UINT32 numSamples;
};

struct UniformBufferObject {
    MAT4 model;
    MAT4 view;
    MAT4 proj;
};


#endif