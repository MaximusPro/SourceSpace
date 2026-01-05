// SourceSpace.cpp : Defines the entry point for the application.
//

#include "SourceSpace.h"

using namespace std;
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <sstream>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Config {
	const char* window_title;
	int width;
	int height;
	bool window_resizable;
	bool window_fullscreen;
	const char* ApplicationName = "SourceSpace";
	const char* EngineName = "SourceSpace Engine";
	VkAllocationCallbacks* allocator;
}Config;
typedef struct Window {
	GLFWmonitor* window_monitor;
	GLFWwindow* window;

	VkSurfaceKHR Surface;
	uint32_t ImageCount;
	VkSwapchainKHR Swapchain; // Vulkan swapchain
	VkImage* Images;
	VkImageView* ImageViews;
}Window;
typedef struct Context {
	uint32_t api_version;
	uint32_t queueFamily; // Default value indicating no queue family selected

	VkInstance Instance;
	VkPhysicalDevice PhysicalDevice;
	VkDevice Device;
	VkQueue Queue; // Vulkan queu
}Context;
typedef struct Renderer {
	bool recreateSwapchain;
	int frameBufferWidth;
	int frameBufferHeight;
	VkFormat Format;
	VkColorSpaceKHR ColorSpace;
	VkExtent2D ImageExtent;
	uint32_t swapchainBuffering;
	VkComponentMapping swapchainComponentsMapping;
	VkPipeline graphics_pipeline;
}Renderer;
typedef struct State {
	//VkSwapchainKHR handle;
	Config config;
	Window window;
	Context context;
	Renderer renderer;
	
}State;

void glfwErrorCallback(int error, const char* description) {
	stringstream ErrorMassage;
	ASSERT(error == NULL, ErrorMassage);
	// Write the error to logger
}

void ExitCallback() {
	glfwTerminate();
	// Write the exit code to logger
}

void SetupErrorHandling() {
	glfwSetErrorCallback(glfwErrorCallback);
	atexit(ExitCallback);
}


void CreateWindow(State* state)
{
	glfwInit();
	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	glfwWindowHint(GLFW_RESIZABLE, state->config.window_resizable);
	if (state->config.window_fullscreen) {
		state->window.window_monitor = glfwGetPrimaryMonitor();
		const GLFWvidmode* mode = glfwGetVideoMode(state->window.window_monitor);
		state->config.width = mode->width;
		state->config.height = mode->height;
		state->renderer.recreateSwapchain = true;
	}
	else {
		state->window.window_monitor = NULL;
	}
	state->window.window = glfwCreateWindow(state->config.width, state->config.height, state->config.window_title, state->window.window_monitor, NULL);
	glfwSetWindowUserPointer(state->window.window, state);
}

//void CreateInstance(State* state)
//{
//	uint32_t extansionCount;
//	const char** required_extansions = glfwGetRequiredInstanceExtensions(&extansionCount);
//	vector<const char*> extensions(required_extansions, required_extansions + extansionCount);
//
//#ifdef _DEBUG
//	const char* validationLayers[] = { "VK_LAYER_KHRONOS_validation" };
//	uint32_t layerCount = 1;
//#else
//	const char* validationLayers[] = { };
//	uint32_t layerCount = 0;
//#endif
//
//	VkApplicationInfo appInfo = {
//		.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
//		.pApplicationName = state->config.ApplicationName,
//		.applicationVersion = VK_MAKE_VERSION(1,0,0),
//		.pEngineName = state->config.EngineName,
//		.engineVersion = VK_MAKE_VERSION(1,0,0),
//		.apiVersion = state->context.api_version,
//	};
//
//	VkInstanceCreateInfo instanceCreateInfo = {
//	.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
//	.pApplicationInfo = &appInfo,
//		.enabledLayerCount = layerCount,
//		.ppEnabledLayerNames = validationLayers,
//		.enabledExtensionCount = (uint32_t)extensions.size(),
//		.ppEnabledExtensionNames = extensions.data(),
//	};
//	VkResult result = vkCreateInstance(&instanceCreateInfo, state->config.allocator, &state->context.Instance);
//	CoutASSERT(result == VK_SUCCESS, "Couldn't create instance");
//	if (result != VK_SUCCESS) {
//		cout << "Не удалось создать VkInstance! Код ошибки: " << result << endl;
//		exit(-1);
//	}
//}

