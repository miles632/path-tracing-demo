#pragma once

#include <vulkan/vulkan_core.h>
#include <glm/vec3.hpp>
#include <GLFW/glfw3.h>

#include "arena.h"
#include "camera.h"
#include "gui.h"
#include "tlas.h"
#include "blas.h"
#include "host_device.h"

#include <vector>
#include <fstream>
#include <set>
#include <optional>
#include <chrono>

#include "tiny_gltf.h"

VkResult CreateDebugUtilsMessengerEXT(
    VkInstance instance,
    const VkDebugUtilsMessengerCreateInfoEXT* pCreateInfo,
    const VkAllocationCallbacks* pAllocator,
    VkDebugUtilsMessengerEXT* pDebugMessenger
    );

void DestroyDebugUtilsMessengerEXT(
    VkInstance instance,
    VkDebugUtilsMessengerEXT debugMessenger,
    const VkAllocationCallbacks* pAllocator
    );

struct QueueFamilyIndices {
    std::optional<uint32_t> graphicsFamily;
    std::optional<uint32_t> presentFamily;

    bool isComplete() {
        return graphicsFamily.has_value() && presentFamily.has_value();
    }

};

struct SceneSettings {
    float sunIntensity = 5.0f;
    int maxBounces = 6;
    int numSamples = 2;
    glm::vec4 backgroundColor = glm::vec4( 0.53f, 0.81f, 0.98f, 1.0f);
    float sunAzimuth    = 0.0f;
    float sunElevation  = 0.785398163f; // 45 deg, radians
    float exposure      = 1.0f;
    float skyBrightness = 1.0f;
};

struct SwapChainSupportDetails {
    VkSurfaceCapabilitiesKHR capabilities;
    std::vector<VkSurfaceFormatKHR> formats;
    std::vector<VkPresentModeKHR> presentModes;
};

struct ScenePath {
    const char* path;
    const char* texturePath;
};

struct Texture {
    VkImage image;
    VkImageView view;
    VkDeviceMemory memory;
    VkSampler sampler;

    void cleanup(VkDevice device) {
        vkDestroyImage(device, image, nullptr);
        vkDestroyImageView(device, view, nullptr);
        vkFreeMemory(device, memory, nullptr);
        vkDestroySampler(device, sampler, nullptr);
    }
};

struct TextureInput {
    std::string path;
    tinygltf::Sampler sampler;
};

struct SceneInstance {
    glm::mat4 transform;
    uint32_t primitiveIndex;
};

struct PrimitiveInfo {
    BlasInput blas;
};

struct MeshInfo {
    uint32_t firstPrimitive;
    uint32_t primitiveCount;
};

struct Renderer {
    void init() {
        initWindow();
        initVulkan();
    }

    VkDebugUtilsMessengerEXT debugMessenger;
    VkSurfaceKHR surface;

    VkSwapchainKHR swapChain;
    std::vector<VkImage> swapChainImages;
    std::vector<VkImageView> swapChainImageViews;
    VkFormat swapChainImageFormat;
    VkExtent2D swapChainExtent;

    VkDevice device;
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkInstance instance;
    uint32_t currentFrame = 0;
    GLFWwindow* window;

    VkQueue graphicsQueue;
    VkQueue presentQueue;

    VkPipelineLayout pipelineLayout;
    VkPipeline graphicsPipeline;
    VkPipelineLayout computePipelineLayout_RT;
    VkPipeline computePipeline_RT;

    VkCommandPool commandPool;
    std::vector<VkCommandBuffer> commandBuffers;

    const char* scenes[4] = {"dragon/", "Sponza/glTF/", "sphereTest/", "bistro/"};
    size_t sceneIndex = 1;
    bool pendingSceneRecreate = false;
    bool cameraStateChanged = false;

    VkBuffer vertexBuffer;
    VkDeviceMemory vertexBufferMemory;
    VkDeviceAddress vertexBufferAddress;

    VkBuffer indexBuffer;
    VkDeviceMemory indexBufferMemory;
    VkDeviceAddress indexBufferAddress;

