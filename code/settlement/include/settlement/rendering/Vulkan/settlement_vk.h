#ifndef SETTLEMENT_RENDER_VK
#define SETTLEMENT_RENDER_VK

#include <optional>

#include "vulkan/vulkan.hpp"
#include "ecs/window.h"
#include "SDL2/SDL_vulkan.h"

#ifdef _WIN32
#pragma comment(linker, "/subsystem:windows")
#define VK_USE_PLATFORM_WIN32_KHR
#define PLATFORM_SURFACE_EXTENSION_NAME VK_KHR_WIN32_SURFACE_EXTENSION_NAME
#endif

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
	VkFormat swapChainImageFormat;
	VkExtent2D swapChainExtent;
	VkQueue graphicsQueue;
	VkQueue presentQueue;
	VkSurfaceKHR surface;
	VkRenderPass renderPass;
	VkPipelineLayout pipelineLayout;
	VkPipeline graphicsPipeline;
};

bool InitializeVulkanRenderer(const settlement::components::Window* window,vulkan_renderer& renderer);

bool vk_init_instance(const settlement::components::Window* window, vulkan_renderer& renderer);

bool vk_create_surface(const settlement::components::Window* window, vulkan_renderer& renderer);

bool vk_pick_physical_device(vulkan_renderer& renderer);

bool is_device_suitable(VkPhysicalDevice device, const VkSurfaceKHR surface);

bool vk_check_device_extension_support(VkPhysicalDevice device);

bool vk_create_logical_device(vulkan_renderer& renderer);

vulkan_indices vk_find_queue_families(VkPhysicalDevice device, const VkSurfaceKHR surface);

swap_chain_support_details vk_query_swap_chain_support(VkPhysicalDevice device, const VkSurfaceKHR surface);

VkSurfaceFormatKHR vk_choose_swap_surface_format(const std::vector<VkSurfaceFormatKHR>& availableFormats);

VkPresentModeKHR vk_choose_swap_present_mode(const std::vector<VkPresentModeKHR>& availablePresentModes);

VkExtent2D vk_choose_swap_extent(const VkSurfaceCapabilitiesKHR& capabilities, const settlement::components::Window* window);

bool vk_create_swap_chain(const VkSurfaceKHR surface, const settlement::components::Window* window, vulkan_renderer& renderer);

bool vk_create_image_views(vulkan_renderer& renderer);

bool vk_create_render_pass(vulkan_renderer& renderer);

bool vk_create_render_pipeline(vulkan_renderer& renderer, VkShaderModule vertShader, VkShaderModule fragShader);

void vk_destroy_renderer(vulkan_renderer& renderer);

#endif // !SETTLEMENT_RENDER_VK