void CreateInstance(State* state)
{
	// ЭТО САМАЯ ВАЖНАЯ СТРОКА — без неё всегда будет exception!
	uint32_t glfwExtCount = 0;
	const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtCount);

	// Если по какой-то причине GLFW не отдал расширения — выходим сразу
	if (!glfwExtensions) {
		cout << "GLFW не смог дать требуемые расширения Vulkan!" << endl;
		exit(-1);
	}

	const char* const* enabledLayers = nullptr;
	uint32_t enabledLayerCount = 0;

#ifdef _DEBUG
	static const char* validationLayers[] = { "VK_LAYER_KHRONOS_validation" };
	enabledLayers = validationLayers;
	enabledLayerCount = 1;
#endif

	VkApplicationInfo appInfo = {};
	appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
	appInfo.pApplicationName = state->config.ApplicationName;
	appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
	appInfo.pEngineName = state->config.EngineName;
	appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
	appInfo.apiVersion = state->context.api_version;

	VkInstanceCreateInfo createInfo = {};
	createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
	createInfo.pApplicationInfo = &appInfo;
	createInfo.enabledLayerCount = enabledLayerCount;
	createInfo.ppEnabledLayerNames = enabledLayers;
	createInfo.enabledExtensionCount = glfwExtCount;
	createInfo.ppEnabledExtensionNames = glfwExtensions;  
	state->config.allocator = NULL;
	VkResult result = vkCreateInstance(&createInfo, state->config.allocator, &state->context.Instance);
	CoutASSERT(result == VK_SUCCESS, "Couldn't create instance");
}
void LogInfo()
{
	uint32_t InstanceApiVersion;
	vkEnumerateInstanceVersion(&InstanceApiVersion);
	uint32_t apiVersionVariant = VK_API_VERSION_VARIANT(InstanceApiVersion);
	uint32_t apiVersionMajor = VK_API_VERSION_MAJOR(InstanceApiVersion);
	uint32_t apiVersionMinor = VK_API_VERSION_MINOR(InstanceApiVersion);
	uint32_t apiVersionPatch = VK_API_VERSION_PATCH(InstanceApiVersion);
	printf("Vulkan API %i.%i.%i.%i\n", apiVersionVariant, apiVersionMajor, apiVersionMinor, apiVersionPatch);
	printf("GLFW %s\n", glfwGetVersionString());
}