    VkBuffer offsetBuffer;
    VkDeviceMemory offsetBufferMemory;
    VkDeviceAddress offsetBufferAddress;

    VkBuffer materialBuffer;
    VkDeviceMemory materialBufferMemory;
    VkDeviceAddress materialBufferAddress;

    VkBuffer lightBuffer;
    VkDeviceMemory lightBufferMemory;
    VkDeviceAddress lightBufferAddress;

    std::vector<VkBuffer> uniformBuffers;
    std::vector<VkDeviceMemory> uniformBuffersMemory;
    std::vector<void*> uniformBuffersMapped;

    VkDescriptorSetLayout descriptorSetLayout;
    VkDescriptorPool descriptorPool;
    std::vector<VkDescriptorSet> descriptorSets;

    std::vector<VkSemaphore> imageAvailableSemaphores;
    std::vector<VkSemaphore> renderFinishedSemaphores;
    std::vector<VkFence> inFlightFences;
    std::vector<VkFence> inFlightImages;


    std::vector<PrimitiveInfo> primitiveInfos;
    std::vector<SceneInstance> sceneInstances;
    std::vector<MeshInfo> meshInfos;
    std::vector<EmissiveTriangle> emissiveTriangles;

    Arena vertexArena;
    Arena indexArena;
    Arena offsetArena;

    //std::vector<BlasInput> blasData;
    std::vector<Blas> blasPool;

    Tlas tlas;

    std::vector<Material> materials;

    std::vector<TextureInput> textureInputs;
    std::unordered_map<std::string, uint32_t> textureCache;
    std::vector<Texture> textures;

    bool framebufferResized = false;
    bool cursorCaptured = false;

    Camera camera;

    float lastFrameT = 0.0f;
    uint32_t frameCount = 0;

    VkImageView storageImageView_RT;
    VkDeviceMemory storageImageMemory_RT;
    VkImage storageImage_RT;

    VkImageView dstImageView_RT;
    VkDeviceMemory dstImageMemory_RT;
    VkImage dstImage_RT;

    VkBuffer sbtBuffer;
    VkDeviceMemory sbtBufferMemory;
    VkDeviceAddress sbtAddress;

    VkStridedDeviceAddressRegionKHR rgenRegion{};
    VkStridedDeviceAddressRegionKHR missRegion{};
    VkStridedDeviceAddressRegionKHR chitRegion{};


    SceneSettings settings;
    VkRenderPass imguiRenderPass;
    GUI* guiHandle;

    void initGui();
    void initWindow();
    void initVulkan();
    void mainLoop();
    void drawFrame();

    VkCommandBuffer beginSingleTimeCommands();
    void endSingleTimeCommands(VkCommandBuffer commandBuffer);

    void cleanup();
    void createInstance();

    static void keyInputCallback(GLFWwindow *window, int key, int scancode, int action, int mods);
    static void mouseInputCallback(GLFWwindow *window, double xpos, double ypos);

    void createSurface();

    std::vector<const char*> getRequiredExtensions();

