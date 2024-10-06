#include <map>
#include <set>
#include <vector>

#define VMA_IMPLEMENTATION
#define VMA_STATS_STRING_ENABLED 0
#include "vk_mem_alloc.h"
#include "rendering/Vulkan/settlement_vk.h"
#include "rendering/Vulkan/settlement_vk_shader_compiler.h"
#include "files/mesh_loader.h"
//#include "settlement_core/AssetLoading/mesh_loader.h"

//#include "rendering/Vulkan/settlement_vk_render_pipeline.h"
/*
bool InitializeVulkanDevice(const settlement::components::Window* window, vulkan_device& device) {
	if (!vk_init_instance(window, device))
		return false;
	if (!vk_create_surface(window, device))
		return false;
	if (!vk_pick_physical_device(device))
		return false;
	if (!vk_create_logical_device(device))
		return false;
	return true;
}
*/
bool InitializeVulkanRenderer(const settlement::components::Window* window ,vulkan_renderer& renderer) {
	if (!vk_init_instance(window, renderer))
        return false;
    if (!vk_create_surface(window, renderer))
		return false;
    if (!vk_pick_physical_device(renderer))
		return false;
    if (!vk_create_logical_device(renderer))
        return false;
    if (!vk_create_swap_chain(renderer.surface, window, renderer))
		return false;
	if (!vk_create_image_views(renderer))
		return false;
	if (!vk_init_vma_allocator(renderer))
		return false;
	if (!glslang::InitializeProcess())
		return false;
	return true;
}


bool CreateGraphicsPipeline(vulkan_renderer& renderer, std::vector<u32> vertShader, std::vector<u32> fragShader) {
	if (!vk_create_render_pass(renderer)) {
		core::LogError("Failed to create render pass");
		return false;
	}
	VkShaderModule vertShaderModule = vk_create_shader_module(renderer.device, vertShader);
	VkShaderModule fragShaderModule = vk_create_shader_module(renderer.device, fragShader);
	
	if (!vk_create_render_pipeline(renderer, vertShaderModule, fragShaderModule))
		return false;		//core::LogError("Failed to create render pipeline");
	if (!vk_create_framebuffers(renderer))
		return false;		//core::LogError("Failed to create framebuffers");
	if (!vk_create_command_pool(renderer))
		return false;		//core::LogError("Failed to create command pool");
	if (!vk_create_command_buffer(renderer))
		return false;		//core::LogError("Failed to create command buffers");
	if (!vk_create_sync_objects(renderer))
		return false;		//core::LogError("Failed to create sync objects");
	vk_test_data_populate(renderer, renderer.testMeshBuffer, renderer.meshBuffers);
	return true;
}