void SelectPhysicalDevice(State* state)
{
	uint32_t count;
	VkResult result = vkEnumeratePhysicalDevices(state->context.Instance, &count, NULL);
	CoutASSERT(result == VK_SUCCESS, "Failed to enumerate physical devices: ");
	//cout << "VkResult: " << result << endl;
	//cout << StreamASSERT(!vkEnumeratePhysicalDevices(state->Instance, &count, NULL), "Failed to enumerate physical devices: ").str() << endl;
	if (count == 0) {
		CoutASSERT(count != 0, "No physical devices found: ");
		//cout << StreamASSERT(count == 0, "No physical devices found").str() << endl;
		return;
	} else printf("Physical devices count: %d\n", count);
	uint32_t One = 1;
	result = vkEnumeratePhysicalDevices(state->context.Instance, &One, NULL);
	CoutASSERT(result == VK_SUCCESS, "Failed to enumerate physical devices count: ");
	VkPhysicalDevice* physicalDevices = new VkPhysicalDevice[count];
	CoutASSERT(vkEnumeratePhysicalDevices(state->context.Instance, &One, physicalDevices) == VK_SUCCESS, "Couldn't enumerate pysical devices: ");
	state->context.PhysicalDevice = physicalDevices[0]; // Select the first physical device
	/*
	VkPhysicalDeviceProperties deviceProperties;
	deviceProperties = {
		.apiVersion = state->api_version,
		.deviceType = VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU, // Default to discrete GPU
		.deviceName = "Device1", // Placeholder name
		.vendorID = 0, // Placeholder vendor ID
	};
	*/
	//cout << "VkResult: " << result << endl;
	 //cout << StreamASSERT(!vkEnumeratePhysicalDevices(state->Instance, &One, &state->PhysicalDevice), "Couldn't enumerate physical devices count: ").str();
}
void CreateSurface(State* state)
{
	CoutASSERT(glfwCreateWindowSurface(state->context.Instance, state->window.window, state->config.allocator, &state->window.Surface) == VK_SUCCESS, "Couldn't create window surface: ");
	if (state->window.Surface == VK_NULL_HANDLE) {
		CoutASSERT(state->window.Surface == VK_NULL_HANDLE, "Failed to create window surface: ");
		//cout << StreamASSERT(state->Surface == VK_NULL_HANDLE, "Failed to create window surface: ").str() << endl;
		return;
	}
	else printf("Window surface created successfully.\n");
}
void SelectQueueFamily(State* state)
{
	
	state->context.queueFamily = UINT32_MAX;
	uint32_t count;

	vkGetPhysicalDeviceQueueFamilyProperties(state->context.PhysicalDevice, &count, NULL);
	VkQueueFamilyProperties* queueFamilies = new VkQueueFamilyProperties[count];
	CoutASSERT(queueFamilies != NULL, "Couldn't allocate memory for queue families: ");
	//cout << StreamASSERT(queueFamilies != NULL, "Couldn't allocate memory: ").str();
	vkGetPhysicalDeviceQueueFamilyProperties(state->context.PhysicalDevice, &count, queueFamilies);
	for (uint32_t queueFamilyIndex = 0; queueFamilyIndex < count; ++queueFamilyIndex) {
		const VkQueueFamilyProperties& properties = queueFamilies[queueFamilyIndex];
		if (properties.queueFlags & VK_QUEUE_GRAPHICS_BIT && glfwGetPhysicalDevicePresentationSupport(state->context.Instance, state->context.PhysicalDevice, queueFamilyIndex)) 
		{
			state->context.queueFamily = queueFamilyIndex;
			//state->PhysicalDevice = state->PhysicalDevice;
			//printf("Selected queue family index: %d\n", queueFamilyIndex);
			break;
		}

	}
	CoutASSERT(state->context.queueFamily != UINT32_MAX, "No suitable queue family found: ");
	//cout << StreamASSERT(state->queueFamily != UINT32_MAX, "No suitable queue family found: ").str();
	delete[] queueFamilies;
	
}

void CreateDevice(State* state)
{
	//const float* QueuePriorities = new float[1] { 1.0f }; // Priority of the queue
	const char* devExt[] = { "VK_KHR_swapchain" };
	float priority = 1.0f;
	VkDeviceQueueCreateInfo queueInfo = {
		.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
		.queueFamilyIndex = state->context.queueFamily,
		.queueCount = 1,
		.pQueuePriorities = &priority // Priority of the queue
	};
	//const char* EnabledExtansionNames = VK_KHR_SWAPCHAIN_EXTENSION_NAME; // No special features requested
	VkDeviceCreateInfo deviceCreateInfo = {
		.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
		.queueCreateInfoCount = 1,
		.pQueueCreateInfos = &queueInfo,
		
		.enabledExtensionCount = 1, 
		.ppEnabledExtensionNames = devExt,
	};
	CoutASSERT(vkCreateDevice(state->context.PhysicalDevice, &deviceCreateInfo, state->config.allocator, &state->context.Device) == VK_SUCCESS, "Couldn't create device: ");
	//cout << StreamASSERT(!vkCreateDevice(state->PhysicalDevice, &deviceCreateInfo, state->allocator, &state->Device), "Couldn't create device: ").str();
}

void getQueue(State* state)
{
	vkGetDeviceQueue(state->context.Device, state->context.queueFamily, 0, &state->context.Queue);
}

uint32_t clamp(uint32_t value, uint32_t min, uint32_t max) {
	if (value < min) return min;
	if (value > max) return max;
	return value;
}

VkSurfaceCapabilitiesKHR surfaceCapabilitiesGet(const State* state) {
	VkSurfaceCapabilitiesKHR capabilities;
	VkResult Resault = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(state->context.PhysicalDevice, state->window.Surface, &capabilities);
	CoutASSERT(Resault == VK_SUCCESS, "");
		return capabilities;
}