    bool checkValidationLayerSupport();
    void setupDebugMessenger();
    void populateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo);
    static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
        VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
        VkDebugUtilsMessageTypeFlagsEXT messageType,
        const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
        void* pUserData);

    void pickPhysicalDevice();
    bool isDeviceSuitable(VkPhysicalDevice device_);
    bool checkDeviceExtensionSupport(VkPhysicalDevice device_);
    void createLogicalDevice();
    QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device_);

    SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device_);
    VkSurfaceFormatKHR chooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats);
    VkPresentModeKHR chooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes);
    VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities);
    void createSwapChain();
    void recreateSwapChain();
    void cleanupSwapChain();

    void createStorageBuffers();
    void createLocalBuffer(void* srcData, VkBuffer& dstBuffer, VkDeviceMemory& dstMemory, VkBufferUsageFlags usageFlags, VkDeviceSize size, VkDeviceAddress* dstAddress);

    void initImguiBackend();
    void createImguiRenderPass();

    void createBuffer(VkDeviceSize size, VkBufferUsageFlags usageFlags, VkMemoryPropertyFlags propertyFlags, VkBuffer& buffer, VkDeviceMemory& bufferMemory);
    void copyBuffer(VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size);
    uint32_t findMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties);

    void createPipeline_RT();

    void createShaderBindingTable();

    void createUniformBuffers();
    void updateUniformBuffer(uint32_t currentImage);

    void createCamera();

    void createDescriptorSet_RT();
    void createDescriptorPool_RT();
    void createDescriptorSetLayout_RT();

    static std::vector<char> readFile(const std::string& filename);

    VkShaderModule createShaderModule(const std::vector<char>& code);

    static void framebufferResizeCallback(GLFWwindow* window, int width, int height);

    void createCommandPool();
    void createCommandBuffers();
    void recordCommandBuffer(VkCommandBuffer cmdBuf, uint32_t imageIndex);

    void raytrace(VkCommandBuffer cmdBuf, uint32_t imageIndex);

    void createSyncObjects();

    void createTextureImage(std::string& fpath, Texture& texture);
    void createTextureImages();
    void createTextureSampler(Texture& texture);
    void createTextureImageView(Texture& texture);

    VkImageView createImageView(VkImage image, VkFormat format, VkImageAspectFlags aspectFlags = VK_IMAGE_ASPECT_COLOR_BIT);
    void createImage(uint32_t width, uint32_t height, VkSampleCountFlagBits numSamples, VkFormat format,
        VkImageTiling tiling, VkImageUsageFlags usage, VkMemoryPropertyFlags properties, VkImage& image, VkDeviceMemory& imageMemory );
    void createImageViews();
    void copyBufferToImage(VkBuffer buffer, VkImage image, uint32_t width, uint32_t height);
    void transitionImageLayout(VkImage image, VkFormat format, VkImageLayout oldLayout, VkImageLayout newLayout, VkCommandBuffer cmdBuf = VK_NULL_HANDLE);

    VkFormat findSupportedFormat(const std::vector<VkFormat>& candidates, VkImageTiling tiling, VkFormatFeatureFlags features);

    void createDepthResources();
    VkFormat findDepthFormat();
    bool hasStencilComponent(VkFormat format);
    void createColorResources();

    void createStorageImage_RT();
    void createDstImage_RT();

    void createBottomLevelAccelerationStructures();
    void createTopLevelAccelerationStructure();
    static glm::mat3x4 createTopLevelTransformMatrix(glm::vec3 pos);

    void createScene_GLTF();
    void recreateScene_GLTF();

    Material fetchMaterialInfo(const tinygltf::Material& mat, const std::vector<int>& map);
    void extractEmissiveTriangles(const tinygltf::Model& model, const tinygltf::Primitive& prim, const glm::mat4& worldTransform,
        int materialIndex, std::vector<EmissiveTriangle>& outTris);
    void constructEmissiveTrianglesCDF(std::vector<EmissiveTriangle>& tris);

    static glm::vec3 getVec3FromAccessor(const tinygltf::Accessor& accessor, const tinygltf::BufferView& bufferView, const tinygltf::Buffer& buffer, const size_t index);
    static glm::vec2 getVec2FromAccessor(const tinygltf::Accessor& accessor, const tinygltf::BufferView &bufferView, const tinygltf::Buffer &buffer, const size_t index);
    static uint32_t getIndexFromAccessor(const tinygltf::Accessor& accessor, const tinygltf::BufferView& bufferView, const tinygltf::Buffer& buffer, const size_t index);

    void traverseNode_GLTF(tinygltf::Model& model, tinygltf::Node& node, glm::mat4 worldTransform);
    void traverseNodes_GLTF(tinygltf::Model& model);
    void processNode_GLTF(tinygltf::Model& model, tinygltf::Node& node, glm::mat4 worldTransform);
    glm::mat4 getFinalMatrix_GLTF(tinygltf::Node& node);

};

