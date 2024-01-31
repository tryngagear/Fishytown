#include <map>
#include <set>
#include <vector>
#include "rendering/Vulkan/settlement_vk.h"
#include "rendering/Vulkan/settlement_vk_shader_compiler.h"

bool InitializeVulkanRenderer(const settlement::components::Window* window ,vulkan_renderer* renderer) {
	if (!vk_init_instance(window, renderer))
        return false;
    if (!vk_create_surface(window, renderer))
		return false;
    if (!vk_pick_physical_device(renderer))
		return false;
    if (!vk_create_logical_device(renderer))
        return false;
    vk_create_swap_chain(renderer->surface, window, renderer);
	if (!vk_create_image_views(renderer))
		return false;
	if (!glslang::InitializeProcess())
		return false;
	return true;
}

bool vk_init_instance(const settlement::components::Window* window, vulkan_renderer* renderer) {
    VkApplicationInfo appInfo{};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName = "Settlement Name";
    appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.pEngineName = "No Engine";
    appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.apiVersion = VK_API_VERSION_1_0;

    u32 extensionCount = 0;
    const char** extensions = NULL;
	
	auto SDL_error = SDL_Vulkan_GetInstanceExtensions(window->handle, &extensionCount, nullptr);

    if (!SDL_error) {
		core::LogError("Failed to get SDL Vulkan extension size! Error Code: %i");
		return false;
	}
	extensions = new const char*[extensionCount];
	SDL_error = SDL_Vulkan_GetInstanceExtensions(window->handle, &extensionCount, extensions);
	if (!SDL_error) {
		core::LogError("Failed to get SDL Vulkan extensions! Error Code: %i");
		return false;
	}

    VkInstanceCreateInfo createInfo{};
	createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,	//sType
	//createInfo.pNext = nullptr;									//pNext
	//createInfo.flags = 0;										//flags
	createInfo.pApplicationInfo = &appInfo;						//pApplicationInfo
	createInfo.enabledLayerCount = 0;							//enabledLayerCount
	createInfo.ppEnabledLayerNames = nullptr;					//ppEnabledLayerNames
	createInfo.enabledExtensionCount = extensionCount;			//enabledExtensionCount
	createInfo.ppEnabledExtensionNames = extensions;			//ppEnabledExtensionNames
	auto error = vkCreateInstance(&createInfo, nullptr, &renderer->instance);
    if (error != VK_SUCCESS) {
		core::LogError("Failed to create Vulkan instance! Error Code: %i", error);
        return false;
    }
	return true;
}

bool vk_create_surface(const settlement::components::Window* window, vulkan_renderer* renderer) {
    if (!SDL_Vulkan_CreateSurface(window->handle, renderer->instance, &renderer->surface)) {
		core::LogError("Failed to create Vulkan surface!");
        return false;
    }
    return true;
}

bool vk_pick_physical_device(vulkan_renderer* renderer)
{
    u32 deviceCount = 0;
    vkEnumeratePhysicalDevices(renderer->instance, &deviceCount, nullptr);

    if (deviceCount == 0) {
		core::LogError("Failed to find GPUs with Vulkan support!");
        return false;
    }

    std::vector<VkPhysicalDevice> devices(deviceCount);
    vkEnumeratePhysicalDevices(renderer->instance, &deviceCount, devices.data());

    for (const auto& device : devices) {
        if (is_device_suitable(device, renderer->surface)) {
            renderer->physicalDevice = device;
            break;
        }
    }
    if (renderer->physicalDevice == VK_NULL_HANDLE) {
		core::LogError("Failed to find a suitable GPU!");
        return false;
	}
}

bool is_device_suitable(VkPhysicalDevice device, const VkSurfaceKHR surface) {
    vulkan_indices vki = vk_find_queue_families(device, surface);
    bool extensionsSupported = vk_check_device_extension_support(device);
    bool swapChainAdequate = false;
    if (extensionsSupported) {
        swap_chain_support_details scs = vk_query_swap_chain_support(device, surface);
        swapChainAdequate = !scs.formats.empty() && !scs.presentModes.empty();
    }
    return vki.isComplete() && extensionsSupported && swapChainAdequate;
}