VkSurfaceFormatKHR surfaceFormatsSelect(const State* state) {
	uint32_t formatCount;
	CoutASSERT(vkGetPhysicalDeviceSurfaceFormatsKHR(state->context.PhysicalDevice, state->window.Surface, &formatCount, NULL) == VK_SUCCESS, "Couldn't get surface formats count")
		VkSurfaceFormatKHR* formats = new VkSurfaceFormatKHR[formatCount];
	CoutASSERT(formats != nullptr, "Couldn't allocate formats memory")
		CoutASSERT(vkGetPhysicalDeviceSurfaceFormatsKHR(state->context.PhysicalDevice, state->window.Surface, &formatCount, formats) == VK_SUCCESS, "Couldn't get surface formats")

		uint32_t formatIndex = 0;

	for (int i = 0; i < formatCount; ++i) {
		VkSurfaceFormatKHR format = formats[i];
		if (format.colorSpace == VK_COLORSPACE_SRGB_NONLINEAR_KHR && format.format == VK_FORMAT_B8G8R8A8_SRGB) {
			formatIndex = i;
			break;
		}
	}

	VkSurfaceFormatKHR format = formats[formatIndex];
	delete[] formats;
	return format;
}

VkPresentModeKHR surfacePresentModesSelect(const State* state) {
	VkPresentModeKHR presentMode = VK_PRESENT_MODE_FIFO_KHR;
	uint32_t presentModeCount;
	CoutASSERT(vkGetPhysicalDeviceSurfacePresentModesKHR(state->context.PhysicalDevice, state->window.Surface, &presentModeCount, NULL) == VK_SUCCESS, "Couldn't get surface present modes count")
		VkPresentModeKHR* presentModes = new VkPresentModeKHR[presentModeCount];
	CoutASSERT(presentModes != nullptr, "Couldn't allocate present modes memory")
		CoutASSERT(vkGetPhysicalDeviceSurfacePresentModesKHR(state->context.PhysicalDevice, state->window.Surface, &presentModeCount, presentModes) == VK_SUCCESS, "Couldn't get surface present modes")

		uint32_t presentModeIndex = UINT32_MAX;

	for (int i = 0; i < presentModeCount; ++i) {
		VkPresentModeKHR mode = presentModes[i];
		if (mode == VK_PRESENT_MODE_MAILBOX_KHR) {
			presentModeIndex = i;
			break;
		}
	}

	if (presentModeIndex != UINT32_MAX) {
		presentMode = presentModes[presentModeIndex];
	}

	delete[] presentModes;
	return presentMode;
}

void swapchainImagesGet(State* state) {
	CoutASSERT(vkGetSwapchainImagesKHR(state->context.Device, state->window.Swapchain, &state->window.ImageCount, NULL) == VK_SUCCESS, "Couldn't get swapchain images count")
		state->window.Images = new VkImage[state->window.ImageCount];
	CoutASSERT(state->window.Images != nullptr, "Couldn't allocate memory for swapchain images")
		CoutASSERT(vkGetSwapchainImagesKHR(state->context.Device, state->window.Swapchain, &state->window.ImageCount, state->window.Images) == VK_SUCCESS, "Couldn't get swapchain images")
}

void swapchainImageViewsCreate(State* state) {
	state->window.ImageViews = new VkImageView[state->window.ImageCount];
	CoutASSERT(state->window.ImageViews != nullptr, "Couldn't allocate memory for swapchain image views")

		for (int i = 0; i < state->window.ImageCount; ++i) {
			VkImageSubresourceRange ImageSubresource = {
			.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
			.levelCount = 1,
			.layerCount = 1,
			};
			VkImageViewCreateInfo ViewCreateInfo = {
				.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
				.image = state->window.Images[i],
				.viewType = VK_IMAGE_VIEW_TYPE_2D,
				.format = state->renderer.Format,
				.components = state->renderer.swapchainComponentsMapping,
				.subresourceRange = ImageSubresource,
				
			};
			CoutASSERT(vkCreateImageView(state->context.Device, &ViewCreateInfo, state->config.allocator, &state->window.ImageViews[i]) == VK_SUCCESS, "Couldn't create image view %i", i)
		}
}