void VulkanDrawFrame(vulkan_renderer& renderer) {
	vkWaitForFences(renderer.device, 1, &renderer.inFlightFence[renderer.currentFrame], VK_TRUE, UINT64_MAX);

	u32 imageIndex;
	VkResult res = vkAcquireNextImageKHR(renderer.device, renderer.swapChain, UINT64_MAX, renderer.imageAvailableSemaphore[renderer.currentFrame], VK_NULL_HANDLE, &imageIndex);
	if (res == VK_ERROR_OUT_OF_DATE_KHR) {
		//recreate swap chain
		vk_recreate_swap_chain(renderer);
		return;
	}
	else if (res != VK_SUCCESS && res != VK_SUBOPTIMAL_KHR) {
		core::LogError("Failed to acquire swap chain image");
	}
	
	vkResetFences(renderer.device, 1, &renderer.inFlightFence[renderer.currentFrame]);

	vkResetCommandBuffer(renderer.commandBuffer[renderer.currentFrame], 0);
	record_command_buffer(renderer.commandBuffer[renderer.currentFrame], renderer, imageIndex);

	VkSubmitInfo submitInfo{};
	submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

	VkSemaphore waitSemaphores[] = { renderer.imageAvailableSemaphore[renderer.currentFrame] };
	VkPipelineStageFlags waitStages[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };
	submitInfo.waitSemaphoreCount = 1;
	submitInfo.pWaitSemaphores = waitSemaphores;
	submitInfo.pWaitDstStageMask = waitStages;

	submitInfo.commandBufferCount = 1;
	submitInfo.pCommandBuffers = &renderer.commandBuffer[renderer.currentFrame];

	VkSemaphore signalSemaphores[] = { renderer.renderFinishedSemaphore[renderer.currentFrame]};
	submitInfo.signalSemaphoreCount = 1;
	submitInfo.pSignalSemaphores = signalSemaphores;
	if(vkQueueSubmit(renderer.graphicsQueue, 1, &submitInfo, renderer.inFlightFence[renderer.currentFrame]) != VK_SUCCESS)
		core::LogError("Failed to submit draw command buffer");
	/*
	VkSubpassDependency dependency{}; //optional but good practice
	dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
	dependency.dstSubpass = 0;
	dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
	dependency.srcAccessMask = 0;
	dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
	dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
	*/
	VkPresentInfoKHR presentInfo{};
	presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
	presentInfo.waitSemaphoreCount = 1;
	presentInfo.pWaitSemaphores = signalSemaphores;

	VkSwapchainKHR swapChains[] = { renderer.swapChain };
	presentInfo.swapchainCount = 1;
	presentInfo.pSwapchains = swapChains;

	presentInfo.pImageIndices = &imageIndex;


	vkQueuePresentKHR(renderer.presentQueue, &presentInfo);
	
	renderer.currentFrame = (renderer.currentFrame + 1) % MAX_FRAMES_IN_FLIGHT;
}

bool vk_init_instance(const settlement::components::Window* window, vulkan_renderer& renderer) {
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
	auto error = vkCreateInstance(&createInfo, nullptr, &renderer.instance);
    if (error != VK_SUCCESS) {
		core::LogError("Failed to create Vulkan instance! Error Code: %i", error);
        return false;
    }
	return true;
}

bool vk_init_instance(const settlement::components::Window* window, vulkan_device& device) {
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
	extensions = new const char* [extensionCount];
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
	auto error = vkCreateInstance(&createInfo, nullptr, &device.instance);
	if (error != VK_SUCCESS) {
		core::LogError("Failed to create Vulkan instance! Error Code: %i", error);
		return false;
	}
	return true;
}

bool vk_create_surface(const settlement::components::Window* window, vulkan_renderer& renderer) {
    if (!SDL_Vulkan_CreateSurface(window->handle, renderer.instance, &renderer.surface)) {
		core::LogError("Failed to create Vulkan surface!");
        return false;
    }
    return true;
}