bool vk_check_device_extension_support(VkPhysicalDevice device) {
	u32 extensionCount;
	vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, nullptr);
	std::vector<VkExtensionProperties> availableExtensions(extensionCount);
	vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, availableExtensions.data());
	std::set<std::string> requiredExtensions{ deviceExtensions.begin(), deviceExtensions.end()};

    for (const auto& extension : availableExtensions) {
		requiredExtensions.erase(extension.extensionName);
	}

    return requiredExtensions.empty();
}

bool vk_create_logical_device(vulkan_renderer* renderer) {
	vulkan_indices indices = vk_find_queue_families(renderer->physicalDevice, renderer->surface);

	std::vector<VkDeviceQueueCreateInfo> queueCreateInfos{};
    std::set<u32> uniqueQueueFamilies = { indices.graphicsFamily.value(), indices.presentFamily.value() };
	f32 queuePriority = 1.0f;
    for (u32 queueFamily : uniqueQueueFamilies) {
        VkDeviceQueueCreateInfo queueCreateInfo{};
        queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        queueCreateInfo.queueFamilyIndex = queueFamily;
        queueCreateInfo.queueCount = 1;
        queueCreateInfo.pQueuePriorities = &queuePriority;
        queueCreateInfos.push_back(queueCreateInfo);
    }
	VkPhysicalDeviceFeatures deviceFeatures{};

	VkDeviceCreateInfo createInfo{};
	createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
	
    createInfo.pQueueCreateInfos = queueCreateInfos.data();
	createInfo.queueCreateInfoCount = static_cast<u32>(queueCreateInfos.size());

    createInfo.pEnabledFeatures = &deviceFeatures;
	createInfo.enabledExtensionCount = deviceExtensions.size();
    createInfo.ppEnabledExtensionNames = deviceExtensions.data();

    if (vkCreateDevice(renderer->physicalDevice, &createInfo, nullptr, &renderer->device) != VK_SUCCESS) {
		core::LogError("Failed to create logical device!");
		return false;
	}
    vkGetDeviceQueue(renderer->device, indices.graphicsFamily.value(), 0, &renderer->graphicsQueue);
    vkGetDeviceQueue(renderer->device, indices.presentFamily.value(), 0, &renderer->presentQueue);
	return true;
}



vulkan_indices vk_find_queue_families(VkPhysicalDevice device, const VkSurfaceKHR surface) {
	vulkan_indices indices;
    u32 queueFamilyCount = 0;
	vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);

	std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
	vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, queueFamilies.data());
	
	u32 i = 0;
    for (const auto& queueFamily : queueFamilies) {
        if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT) {
			indices.graphicsFamily = i;
		}
        VkBool32 presentSupport = false;
        vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface, &presentSupport);
        if (presentSupport) {
            indices.presentFamily = i;
        }
        if (indices.isComplete()){
			break;
		}
		i++;
	}

    return indices;
}

swap_chain_support_details vk_query_swap_chain_support(VkPhysicalDevice device, const VkSurfaceKHR surface) {
	swap_chain_support_details details;
	vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface, &details.capabilities);
	u32 formatCount;
	vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, nullptr);
    if (formatCount != 0) {
		details.formats.resize(formatCount);
		vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &formatCount, details.formats.data());
	}
	u32 presentModeCount;
	vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &presentModeCount, nullptr);
    if (presentModeCount != 0) {
		details.presentModes.resize(presentModeCount);
		vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface, &presentModeCount, details.presentModes.data());
	}
	return details;
}

VkSurfaceFormatKHR vk_choose_swap_surface_format(const std::vector<VkSurfaceFormatKHR>& availableFormats) {
    for (const auto& availableFormat : availableFormats) {
        if (availableFormat.format == VK_FORMAT_B8G8R8A8_SRGB &&//look into limited color formats
            availableFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
			return availableFormat;
		}
	}
	return availableFormats[0];
}

VkPresentModeKHR vk_choose_swap_present_mode(const std::vector<VkPresentModeKHR>& availablePresentModes) {
    for (const auto& availablePresentMode : availablePresentModes) {
        if (availablePresentMode == VK_PRESENT_MODE_MAILBOX_KHR) {//consider immediate mode for intentional tearing; consider fifo_relaxed for v-sync
			return availablePresentMode;
		}
	}
	return VK_PRESENT_MODE_FIFO_KHR;
}