void CreateSwapchain(State* state)
{
	VkSurfaceCapabilitiesKHR capabilities = surfaceCapabilitiesGet(state);
	VkSurfaceFormatKHR surfaceFormat = surfaceFormatsSelect(state);
	VkPresentModeKHR presentMode = surfacePresentModesSelect(state);
	state->renderer.Format = surfaceFormat.format;
	state->renderer.ColorSpace = surfaceFormat.colorSpace;
	state->renderer.ImageExtent = capabilities.currentExtent;
	state->renderer.swapchainBuffering = 3;
	VkSwapchainCreateInfoKHR createInfo = {
		.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
		.surface = state->window.Surface,
		.minImageCount = clamp(state->renderer.swapchainBuffering, capabilities.minImageCount, capabilities.maxImageCount ? capabilities.maxImageCount: UINT32_MAX), 
		.imageFormat = state->renderer.Format, // Common format
		.imageColorSpace = state->renderer.ColorSpace, // Common color space
		.imageExtent = state->renderer.ImageExtent, // Size of the swapchain images
		.imageArrayLayers = 1, // Single layer for 2D images
		.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT, // Used for rendering
		.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE, // Exclusive access to the queue family
		.queueFamilyIndexCount = 1, // Single queue family
		.pQueueFamilyIndices = &state->context.queueFamily,// Use the selected queue family
		.preTransform = capabilities.currentTransform, // No transformation
		.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR, // Opaque alpha
		.presentMode = presentMode, // Vsync mode
		.clipped = VK_TRUE, // Clipping enabled
		.oldSwapchain = VK_NULL_HANDLE, // No previous swapchain
	};
	CoutASSERT(vkCreateSwapchainKHR(state->context.Device, &createInfo, state->config.allocator, &state->window.Swapchain) == VK_SUCCESS, "Couldn't create Swapchain: ")
	swapchainImagesGet(state);
	swapchainImageViewsCreate(state);
}
std::vector<uint32_t*>* LoadingShaders()
{
	std::vector<uint32_t*> Shaders;
	ifstream FragShader("C:/Users/Max/source/repos/SourceSpace/SourceSpace/Renderer/frag.spv", ios::binary);
	ifstream VertShader("C:/Users/Max/source/repos/SourceSpace/SourceSpace/Renderer/vert.spv", ios::binary);
	if (!FragShader || !VertShader)
	{
		cout << "ERROR: Shaders files is not loaded!" << endl;
		return NULL;
	}
	FragShader.seekg(0, ios::end);
	VertShader.seekg(0, ios::end);
	streampos FragPos = FragShader.tellg();
	streampos VertPos = VertShader.tellg();
	int FragIntSize = static_cast<int>(FragPos);
	int VertIntSize = static_cast<int>(VertPos);
	FragShader.seekg(0, ios::beg);
	VertShader.seekg(0, ios::beg);
	if (FragIntSize == 0 || VertIntSize == 0)
	{
		cout << "ERROR: Shaders size of files equal NULL!" << endl;
		return NULL;
	}
	char* ReadCharFragShader = new char[FragIntSize];
	char* ReadCharVertShader = new char[VertIntSize];
	FragShader.read(ReadCharFragShader, FragIntSize);
	VertShader.read(ReadCharVertShader, VertIntSize);
	uint32_t* UINTFragShader = new uint32_t[FragIntSize / sizeof(uint32_t)];
	uint32_t* UINTVertShader = new uint32_t[VertIntSize / sizeof(uint32_t)];
	for (int i = 0; i < FragIntSize / sizeof(uint32_t); i++)
		memcpy(&UINTFragShader[i], &ReadCharFragShader[i * sizeof(uint32_t)], sizeof(uint32_t));
	for (int i = 0; i < VertIntSize / sizeof(uint32_t); i++)
		memcpy(&UINTVertShader[i], &ReadCharVertShader[i * sizeof(uint32_t)], sizeof(uint32_t));
	Shaders.push_back(UINTFragShader);
	Shaders.push_back(UINTVertShader);
	delete[]ReadCharFragShader;
	delete[]ReadCharVertShader;
		return &Shaders;
}