bool vk_pick_physical_device(vulkan_renderer& renderer)
{
    u32 deviceCount = 0;
    vkEnumeratePhysicalDevices(renderer.instance, &deviceCount, nullptr);

    if (deviceCount == 0) {
		core::LogError("Failed to find GPUs with Vulkan support!");
        return false;
    }

    std::vector<VkPhysicalDevice> devices(deviceCount);
    vkEnumeratePhysicalDevices(renderer.instance, &deviceCount, devices.data());

    for (const auto& device : devices) {
        if (is_device_suitable(device, renderer.surface)) {
            renderer.physicalDevice = device;
            break;
        }
    }
    if (renderer.physicalDevice == VK_NULL_HANDLE) {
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

bool vk_init_vma_allocator(vulkan_renderer& renderer) 
{
	VmaAllocatorCreateInfo allocatorInfo = {};
	allocatorInfo.physicalDevice = renderer.physicalDevice;
	allocatorInfo.device = renderer.device;
	allocatorInfo.instance = renderer.instance;
	vmaCreateAllocator(&allocatorInfo, &renderer.allocator);

	return true;
}

bool vk_create_logical_device(vulkan_renderer& renderer) {
	vulkan_indices indices = vk_find_queue_families(renderer.physicalDevice, renderer.surface);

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

    if (vkCreateDevice(renderer.physicalDevice, &createInfo, nullptr, &renderer.device) != VK_SUCCESS) {
		core::LogError("Failed to create logical device!");
		return false;
	}
    vkGetDeviceQueue(renderer.device, indices.graphicsFamily.value(), 0, &renderer.graphicsQueue);
    vkGetDeviceQueue(renderer.device, indices.presentFamily.value(), 0, &renderer.presentQueue);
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
	VkExtent2D actualExtent = { 
		static_cast<u32>(width),
		static_cast<u32>(height) };
	actualExtent.width = std::max(capabilities.minImageExtent.width, std::min(capabilities.maxImageExtent.width, actualExtent.width));
	actualExtent.height = std::max(capabilities.minImageExtent.height, std::min(capabilities.maxImageExtent.height, actualExtent.height));
	return actualExtent;
}

bool vk_create_swap_chain(const VkSurfaceKHR surface, const settlement::components::Window* window, vulkan_renderer& renderer) {
	swap_chain_support_details swapChainSupport = vk_query_swap_chain_support(renderer.physicalDevice, surface);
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
	vulkan_indices indices = vk_find_queue_families(renderer.physicalDevice, surface);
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

	if (vkCreateSwapchainKHR(renderer.device, &createInfo, nullptr, &renderer.swapChain) != VK_SUCCESS) {
		core::LogError("Failed to create swap chain");
		return false;
	}
	vkGetSwapchainImagesKHR(renderer.device, renderer.swapChain, &imageCount, nullptr);
	renderer.swapChainImages.resize(imageCount);
	vkGetSwapchainImagesKHR(renderer.device, renderer.swapChain, &imageCount, renderer.swapChainImages.data());
	renderer.swapChainImageFormat = surfaceFormat.format;
	renderer.swapChainExtent = extent;
	return true;
}

bool vk_create_image_views(vulkan_renderer& renderer) {
    renderer.swapChainImageViews.resize(renderer.swapChainImages.size());
    for (u32 i = 0; i < renderer.swapChainImages.size(); i++) {
		VkImageViewCreateInfo createInfo{};
		createInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
		createInfo.image = renderer.swapChainImages[i];
		createInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
		createInfo.format = renderer.swapChainImageFormat;
		createInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
		createInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
		createInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
		createInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
		createInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
		createInfo.subresourceRange.baseMipLevel = 0;//consider
		createInfo.subresourceRange.levelCount = 1;//no plans for 3d
		createInfo.subresourceRange.baseArrayLayer = 0;//consider
		createInfo.subresourceRange.layerCount = 1;//consider
		if (vkCreateImageView(renderer.device, &createInfo, nullptr, &renderer.swapChainImageViews[i]) != VK_SUCCESS) {
			core::LogError("Failed to create image views");
			return false;
		}
	}
	return true;
}


bool vk_create_render_pass(vulkan_renderer& renderer)
{
	VkAttachmentDescription colorAttachment{};
	colorAttachment.format = renderer.swapChainImageFormat;
	colorAttachment.samples = VK_SAMPLE_COUNT_1_BIT; //no multisampling
	colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;

	colorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
	colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;

	colorAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
	colorAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

	VkAttachmentReference colorAttachmentRef{};
	colorAttachmentRef.attachment = 0;
	colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

	VkSubpassDescription subpass{};
	subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
	subpass.colorAttachmentCount = 1;
	subpass.pColorAttachments = &colorAttachmentRef;

	VkSubpassDependency dependency{};
	dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
	dependency.dstSubpass = 0;
	dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
	dependency.srcAccessMask = 0;
	dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
	dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

	VkRenderPassCreateInfo renderPassInfo{};
	renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
	renderPassInfo.attachmentCount = 1;
	renderPassInfo.pAttachments = &colorAttachment;
	renderPassInfo.subpassCount = 1;
	renderPassInfo.pSubpasses = &subpass;
	renderPassInfo.dependencyCount = 1;
	renderPassInfo.pDependencies = &dependency;

	if (vkCreateRenderPass(renderer.device, &renderPassInfo, nullptr, &renderer.renderPass) != VK_SUCCESS) {
		core::LogError("Failed to create render pass");
		return false;
	}

	return true;
}

bool vk_create_render_pipeline(vulkan_renderer& renderer, VkShaderModule vertShader, VkShaderModule fragShader)
{
	if (!vertShader || !fragShader) {
		core::LogError("Failed to create render pipeline, shader modules not found");
		return false;
	}

	VkPipelineShaderStageCreateInfo vertShaderStageInfo{};
	vertShaderStageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
	vertShaderStageInfo.stage = VK_SHADER_STAGE_VERTEX_BIT;
	vertShaderStageInfo.module = vertShader;
	vertShaderStageInfo.pName = "main";

	VkPipelineShaderStageCreateInfo fragShaderStageInfo{};
	fragShaderStageInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
	fragShaderStageInfo.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
	fragShaderStageInfo.module = fragShader;
	fragShaderStageInfo.pName = "main";

	std::vector<VkPipelineShaderStageCreateInfo> shaderStages = { vertShaderStageInfo, fragShaderStageInfo };

	VkPipelineVertexInputStateCreateInfo vertexInputInfo{};
	vertexInputInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
	vertexInputInfo.vertexBindingDescriptionCount = 0;
	vertexInputInfo.pVertexBindingDescriptions = nullptr;
	vertexInputInfo.vertexAttributeDescriptionCount = 0;
	vertexInputInfo.pVertexAttributeDescriptions = nullptr;

	VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
	inputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
	inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
	inputAssembly.primitiveRestartEnable = VK_FALSE;

	VkViewport viewport{};
	viewport.x = 0.0f;
	viewport.y = 0.0f;
	viewport.width = (f32)renderer.swapChainExtent.width;
	viewport.height = (f32)renderer.swapChainExtent.height;
	viewport.minDepth = 0.0f;
	viewport.maxDepth = 1.0f;

	VkRect2D scissor{};
	scissor.offset = { 0, 0 };
	scissor.extent = renderer.swapChainExtent;


	std::vector<VkDynamicState> dynamicStates = {
		VK_DYNAMIC_STATE_VIEWPORT,
		VK_DYNAMIC_STATE_SCISSOR
	};

	VkPipelineDynamicStateCreateInfo dynamicStateCreateInfo{};
	dynamicStateCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
	dynamicStateCreateInfo.dynamicStateCount = static_cast<u32>(dynamicStates.size());
	dynamicStateCreateInfo.pDynamicStates = dynamicStates.data();

	VkPipelineViewportStateCreateInfo viewportState{};
	viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
	viewportState.viewportCount = 1;
	viewportState.pViewports = &viewport;
	viewportState.scissorCount = 1;
	viewportState.pScissors = &scissor;

	VkPipelineRasterizationStateCreateInfo rasterizer{};
	rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
	rasterizer.depthClampEnable = VK_FALSE;
	rasterizer.rasterizerDiscardEnable = VK_FALSE;
	rasterizer.polygonMode = VK_POLYGON_MODE_FILL;
	rasterizer.lineWidth = 1.0f;
	rasterizer.cullMode = VK_CULL_MODE_NONE;
	rasterizer.frontFace = VK_FRONT_FACE_CLOCKWISE;
	rasterizer.depthBiasEnable = VK_FALSE;
	//multi sample would go here
	//depth stencil would go here
	//color blending would go here
	VkPipelineMultisampleStateCreateInfo multisampling{};
	multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
	multisampling.sampleShadingEnable = VK_FALSE;
	multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

	VkPipelineColorBlendAttachmentState colorBlendAttachment{};
	colorBlendAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
	colorBlendAttachment.blendEnable = VK_FALSE;

	VkPipelineColorBlendStateCreateInfo colorBlending{};
	colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
	colorBlending.logicOpEnable = VK_FALSE;
	colorBlending.logicOp = VK_LOGIC_OP_COPY;
	colorBlending.attachmentCount = 1;
	colorBlending.pAttachments = &colorBlendAttachment;
	colorBlending.blendConstants[0] = 0.0f;
	colorBlending.blendConstants[1] = 0.0f;
	colorBlending.blendConstants[2] = 0.0f;
	colorBlending.blendConstants[3] = 0.0f;

	std::vector<VkDynamicState> dynamicStateEnables = { VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR };

	VkPipelineDynamicStateCreateInfo dynamicState{};
	dynamicState.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
	dynamicState.pDynamicStates = dynamicStateEnables.data();
	dynamicState.dynamicStateCount = static_cast<u32>(dynamicStateEnables.size());

	VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
	pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
	pipelineLayoutInfo.setLayoutCount = 0;
	pipelineLayoutInfo.pSetLayouts = nullptr;
	pipelineLayoutInfo.pushConstantRangeCount = 0;
	pipelineLayoutInfo.pPushConstantRanges = nullptr;

	if (vkCreatePipelineLayout(renderer.device, &pipelineLayoutInfo, nullptr, &renderer.pipelineLayout) != VK_SUCCESS) {
		core::LogError("Failed to create pipeline layout");
		return false;
	}

	VkGraphicsPipelineCreateInfo pipelineInfo{};
	pipelineInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
	pipelineInfo.stageCount = 2;
	pipelineInfo.pStages = shaderStages.data();
	pipelineInfo.pVertexInputState = &vertexInputInfo;
	pipelineInfo.pInputAssemblyState = &inputAssembly;
	pipelineInfo.pViewportState = &viewportState;
	pipelineInfo.pRasterizationState = &rasterizer;
	//pipelineInfo.pMultisampleState = &multisampling;
	//pipelineInfo.pDepthStencilState = &depthStencil;
	pipelineInfo.pColorBlendState = &colorBlending;
	pipelineInfo.pDynamicState = &dynamicState;
	pipelineInfo.layout = renderer.pipelineLayout;
	pipelineInfo.renderPass = renderer.renderPass;
	pipelineInfo.subpass = 0;
	pipelineInfo.basePipelineHandle = VK_NULL_HANDLE;

	if (vkCreateGraphicsPipelines(renderer.device, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &renderer.graphicsPipeline) != VK_SUCCESS) {
		core::LogError("Failed to create graphics pipeline");
		return false;
	}
	vkDestroyShaderModule(renderer.device, vertShader, nullptr);
	vkDestroyShaderModule(renderer.device, fragShader, nullptr);

	return true;
}

bool vk_create_framebuffers(vulkan_renderer& renderer)
{
	renderer.swapChainFramebuffers.resize(renderer.swapChainImageViews.size());
	for (u32 i = 0; i < renderer.swapChainImageViews.size(); i++) {
		VkImageView attachments[] = {
			renderer.swapChainImageViews[i]
		};
		VkFramebufferCreateInfo framebufferInfo{};
		framebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
		framebufferInfo.renderPass = renderer.renderPass;
		framebufferInfo.attachmentCount = 1;
		framebufferInfo.pAttachments = attachments;
		framebufferInfo.width = renderer.swapChainExtent.width;
		framebufferInfo.height = renderer.swapChainExtent.height;
		framebufferInfo.layers = 1;
		if (vkCreateFramebuffer(renderer.device, &framebufferInfo, nullptr, &renderer.swapChainFramebuffers[i]) != VK_SUCCESS) {
			core::LogError("Failed to create framebuffer");
			return false;
		}
	}
}

bool vk_create_command_pool(vulkan_renderer& renderer)
{
	vulkan_indices queueFamilyIndices = vk_find_queue_families(renderer.physicalDevice, renderer.surface);

	VkCommandPoolCreateInfo poolInfo{};
	poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
	poolInfo.queueFamilyIndex = queueFamilyIndices.graphicsFamily.value();
	poolInfo.flags = 0; // Optional

	if (vkCreateCommandPool(renderer.device, &poolInfo, nullptr, &renderer.commandPool) != VK_SUCCESS) {
		core::LogError("Failed to create command pool");
		return false;
	}
	return true;
}

bool vk_create_command_buffer(vulkan_renderer& renderer)
{
	renderer.commandBuffer.resize(MAX_FRAMES_IN_FLIGHT);
	VkCommandBufferAllocateInfo allocInfo{};
	allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
	allocInfo.commandPool = renderer.commandPool;
	allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
	allocInfo.commandBufferCount = (u32) renderer.commandBuffer.size();

	if (vkAllocateCommandBuffers(renderer.device, &allocInfo, renderer.commandBuffer.data()) != VK_SUCCESS) {
		core::LogError("Failed to allocate command buffers");
		return false;
	}
	return true;
}

bool vk_create_sync_objects(vulkan_renderer& renderer)
{
	renderer.imageAvailableSemaphore.resize(MAX_FRAMES_IN_FLIGHT);
	renderer.renderFinishedSemaphore.resize(MAX_FRAMES_IN_FLIGHT);
	renderer.inFlightFence.resize(MAX_FRAMES_IN_FLIGHT);

	VkSemaphoreCreateInfo semaphoreInfo{};
	semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

	VkFenceCreateInfo fenceInfo{};
	fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
	fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

	for (u32 i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
		if (vkCreateSemaphore(renderer.device, &semaphoreInfo, nullptr, &renderer.imageAvailableSemaphore[i]) != VK_SUCCESS ||
			vkCreateSemaphore(renderer.device, &semaphoreInfo, nullptr, &renderer.renderFinishedSemaphore[i]) != VK_SUCCESS ||
			vkCreateFence(renderer.device, &fenceInfo, nullptr, &renderer.inFlightFence[i]) != VK_SUCCESS) {
			core::LogError("Failed to create semaphores");
			return false;
		}
	}

	return true;
}

void vk_test_data_populate(vulkan_renderer& renderer, gpu_mesh_buffer& one, std::vector<std::shared_ptr<MeshDataTransferUnit>>& two) {
	std::array<vertex_test, 4> vertices = {
		vertex_test{{0.0f, -0.5f}, {1.0f, 0.0f, 0.0f}},
		vertex_test{{0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}},
		vertex_test{{-0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}},
		vertex_test{{0.0f, 0.5f}, {1.0f, 1.0f, 1.0f}}
	};
	std::array<u32, 6> indices = { 0, 1, 2, 2, 3, 0 };

	//vk_upload
	vk_upload_mesh(one, renderer.device, renderer.allocator,indices,vertices);
	//std::vector<std::shared_ptr<MeshDataTransferUnit>> *mt = new std::vector<std::shared_ptr<MeshDataTransferUnit>>();
	load_mesh("../../../tests/render_test/assets/teapot.gltf", two, renderer.device, renderer.allocator);
	
}

void vk_test_draw_frame(vulkan_renderer& renderer, gpu_mesh_buffer& meshBuffer, VkCommandBuffer& commandBuffer) {
	vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, renderer.graphicsPipeline);

	//world matrix constant
	//settlement::math::Mat4f worldMatrix = settlement::math::MAT4F_IDENTITY;//70% chance this is wrong
	gpu_constraints constraints = {
		GLM_MAT4_IDENTITY_INIT,
		meshBuffer.vertexBufferAddress
	};
	//constraints.worldMatrix = GLM_MAT4_IDENTITY_INIT;
	//mat4 worldMatrix = GLM_MAT4_IDENTITY_INIT;
	
}

bool record_command_buffer(VkCommandBuffer& commandBuffer ,vulkan_renderer& renderer, u32 imageIndex) {
	VkCommandBufferBeginInfo beginInfo{};
	beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	if (vkBeginCommandBuffer(commandBuffer, &beginInfo) != VK_SUCCESS) {
		core::LogError("Failed to begin recording command buffer");
		return false;
	}

	VkRenderPassBeginInfo renderPassInfo{};
	renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
	renderPassInfo.renderPass = renderer.renderPass;
	renderPassInfo.framebuffer = renderer.swapChainFramebuffers[imageIndex];
	renderPassInfo.renderArea.offset = { 0, 0 };
	renderPassInfo.renderArea.extent = renderer.swapChainExtent;
	//renderer.clearColorR += 0.01;
	VkClearValue clearColor = { {{renderer.clearColorR, 0.0f, 0.0f, 1.0f}} };
	renderPassInfo.clearValueCount = 1;
	renderPassInfo.pClearValues = &clearColor;

	vkCmdBeginRenderPass(commandBuffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);
		vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, renderer.graphicsPipeline);
		
		VkViewport viewport{};
		viewport.x = 0.0f;
		viewport.y = 0.0f;
		viewport.width = static_cast<float>(renderer.swapChainExtent.width);
		viewport.height = static_cast<float>(renderer.swapChainExtent.height);
		viewport.minDepth = 0.0f;
		viewport.maxDepth = 1.0f;
		vkCmdSetViewport(commandBuffer, 0, 1, &viewport);

		VkRect2D scissor{};
		scissor.offset = { 0, 0 };
		scissor.extent = renderer.swapChainExtent;
		vkCmdSetScissor(commandBuffer, 0, 1, &scissor);

		vkCmdDraw(commandBuffer, 3, 1, 0, 0);
	vkCmdEndRenderPass(commandBuffer);
	if (vkEndCommandBuffer(commandBuffer) != VK_SUCCESS) {
		core::LogError("Failed to record command buffer");
		return false;
	}
}