VkExtent2D vk_choose_swap_extent(const VkSurfaceCapabilitiesKHR& capabilities, const settlement::components::Window* window) {
    if (capabilities.currentExtent.width != UINT32_MAX) {
		return capabilities.currentExtent;
	}
    int width, height;
    SDL_Vulkan_GetDrawableSize(window->handle, &width, &height);
	VkExtent2D actualExtent = { width, height };
	actualExtent.width = std::max(capabilities.minImageExtent.width, std::min(capabilities.maxImageExtent.width, actualExtent.width));
	actualExtent.height = std::max(capabilities.minImageExtent.height, std::min(capabilities.maxImageExtent.height, actualExtent.height));
	return actualExtent;
}

void vk_create_swap_chain(const VkSurfaceKHR surface, const settlement::components::Window* window, vulkan_renderer* renderer) {
	swap_chain_support_details swapChainSupport = vk_query_swap_chain_support(renderer->physicalDevice, surface);
	VkSurfaceFormatKHR surfaceFormat = vk_choose_swap_surface_format(swapChainSupport.formats);
	VkPresentModeKHR presentMode = vk_choose_swap_present_mode(swapChainSupport.presentModes);
	VkExtent2D extent = vk_choose_swap_extent(swapChainSupport.capabilities, window);
	u32 imageCount = swapChainSupport.capabilities.minImageCount + 1;
    if (swapChainSupport.capabilities.maxImageCount > 0 && imageCount > swapChainSupport.capabilities.maxImageCount) {
		imageCount = swapChainSupport.capabilities.maxImageCount;
	}
	VkSwapchainCreateInfoKHR createInfo{};
	createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
	createInfo.surface = surface;
	createInfo.minImageCount = imageCount;
	createInfo.imageFormat = surfaceFormat.format;
	createInfo.imageColorSpace = surfaceFormat.colorSpace;
	createInfo.imageExtent = extent;
	createInfo.imageArrayLayers = 1;//always 1 unless stereoscopic 3d
	createInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;//consider VK_IMAGE_USAGE_TRANSFER_DST_BIT for post-processing
	vulkan_indices indices = vk_find_queue_families(renderer->physicalDevice, surface);
	u32 queueFamilyIndices[] = { indices.graphicsFamily.value(), indices.presentFamily.value() };
    if (indices.graphicsFamily != indices.presentFamily) {
		createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;//consider VK_SHARING_MODE_EXCLUSIVE for performance
		createInfo.queueFamilyIndexCount = 2;
		createInfo.pQueueFamilyIndices = queueFamilyIndices;
	}
    else {
		createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
		createInfo.queueFamilyIndexCount = 0;//optional
		createInfo.pQueueFamilyIndices = nullptr;//optional
	}
	createInfo.preTransform = swapChainSupport.capabilities.currentTransform;//consider VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR for performance
	createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;//consider VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR for performance
	createInfo.presentMode = presentMode;
	createInfo.clipped = VK_TRUE;//consider
}

bool vk_create_image_views(vulkan_renderer* renderer) {
    renderer->swapChainImageViews.resize(renderer->swapChainImages.size());
    for (u32 i = 0; i < renderer->swapChainImages.size(); i++) {
		VkImageViewCreateInfo createInfo{};
		createInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
		createInfo.image = renderer->swapChainImages[i];
		createInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
		createInfo.format = renderer->swapChainImageFormat;
		createInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
		createInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
		createInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
		createInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
		createInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
		createInfo.subresourceRange.baseMipLevel = 0;//consider
		createInfo.subresourceRange.levelCount = 1;//no plans for 3d
		createInfo.subresourceRange.baseArrayLayer = 0;//consider
		createInfo.subresourceRange.layerCount = 1;//consider
		if (vkCreateImageView(renderer->device, &createInfo, nullptr, &renderer->swapChainImageViews[i]) != VK_SUCCESS) {
			return false;
		}
	}
	return true;
}

void vk_destroy_renderer(vulkan_renderer* renderer) {
	for (auto imageView : renderer->swapChainImageViews) {
		vkDestroyImageView(renderer->device, imageView, nullptr);
	}
    vkDestroySwapchainKHR(renderer->device, renderer->swapChain, nullptr);
    vkDestroySurfaceKHR(renderer->instance, renderer->surface, nullptr);
	vkDestroyDevice(renderer->device, nullptr);
	vkDestroyInstance(renderer->instance, nullptr);
}