void DestroyShaders(vector<uint32_t*> Shaders)
{
	for (auto IShader : Shaders)
		delete[] IShader;
}
// Correct the typo in the structure name from "VkGraphicsPiplineCreateInfo" to "VkGraphicsPipelineCreateInfo"
void rendereCreate(State* state)
{
	vector<uint32_t*> Shaders = *LoadingShaders();

   VkGraphicsPipelineCreateInfo Info = // Corrected structure name
   {
       .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
       .pNext = nullptr,
       .flags = 0,
       .stageCount = 0, // Placeholder, should be set to the number of shader stages
       .pStages = nullptr, // Placeholder, should point to an array of VkPipelineShaderStageCreateInfo
       .pVertexInputState = nullptr, // Placeholder, should point to a VkPipelineVertexInputStateCreateInfo
       .pInputAssemblyState = nullptr, // Placeholder, should point to a VkPipelineInputAssemblyStateCreateInfo
       .pViewportState = nullptr, // Placeholder, should point to a VkPipelineViewportStateCreateInfo
       .pRasterizationState = nullptr, // Placeholder, should point to a VkPipelineRasterizationStateCreateInfo
       .pMultisampleState = nullptr, // Placeholder, should point to a VkPipelineMultisampleStateCreateInfo
       .pDepthStencilState = nullptr, // Optional, should point to a VkPipelineDepthStencilStateCreateInfo
       .pColorBlendState = nullptr, // Placeholder, should point to a VkPipelineColorBlendStateCreateInfo
       .pDynamicState = nullptr, // Optional, should point to a VkPipelineDynamicStateCreateInfo
       .layout = VK_NULL_HANDLE, // Placeholder, should be set to a valid VkPipelineLayout
       .renderPass = VK_NULL_HANDLE, // Placeholder, should be set to a valid VkRenderPass
       .subpass = 0, // Subpass index within the render pass
       .basePipelineHandle = VK_NULL_HANDLE, // Optional, used for pipeline derivatives
       .basePipelineIndex = -1 // Optional, used for pipeline derivatives
   };

   vkCreateGraphicsPipelines(state->context.Device, VK_NULL_HANDLE, 1, &Info, state->config.allocator, &state->renderer.graphics_pipeline);
}

void renderDestroy(State* state)
{

}

void Init(State* state)
{
	// Initialize GLFW
	SetupErrorHandling();
	LogInfo();
	CreateWindow(state);
	CreateInstance(state);
	SelectPhysicalDevice(state);
	CreateSurface(state);
	SelectQueueFamily(state);
	CreateDevice(state);
	CreateSwapchain(state);
	/*getQueue(state); */
}


void Loop(State* state)
{
	// Main loop
	try {
		while (!glfwWindowShouldClose(state->window.window)) {
			glfwPollEvents();
			glfwSwapBuffers(state->window.window);
			if (state->renderer.recreateSwapchain){
				state->renderer.recreateSwapchain = false;
				cout << "Recreated Swapchain!" << endl;
				CreateSwapchain(state);
			}

			uint32_t ImageIndex;

			vkAcquireNextImageKHR(state->context.Device, state->window.Swapchain, UINT64_MAX, NULL, NULL, &ImageIndex);
			VkPresentInfoKHR PI = {
				.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
				.swapchainCount = 1,
				.pSwapchains = &state->window.Swapchain,
				.pImageIndices = &(ImageIndex),
				
				
			};
			VkResult result = vkQueuePresentKHR(state->context.Queue, &PI);
			if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR)
			{
				state->renderer.recreateSwapchain = true;
				//CreateSwapchain(state);
			}
		}
	}
	catch (const std::exception& e) {
		stringstream ErrorMassage;
		ErrorMassage << "Exception: " << e.what();
		ASSERT(false, ErrorMassage);
		cout << ErrorMassage.str() << endl;
	}
}

void swapchainDestroy(State* state) {
	for (int i = 0; i < state->window.ImageCount; ++i) {
		vkDestroyImageView(state->context.Device, state->window.ImageViews[i], state->config.allocator);
	}
	free(state->window.ImageViews);
	free(state->window.Images);

	vkDestroySwapchainKHR(state->context.Device, state->window.Swapchain, state->config.allocator);
}

void CleanUp(State* state)
{
	swapchainDestroy(state);
	vkDestroyDevice(state->context.Device, state->config.allocator);
	vkDestroySurfaceKHR(state->context.Instance, state->window.Surface, state->config.allocator);
	glfwDestroyWindow(state->window.window);
	vkDestroyInstance(state->context.Instance, state->config.allocator);
	state->window.window = NULL;
}
int main()
{
	State state;
	state.config.window_title = "SourceSpace";
	state.config.ApplicationName = "SourceSpace";
	state.config.EngineName = "SourceSpace Engine";
	state.config.width = 720;
	state.config.height = 480;
	state.config.window_resizable = true;
	state.config.window_fullscreen = false;
	state.context.api_version = VK_API_VERSION_1_0;
	Init(&state);
	//Loop(&state);
	CleanUp(&state);

	return EXIT_SUCCESS;
}