void vk_recreate_swap_chain(vulkan_renderer& renderer)
{
	vkDeviceWaitIdle(renderer.device);
	vk_cleanup_swap_chain(renderer);

	if (!vk_create_swap_chain(renderer.surface, nullptr, renderer)) {
		core::LogError("Failed to recreate swap chain");
	}
	if (!vk_create_image_views(renderer)) {
		core::LogError("Failed to recreate image views");
	}
	if (!vk_create_render_pass(renderer)) {
		core::LogError("Failed to recreate render pass");
	}

}

void vk_cleanup_swap_chain(vulkan_renderer& renderer)
{
	for (size_t i = 0; i < renderer.swapChainFramebuffers.size(); i++) {
		vkDestroyFramebuffer(renderer.device, renderer.swapChainFramebuffers[i], nullptr);
	}

	for (size_t i = 0; i < renderer.swapChainImageViews.size(); i++) {
		vkDestroyImageView(renderer.device, renderer.swapChainImageViews[i], nullptr);
	}

	vkDestroySwapchainKHR(renderer.device, renderer.swapChain, nullptr);

}

void vk_destroy_renderer(vulkan_renderer& renderer) 
{
	vk_cleanup_swap_chain(renderer);

	for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
		vkDestroySemaphore(renderer.device, renderer.imageAvailableSemaphore[i], nullptr);
		vkDestroySemaphore(renderer.device, renderer.renderFinishedSemaphore[i], nullptr);
		vkDestroyFence(renderer.device, renderer.inFlightFence[i], nullptr);
	}
	for (auto framebuffer : renderer.swapChainFramebuffers) {
		vkDestroyFramebuffer(renderer.device, framebuffer, nullptr);
	}
	vkDestroyPipeline(renderer.device, renderer.graphicsPipeline, nullptr);
	vkDestroyPipelineLayout(renderer.device, renderer.pipelineLayout, nullptr);
	vkDestroyRenderPass(renderer.device, renderer.renderPass, nullptr);
	for (auto imageView : renderer.swapChainImageViews) {
		vkDestroyImageView(renderer.device, imageView, nullptr);
	}
    vkDestroySwapchainKHR(renderer.device, renderer.swapChain, nullptr);
	vkDestroyDevice(renderer.device, nullptr);
    vkDestroySurfaceKHR(renderer.instance, renderer.surface, nullptr);
	vkDestroyInstance(renderer.instance, nullptr);
}

