#ifndef SETTLEMENT_RENDER_VK
#define SETTLEMENT_RENDER_VK

#include <algorithm>
#include <optional>
#include <span>
//#include<>

#include "vulkan/vulkan.hpp"
#include "settlement/ecs/window.h"
#include "settlement/headers/_vertex.h"
#include "SDL2/SDL_vulkan.h"
#include "vk_mem_alloc.h"

#include "settlement/files/mesh_loader.h"
#include "settlement_vk_types.h"
#include "settlement_vk_mesh.h"

#ifdef _WIN32
#pragma comment(linker, "/subsystem:windows")
#define VK_USE_PLATFORM_WIN32_KHR
#define PLATFORM_SURFACE_EXTENSION_NAME VK_KHR_WIN32_SURFACE_EXTENSION_NAME
#endif
//guranteed minimum memory for ubo = 16kb
//
const int MAX_FRAMES_IN_FLIGHT = 2;

const std::vector<const char*> deviceExtensions = {
	VK_KHR_SWAPCHAIN_EXTENSION_NAME
};

struct vulkan_indices
{
	std::optional<u32> graphicsFamily;
	std::optional<u32> presentFamily;

	bool isComplete() { return graphicsFamily.has_value() && presentFamily.has_value();}
};


struct swap_chain_support_details {
	VkSurfaceCapabilitiesKHR capabilities;
	std::vector<VkSurfaceFormatKHR> formats;
	std::vector<VkPresentModeKHR> presentModes;
};

struct vulkan_renderer 
{
	VkInstance instance;
	VkPhysicalDevice physicalDevice;
	VkDevice device;
	VkSwapchainKHR swapChain;
	std::vector<VkImage> swapChainImages;
	std::vector<VkImageView> swapChainImageViews;
	std::vector<VkFramebuffer> swapChainFramebuffers;
	VkFormat swapChainImageFormat;
	VkExtent2D swapChainExtent;
	VkQueue graphicsQueue;
	VkQueue presentQueue;
	VkSurfaceKHR surface;

	VkRenderPass renderPass;
	VkPipelineLayout pipelineLayout;
	VkPipeline graphicsPipeline;
	VkCommandPool commandPool;
	std::vector<VkCommandBuffer> commandBuffer;
	
	std::vector<VkSemaphore> imageAvailableSemaphore;
	std::vector<VkSemaphore> renderFinishedSemaphore;
	std::vector<VkFence> inFlightFence;

	float clearColorR = 0.0f;
	u32 currentFrame = 0;

	VmaAllocator allocator;
	
	std::vector<std::shared_ptr<MeshDataTransferUnit>> meshBuffers;
	gpu_mesh_buffer testMeshBuffer; //both of these are jsut for testing
};

bool InitializeVulkanDevice(const settlement::components::Window* window, vulkan_device& device);
bool InitializeVulkanSwapChain(const settlement::components::Window* window, vulkan_device& device, vulkan_swap_chain& swapChain);
bool InitializeVulkanPipeline(vulkan_device& device, vulkan_swap_chain& swapChain, vulkan_pipeline& pipeline);
bool InitializeVulkanFrame(vulkan_device& device, vulkan_swap_chain& swapChain, vulkan_frame& frame);

bool InitializeVulkanRenderer(const settlement::components::Window* window,vulkan_renderer& renderer);

bool CreateGraphicsPipeline(vulkan_renderer& renderer, std::vector<u32> vertShader, std::vector<u32> fragShader); //basic implementation

void VulkanDrawFrame(vulkan_renderer& renderer);

bool vk_init_instance(const settlement::components::Window* window, vulkan_renderer& renderer);
//bool vk_init_instance(const settlement::components::Window* window, vulkan_device& device);

bool vk_create_surface(const settlement::components::Window* window, vulkan_renderer& renderer);
//bool vk_create_surface(const settlement::components::Window* window, vulkan_device& device);

bool vk_pick_physical_device(vulkan_renderer& renderer);
//bool vk_pick_physical_device(vulkan_device& device);

bool vk_create_logical_device(vulkan_renderer& renderer);
//bool vk_create_logical_device(vulkan_device& device);

bool is_device_suitable(VkPhysicalDevice device, const VkSurfaceKHR surface);

bool vk_check_device_extension_support(VkPhysicalDevice device);

bool vk_init_vma_allocator(vulkan_renderer&);

vulkan_indices vk_find_queue_families(VkPhysicalDevice device, const VkSurfaceKHR surface);

swap_chain_support_details vk_query_swap_chain_support(VkPhysicalDevice device, const VkSurfaceKHR surface);

VkSurfaceFormatKHR vk_choose_swap_surface_format(const std::vector<VkSurfaceFormatKHR>& availableFormats);

VkPresentModeKHR vk_choose_swap_present_mode(const std::vector<VkPresentModeKHR>& availablePresentModes);

VkExtent2D vk_choose_swap_extent(const VkSurfaceCapabilitiesKHR& capabilities, const settlement::components::Window* window);

bool vk_create_swap_chain(const VkSurfaceKHR surface, const settlement::components::Window* window, vulkan_renderer& renderer);

bool vk_create_image_views(vulkan_renderer& renderer);

bool vk_create_render_pass(vulkan_renderer& renderer);

bool vk_create_render_pipeline(vulkan_renderer& renderer, VkShaderModule vertShader, VkShaderModule fragShader);

bool vk_create_framebuffers(vulkan_renderer& renderer);

bool vk_create_command_pool(vulkan_renderer& renderer);

bool vk_create_command_buffer(vulkan_renderer& renderer);

bool vk_create_sync_objects(vulkan_renderer& renderer);

bool record_command_buffer(VkCommandBuffer& commandBuffer ,vulkan_renderer& renderer, u32 imageIndex);

void vk_destroy_renderer(vulkan_renderer& renderer);

void vk_recreate_swap_chain(vulkan_renderer& renderer);

void vk_cleanup_swap_chain(vulkan_renderer& renderer);
//vertex operations
VkVertexInputBindingDescription getBindingDescription(vertex_test);

std::array<VkVertexInputAttributeDescription,2> getAttributeDescriptions(vertex_test);
//buffer operations
bool vk_create_buffer(VmaAllocator ,size_t , VkBufferUsageFlags , VmaMemoryUsage , vulkan_buffer&);

void vk_destroy_buffer(VmaAllocator ,vulkan_buffer&);

bool vk_upload_mesh(gpu_mesh_buffer&,VkDevice,VmaAllocator, std::span<u32>, std::span<vertex_test>);

void vk_test_draw_frame(vulkan_renderer& renderer);

void vk_draw_test(vulkan_renderer& renderer, gpu_mesh_buffer& meshBuffer, VkCommandBuffer& commandBuffer);

void vk_test_data_populate(vulkan_renderer&, gpu_mesh_buffer&, std::vector<std::shared_ptr<gpu_mesh_buffer>>&);
#endif // !SETTLEMENT_RENDER_VK
