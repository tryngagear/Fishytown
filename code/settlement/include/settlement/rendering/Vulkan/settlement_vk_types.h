#ifndef SETTLEMENT_TYPES_VK
#define SETTLEMENT_TYPES_VK

#include "vulkan/vulkan.hpp"
#include "vk_mem_alloc.h"
#include "settlement/math_common.h"

#include "settlement/common.h"


struct vulkan_device
{
	VkInstance instance;
	VkSurfaceKHR surface;

	VkPhysicalDevice physicalDevice;
	VkDevice device;

	VkQueue graphicsQueue;
	VkQueue presentQueue;
};

struct vulkan_swap_chain
{
	VkSwapchainKHR swapChain;
	std::vector<VkImage> swapChainImages;
	std::vector<VkImageView> swapChainImageViews;
	VkFormat swapChainImageFormat;
	VkExtent2D swapChainExtent;
};

struct vulkan_pipeline
{
	VkRenderPass renderPass;
	VkPipelineLayout layout;
	VkPipeline pipeline;

	VkCommandPool commandPool;
	std::vector<VkCommandBuffer> commandBuffer;

	u32 currentFrame = 0;
};
struct vulkan_frame
{
	std::vector<VkSemaphore> imageAvailableSemaphore;
	std::vector<VkSemaphore> renderFinishedSemaphore;
	std::vector<VkFence> inFlightFence;
};

struct vulkan_buffer {
	VkBuffer buffer;
	VmaAllocation allocation;
	VmaAllocationInfo info;
};

struct gpu_mesh_buffer {
	vulkan_buffer vertexBuffer;
	vulkan_buffer indexBuffer;
	VkDeviceAddress vertexBufferAddress;
};

struct gpu_constraints {
	mat4 worldMatrix; //make a matrix wrapper
	VkDeviceAddress vertexBuffer;
};

struct vulkan_shader_module {};

struct vulkan_scene_data {
	settlement::math::Mat4f view;
	settlement::math::Mat4f proj;
	settlement::math::Mat4f viewProj;
	settlement::math::Vec4f ambient;
	settlement::math::Vec4f sunDirection;
	settlement::math::Vec4f sunColor;
};
/*
struct vulkan_renderer
{
	vulkan_device device;
	vulkan_swap_chain swapChain;
	vulkan_pipeline pipeline;
	vulkan_frame frame;

	VmaAllocator allocator;
};
*/
//mesh types
#endif // !SETTLEMENT_TYPES_VK