//vertex buffer
VkVertexInputBindingDescription get_binding_description(vertex_test vertex) {
	VkVertexInputBindingDescription bindingDescription{};
	bindingDescription.binding = 0;
	bindingDescription.stride = sizeof(vertex);
	bindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
	return bindingDescription;
}

std::array<VkVertexInputAttributeDescription,2> get_attribute_description(vertex_test vertex) 
{
	std::array<VkVertexInputAttributeDescription, 2> attributeDescriptions{};
	attributeDescriptions[0].binding = 0;
	attributeDescriptions[0].location = 0;
	attributeDescriptions[0].format = VK_FORMAT_R32G32B32_SFLOAT;
	attributeDescriptions[0].offset = offsetof(vertex_test, pos);
	attributeDescriptions[1].binding = 0;
	attributeDescriptions[1].location = 1;
	attributeDescriptions[1].format = VK_FORMAT_R32G32B32_SFLOAT;
	attributeDescriptions[1].offset = offsetof(vertex_test, color);

	return attributeDescriptions;
}

bool vk_create_buffer(VmaAllocator allocator, size_t allocSize, VkBufferUsageFlags usage, VmaMemoryUsage memoryUsage, vulkan_buffer& buffer)
{
	VkBufferCreateInfo bufferInfo;
	bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	bufferInfo.pNext = nullptr;
	bufferInfo.size = allocSize;
	bufferInfo.usage = usage;

	VmaAllocationCreateInfo allocInfo = {};
	allocInfo.usage = memoryUsage;
	allocInfo.flags = VMA_ALLOCATION_CREATE_MAPPED_BIT;

if (vmaCreateBuffer(allocator, &bufferInfo, &allocInfo, &buffer.buffer, &buffer.allocation, &buffer.info) != VK_SUCCESS) {
		core::LogError("Failed to create vertex buffer");
		return false;
	}
	return true;
}

void vk_destroy_vertex_buffer(VmaAllocator allocator, vulkan_buffer& buffer) {
	vmaDestroyBuffer(allocator, buffer.buffer, buffer.allocation);
}



//mesh loading

bool vk_upload_mesh(gpu_mesh_buffer& g,VkDevice device, VmaAllocator allocator ,std::span<u32> indices, std::span<vertex_test> vertices) 
{
	const size_t vertexBufferSize = sizeof(vertex_test) * vertices.size();
	const size_t indexBufferSize= sizeof(u32) * indices.size();

	if(!vk_create_buffer(allocator, vertexBufferSize, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, VMA_MEMORY_USAGE_CPU_TO_GPU, g.vertexBuffer) != VK_SUCCESS)
		return false;
	VkBufferDeviceAddressInfo bufferDeviceAI{};
	bufferDeviceAI.sType = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO;
	bufferDeviceAI.buffer = g.vertexBuffer.buffer;

	VkDeviceAddress vertexBufferDeviceAddress = vkGetBufferDeviceAddress(device, &bufferDeviceAI);
	g.vertexBufferAddress = vertexBufferDeviceAddress;

	if(!vk_create_buffer(allocator, indexBufferSize, VK_BUFFER_USAGE_INDEX_BUFFER_BIT, VMA_MEMORY_USAGE_CPU_TO_GPU, g.indexBuffer) != VK_SUCCESS)
		return false;
	vulkan_buffer stagingBuffer = {};
	if(!vk_create_buffer(allocator, vertexBufferSize + indexBufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VMA_MEMORY_USAGE_CPU_ONLY, stagingBuffer) != VK_SUCCESS)
		return false;
	return true;
}
/*
bool mesh_test::upload_mesh(std::vector<u32> indicies, std::vector<u32> verticies) {
	const size_t vertexBufferSize = sizeof(vertex_test) * verticies.size();
	const size_t indexBufferSize = sizeof(u32) * indicies.size();
	
	gpu_mesh_buffer g;

	if (!vk_create_buffer(allocator, vertexBufferSize, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, VMA_MEMORY_USAGE_CPU_TO_GPU, g.vertexBuffer))
		return false;
}
*/
bool mesh_test::load_from_gltf(const char* fileName) {

	return true;
}
