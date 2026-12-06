/* Headless Vulkan 1.0 Hardware 3D Backend for Phantasy Star Zero (Windows, Linux, macOS).
 *
 * Dynamically loads vulkan-1.dll / libvulkan.so.1 / libvulkan.1.dylib at runtime (zero
 * link-time Vulkan SDK dependency) and uses precompiled, spirv-val-verified SPIR-V shaders
 * from psz_gpu_vk_spv.h. Renders DS 3D scenes into an offscreen B8G8R8A8_UNORM + Depth
 * framebuffer with hardware alpha-test Pass 0 and premultiplied SrcOver Pass 1.
 */
#include "psz_gpu_types.h"
#include "psz_vk_mini.h"
#include "psz_gpu_vk_spv.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
typedef HMODULE PszDynLib;
static PszDynLib psz_dlopen_vk(void) { return LoadLibraryA("vulkan-1.dll"); }
static void *psz_dlsym_vk(PszDynLib h, const char *n) { return (void *)GetProcAddress(h, n); }
static void psz_dlclose_vk(PszDynLib h) { if (h) FreeLibrary(h); }
#else
#include <dlfcn.h>
typedef void *PszDynLib;
static PszDynLib psz_dlopen_vk(void) {
#ifdef __APPLE__
    static const char *k_paths[] = {
        "libvulkan.1.dylib",
        "/opt/homebrew/lib/libvulkan.1.dylib",
        "/usr/local/lib/libvulkan.1.dylib",
        "libMoltenVK.dylib",
        NULL
    };
#else
    static const char *k_paths[] = {
        "libvulkan.so.1",
        "libvulkan.so",
        NULL
    };
#endif
    for (int i = 0; k_paths[i]; i++) {
        void *h = dlopen(k_paths[i], RTLD_NOW | RTLD_LOCAL);
        if (h) return h;
    }
    return NULL;
}
static void *psz_dlsym_vk(PszDynLib h, const char *n) { return dlsym(h, n); }
static void psz_dlclose_vk(PszDynLib h) { if (h) dlclose(h); }
#endif

/* Vulkan function pointer typedefs */
typedef VkResult (VKAPI_PTR *PFN_vkEnumerateInstanceExtensionProperties)(const char *, uint32_t *, VkExtensionProperties *);
typedef VkResult (VKAPI_PTR *PFN_vkCreateInstance)(const VkInstanceCreateInfo *, const void *, VkInstance *);
typedef void     (VKAPI_PTR *PFN_vkDestroyInstance)(VkInstance, const void *);
typedef VkResult (VKAPI_PTR *PFN_vkEnumeratePhysicalDevices)(VkInstance, uint32_t *, VkPhysicalDevice *);
typedef void     (VKAPI_PTR *PFN_vkGetPhysicalDeviceQueueFamilyProperties)(VkPhysicalDevice, uint32_t *, VkQueueFamilyProperties *);
typedef void     (VKAPI_PTR *PFN_vkGetPhysicalDeviceMemoryProperties)(VkPhysicalDevice, VkPhysicalDeviceMemoryProperties *);
typedef void     (VKAPI_PTR *PFN_vkGetPhysicalDeviceFormatProperties)(VkPhysicalDevice, VkFormat, VkFormatProperties *);
typedef VkResult (VKAPI_PTR *PFN_vkEnumerateDeviceExtensionProperties)(VkPhysicalDevice, const char *, uint32_t *, VkExtensionProperties *);
typedef VkResult (VKAPI_PTR *PFN_vkCreateDevice)(VkPhysicalDevice, const VkDeviceCreateInfo *, const void *, VkDevice *);
typedef PFN_vkVoidFunction (VKAPI_PTR *PFN_vkGetDeviceProcAddr)(VkDevice, const char *);

typedef void     (VKAPI_PTR *PFN_vkDestroyDevice)(VkDevice, const void *);
typedef void     (VKAPI_PTR *PFN_vkGetDeviceQueue)(VkDevice, uint32_t, uint32_t, VkQueue *);
typedef VkResult (VKAPI_PTR *PFN_vkDeviceWaitIdle)(VkDevice);
typedef VkResult (VKAPI_PTR *PFN_vkCreateCommandPool)(VkDevice, const VkCommandPoolCreateInfo *, const void *, VkCommandPool *);
typedef void     (VKAPI_PTR *PFN_vkDestroyCommandPool)(VkDevice, VkCommandPool, const void *);
typedef VkResult (VKAPI_PTR *PFN_vkAllocateCommandBuffers)(VkDevice, const VkCommandBufferAllocateInfo *, VkCommandBuffer *);
typedef VkResult (VKAPI_PTR *PFN_vkResetCommandBuffer)(VkCommandBuffer, VkFlags);
typedef VkResult (VKAPI_PTR *PFN_vkBeginCommandBuffer)(VkCommandBuffer, const VkCommandBufferBeginInfo *);
typedef VkResult (VKAPI_PTR *PFN_vkEndCommandBuffer)(VkCommandBuffer);
typedef VkResult (VKAPI_PTR *PFN_vkQueueSubmit)(VkQueue, uint32_t, const VkSubmitInfo *, VkFence);
typedef VkResult (VKAPI_PTR *PFN_vkCreateFence)(VkDevice, const VkFenceCreateInfo *, const void *, VkFence *);
typedef void     (VKAPI_PTR *PFN_vkDestroyFence)(VkDevice, VkFence, const void *);
typedef VkResult (VKAPI_PTR *PFN_vkWaitForFences)(VkDevice, uint32_t, const VkFence *, VkBool32, uint64_t);
typedef VkResult (VKAPI_PTR *PFN_vkResetFences)(VkDevice, uint32_t, const VkFence *);

typedef VkResult (VKAPI_PTR *PFN_vkCreateBuffer)(VkDevice, const VkBufferCreateInfo *, const void *, VkBuffer *);
typedef void     (VKAPI_PTR *PFN_vkDestroyBuffer)(VkDevice, VkBuffer, const void *);
typedef void     (VKAPI_PTR *PFN_vkGetBufferMemoryRequirements)(VkDevice, VkBuffer, VkMemoryRequirements *);
typedef VkResult (VKAPI_PTR *PFN_vkBindBufferMemory)(VkDevice, VkBuffer, VkDeviceMemory, VkDeviceSize);
typedef VkResult (VKAPI_PTR *PFN_vkCreateImage)(VkDevice, const VkImageCreateInfo *, const void *, VkImage *);
typedef void     (VKAPI_PTR *PFN_vkDestroyImage)(VkDevice, VkImage, const void *);
typedef void     (VKAPI_PTR *PFN_vkGetImageMemoryRequirements)(VkDevice, VkImage, VkMemoryRequirements *);
typedef VkResult (VKAPI_PTR *PFN_vkBindImageMemory)(VkDevice, VkImage, VkDeviceMemory, VkDeviceSize);
typedef VkResult (VKAPI_PTR *PFN_vkCreateImageView)(VkDevice, const VkImageViewCreateInfo *, const void *, VkImageView *);
typedef void     (VKAPI_PTR *PFN_vkDestroyImageView)(VkDevice, VkImageView, const void *);
typedef VkResult (VKAPI_PTR *PFN_vkAllocateMemory)(VkDevice, const VkMemoryAllocateInfo *, const void *, VkDeviceMemory *);
typedef void     (VKAPI_PTR *PFN_vkFreeMemory)(VkDevice, VkDeviceMemory, const void *);
typedef VkResult (VKAPI_PTR *PFN_vkMapMemory)(VkDevice, VkDeviceMemory, VkDeviceSize, VkDeviceSize, VkFlags, void **);
typedef void     (VKAPI_PTR *PFN_vkUnmapMemory)(VkDevice, VkDeviceMemory);
typedef VkResult (VKAPI_PTR *PFN_vkInvalidateMappedMemoryRanges)(VkDevice, uint32_t, const VkMappedMemoryRange *);

typedef VkResult (VKAPI_PTR *PFN_vkCreateSampler)(VkDevice, const VkSamplerCreateInfo *, const void *, VkSampler *);
typedef void     (VKAPI_PTR *PFN_vkDestroySampler)(VkDevice, VkSampler, const void *);
typedef VkResult (VKAPI_PTR *PFN_vkCreateShaderModule)(VkDevice, const VkShaderModuleCreateInfo *, const void *, VkShaderModule *);
typedef void     (VKAPI_PTR *PFN_vkDestroyShaderModule)(VkDevice, VkShaderModule, const void *);
typedef VkResult (VKAPI_PTR *PFN_vkCreateDescriptorSetLayout)(VkDevice, const VkDescriptorSetLayoutCreateInfo *, const void *, VkDescriptorSetLayout *);
typedef void     (VKAPI_PTR *PFN_vkDestroyDescriptorSetLayout)(VkDevice, VkDescriptorSetLayout, const void *);
typedef VkResult (VKAPI_PTR *PFN_vkCreateDescriptorPool)(VkDevice, const VkDescriptorPoolCreateInfo *, const void *, VkDescriptorPool *);
typedef void     (VKAPI_PTR *PFN_vkDestroyDescriptorPool)(VkDevice, VkDescriptorPool, const void *);
typedef VkResult (VKAPI_PTR *PFN_vkAllocateDescriptorSets)(VkDevice, const VkDescriptorSetAllocateInfo *, VkDescriptorSet *);
typedef void     (VKAPI_PTR *PFN_vkUpdateDescriptorSets)(VkDevice, uint32_t, const VkWriteDescriptorSet *, uint32_t, const void *);
typedef VkResult (VKAPI_PTR *PFN_vkCreatePipelineLayout)(VkDevice, const VkPipelineLayoutCreateInfo *, const void *, VkPipelineLayout *);
typedef void     (VKAPI_PTR *PFN_vkDestroyPipelineLayout)(VkDevice, VkPipelineLayout, const void *);
typedef VkResult (VKAPI_PTR *PFN_vkCreateRenderPass)(VkDevice, const VkRenderPassCreateInfo *, const void *, VkRenderPass *);
typedef void     (VKAPI_PTR *PFN_vkDestroyRenderPass)(VkDevice, VkRenderPass, const void *);
typedef VkResult (VKAPI_PTR *PFN_vkCreateFramebuffer)(VkDevice, const VkFramebufferCreateInfo *, const void *, VkFramebuffer *);
typedef void     (VKAPI_PTR *PFN_vkDestroyFramebuffer)(VkDevice, VkFramebuffer, const void *);
typedef VkResult (VKAPI_PTR *PFN_vkCreateGraphicsPipelines)(VkDevice, VkPipelineCache, uint32_t, const VkGraphicsPipelineCreateInfo *, const void *, VkPipeline *);
typedef void     (VKAPI_PTR *PFN_vkDestroyPipeline)(VkDevice, VkPipeline, const void *);

typedef void     (VKAPI_PTR *PFN_vkCmdPipelineBarrier)(VkCommandBuffer, VkFlags, VkFlags, VkFlags, uint32_t, const void *, uint32_t, const void *, uint32_t, const VkImageMemoryBarrier *);
typedef void     (VKAPI_PTR *PFN_vkCmdCopyBufferToImage)(VkCommandBuffer, VkBuffer, VkImage, VkImageLayout, uint32_t, const VkBufferImageCopy *);
typedef void     (VKAPI_PTR *PFN_vkCmdCopyImageToBuffer)(VkCommandBuffer, VkImage, VkImageLayout, VkBuffer, uint32_t, const VkBufferImageCopy *);
typedef void     (VKAPI_PTR *PFN_vkCmdBeginRenderPass)(VkCommandBuffer, const VkRenderPassBeginInfo *, int32_t);
typedef void     (VKAPI_PTR *PFN_vkCmdEndRenderPass)(VkCommandBuffer);
typedef void     (VKAPI_PTR *PFN_vkCmdSetViewport)(VkCommandBuffer, uint32_t, uint32_t, const VkViewport *);
typedef void     (VKAPI_PTR *PFN_vkCmdSetScissor)(VkCommandBuffer, uint32_t, uint32_t, const VkRect2D *);
typedef void     (VKAPI_PTR *PFN_vkCmdBindPipeline)(VkCommandBuffer, int32_t, VkPipeline);
typedef void     (VKAPI_PTR *PFN_vkCmdBindVertexBuffers)(VkCommandBuffer, uint32_t, uint32_t, const VkBuffer *, const VkDeviceSize *);
typedef void     (VKAPI_PTR *PFN_vkCmdBindDescriptorSets)(VkCommandBuffer, int32_t, VkPipelineLayout, uint32_t, uint32_t, const VkDescriptorSet *, uint32_t, const uint32_t *);
typedef void     (VKAPI_PTR *PFN_vkCmdDraw)(VkCommandBuffer, uint32_t, uint32_t, uint32_t, uint32_t);

#define VK_UPLOAD_STAGING_BYTES (4u * 1024u * 1024u)
#define VK_READBACK_BYTES       (16u * 1024u * 1024u)

typedef struct {
    VkImage        img;
    VkDeviceMemory mem;
    VkImageView    view;
    int            w, h;
} PszVkTex;

typedef struct {
    int inited;
    PszDynLib lib;
    PFN_vkGetInstanceProcAddr GetInstanceProcAddr;

    /* Global / Instance fns */
    PFN_vkEnumerateInstanceExtensionProperties EnumerateInstanceExtensionProperties;
    PFN_vkCreateInstance CreateInstance;
    PFN_vkDestroyInstance DestroyInstance;
    PFN_vkEnumeratePhysicalDevices EnumeratePhysicalDevices;
    PFN_vkGetPhysicalDeviceQueueFamilyProperties GetPhysicalDeviceQueueFamilyProperties;
    PFN_vkGetPhysicalDeviceMemoryProperties GetPhysicalDeviceMemoryProperties;
    PFN_vkGetPhysicalDeviceFormatProperties GetPhysicalDeviceFormatProperties;
    PFN_vkEnumerateDeviceExtensionProperties EnumerateDeviceExtensionProperties;
    PFN_vkCreateDevice CreateDevice;
    PFN_vkGetDeviceProcAddr GetDeviceProcAddr;

    /* Device fns */
    PFN_vkDestroyDevice DestroyDevice;
    PFN_vkGetDeviceQueue GetDeviceQueue;
    PFN_vkDeviceWaitIdle DeviceWaitIdle;
    PFN_vkCreateCommandPool CreateCommandPool;
    PFN_vkDestroyCommandPool DestroyCommandPool;
    PFN_vkAllocateCommandBuffers AllocateCommandBuffers;
    PFN_vkResetCommandBuffer ResetCommandBuffer;
    PFN_vkBeginCommandBuffer BeginCommandBuffer;
    PFN_vkEndCommandBuffer EndCommandBuffer;
    PFN_vkQueueSubmit QueueSubmit;
    PFN_vkCreateFence CreateFence;
    PFN_vkDestroyFence DestroyFence;
    PFN_vkWaitForFences WaitForFences;
    PFN_vkResetFences ResetFences;

    PFN_vkCreateBuffer CreateBuffer;
    PFN_vkDestroyBuffer DestroyBuffer;
    PFN_vkGetBufferMemoryRequirements GetBufferMemoryRequirements;
    PFN_vkBindBufferMemory BindBufferMemory;
    PFN_vkCreateImage CreateImage;
    PFN_vkDestroyImage DestroyImage;
    PFN_vkGetImageMemoryRequirements GetImageMemoryRequirements;
    PFN_vkBindImageMemory BindImageMemory;
    PFN_vkCreateImageView CreateImageView;
    PFN_vkDestroyImageView DestroyImageView;
    PFN_vkAllocateMemory AllocateMemory;
    PFN_vkFreeMemory FreeMemory;
    PFN_vkMapMemory MapMemory;
    PFN_vkUnmapMemory UnmapMemory;
    PFN_vkInvalidateMappedMemoryRanges InvalidateMappedMemoryRanges;

    PFN_vkCreateSampler CreateSampler;
    PFN_vkDestroySampler DestroySampler;
    PFN_vkCreateShaderModule CreateShaderModule;
    PFN_vkDestroyShaderModule DestroyShaderModule;
    PFN_vkCreateDescriptorSetLayout CreateDescriptorSetLayout;
    PFN_vkDestroyDescriptorSetLayout DestroyDescriptorSetLayout;
    PFN_vkCreateDescriptorPool CreateDescriptorPool;
    PFN_vkDestroyDescriptorPool DestroyDescriptorPool;
    PFN_vkAllocateDescriptorSets AllocateDescriptorSets;
    PFN_vkUpdateDescriptorSets UpdateDescriptorSets;
    PFN_vkCreatePipelineLayout CreatePipelineLayout;
    PFN_vkDestroyPipelineLayout DestroyPipelineLayout;
    PFN_vkCreateRenderPass CreateRenderPass;
    PFN_vkDestroyRenderPass DestroyRenderPass;
    PFN_vkCreateFramebuffer CreateFramebuffer;
    PFN_vkDestroyFramebuffer DestroyFramebuffer;
    PFN_vkCreateGraphicsPipelines CreateGraphicsPipelines;
    PFN_vkDestroyPipeline DestroyPipeline;

    PFN_vkCmdPipelineBarrier CmdPipelineBarrier;
    PFN_vkCmdCopyBufferToImage CmdCopyBufferToImage;
    PFN_vkCmdCopyImageToBuffer CmdCopyImageToBuffer;
    PFN_vkCmdBeginRenderPass CmdBeginRenderPass;
    PFN_vkCmdEndRenderPass CmdEndRenderPass;
    PFN_vkCmdSetViewport CmdSetViewport;
    PFN_vkCmdSetScissor CmdSetScissor;
    PFN_vkCmdBindPipeline CmdBindPipeline;
    PFN_vkCmdBindVertexBuffers CmdBindVertexBuffers;
    PFN_vkCmdBindDescriptorSets CmdBindDescriptorSets;
    PFN_vkCmdDraw CmdDraw;

    /* Core handles */
    VkInstance       inst;
    VkPhysicalDevice phys;
    VkDevice         dev;
    VkQueue          queue;
    uint32_t         qfam;
    VkPhysicalDeviceMemoryProperties mem_props;
    VkFormat         color_fmt;
    int              color_is_rgba;
    VkFormat         depth_fmt;

    VkCommandPool    cmd_pool;
    VkCommandBuffer  draw_cmd;
    VkCommandBuffer  upload_cmd;
    VkFence          fence;

    VkDescriptorSetLayout dsl;
    VkDescriptorPool      dpool;
    VkPipelineLayout      playout;
    VkRenderPass          rpass;
    VkPipeline            pipe_opaque;
    VkPipeline            pipe_blend;
    VkPipeline            pipe_blend_dw;
    VkSampler             samplers[9];

    /* Persistent mapped buffers */
    VkBuffer       vbuf;
    VkDeviceMemory vbuf_mem;
    void          *vbuf_ptr;

    VkBuffer       up_buf;
    VkDeviceMemory up_mem;
    void          *up_ptr;

    VkBuffer       rb_buf;
    VkDeviceMemory rb_mem;
    void          *rb_ptr;
    int            rb_coherent;

    /* Offscreen RT */
    VkImage        rt_color_img;
    VkDeviceMemory rt_color_mem;
    VkImageView    rt_color_view;
    VkImage        rt_depth_img;
    VkDeviceMemory rt_depth_mem;
    VkImageView    rt_depth_view;
    VkFramebuffer  rt_fb;
    int            rt_w, rt_h;

    /* Textures (0..PSZ_GPU_MAX_TEX_SLOTS-1 + white at index PSZ_GPU_MAX_TEX_SLOTS) */
    PszVkTex        tex[PSZ_GPU_MAX_TEX_SLOTS + 1];
    VkDescriptorSet dsets[PSZ_GPU_MAX_TEX_SLOTS + 1];
} PszVkState;

static PszVkState s_vk;

static int32_t vk_find_mem_type(uint32_t bits, VkFlags req) {
    for (uint32_t i = 0; i < s_vk.mem_props.memoryTypeCount; i++) {
        if ((bits & (1u << i)) && ((s_vk.mem_props.memoryTypes[i].propertyFlags & req) == req)) {
            return (int32_t)i;
        }
    }
    return -1;
}

static int vk_create_buffer(VkDeviceSize sz, VkFlags usage, VkFlags pref_flags, VkFlags fallback_flags,
                            VkBuffer *out_buf, VkDeviceMemory *out_mem, void **out_ptr, int *out_coherent) {
    VkBufferCreateInfo bci;
    memset(&bci, 0, sizeof(bci));
    bci.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bci.size = sz;
    bci.usage = usage;
    bci.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    if (s_vk.CreateBuffer(s_vk.dev, &bci, NULL, out_buf) != VK_SUCCESS) return 0;

    VkMemoryRequirements mr;
    s_vk.GetBufferMemoryRequirements(s_vk.dev, *out_buf, &mr);
    int32_t mt = vk_find_mem_type(mr.memoryTypeBits, pref_flags);
    if (mt < 0 && fallback_flags) mt = vk_find_mem_type(mr.memoryTypeBits, fallback_flags);
    if (mt < 0) return 0;

    VkMemoryAllocateInfo mai;
    memset(&mai, 0, sizeof(mai));
    mai.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    mai.allocationSize = mr.size;
    mai.memoryTypeIndex = (uint32_t)mt;
    if (s_vk.AllocateMemory(s_vk.dev, &mai, NULL, out_mem) != VK_SUCCESS) return 0;
    if (s_vk.BindBufferMemory(s_vk.dev, *out_buf, *out_mem, 0) != VK_SUCCESS) return 0;
    if (out_ptr) {
        if (s_vk.MapMemory(s_vk.dev, *out_mem, 0, sz, 0, out_ptr) != VK_SUCCESS) return 0;
    }
    if (out_coherent) {
        *out_coherent = (s_vk.mem_props.memoryTypes[mt].propertyFlags & VK_MEMORY_PROPERTY_HOST_COHERENT_BIT) ? 1 : 0;
    }
    return 1;
}

static int vk_create_image2d(int w, int h, VkFormat fmt, VkFlags usage, VkFlags aspect,
                             VkImage *out_img, VkDeviceMemory *out_mem, VkImageView *out_view) {
    VkImageCreateInfo ici;
    memset(&ici, 0, sizeof(ici));
    ici.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    ici.imageType = VK_IMAGE_TYPE_2D;
    ici.format = fmt;
    ici.extent.width = (uint32_t)w;
    ici.extent.height = (uint32_t)h;
    ici.extent.depth = 1;
    ici.mipLevels = 1;
    ici.arrayLayers = 1;
    ici.samples = VK_SAMPLE_COUNT_1_BIT;
    ici.tiling = VK_IMAGE_TILING_OPTIMAL;
    ici.usage = usage;
    ici.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    ici.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    if (s_vk.CreateImage(s_vk.dev, &ici, NULL, out_img) != VK_SUCCESS) return 0;

    VkMemoryRequirements mr;
    s_vk.GetImageMemoryRequirements(s_vk.dev, *out_img, &mr);
    int32_t mt = vk_find_mem_type(mr.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (mt < 0) mt = vk_find_mem_type(mr.memoryTypeBits, 0);
    if (mt < 0) return 0;

    VkMemoryAllocateInfo mai;
    memset(&mai, 0, sizeof(mai));
    mai.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    mai.allocationSize = mr.size;
    mai.memoryTypeIndex = (uint32_t)mt;
    if (s_vk.AllocateMemory(s_vk.dev, &mai, NULL, out_mem) != VK_SUCCESS) return 0;
    if (s_vk.BindImageMemory(s_vk.dev, *out_img, *out_mem, 0) != VK_SUCCESS) return 0;

    VkImageViewCreateInfo vci;
    memset(&vci, 0, sizeof(vci));
    vci.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    vci.image = *out_img;
    vci.viewType = VK_IMAGE_VIEW_TYPE_2D;
    vci.format = fmt;
    vci.subresourceRange.aspectMask = aspect;
    vci.subresourceRange.levelCount = 1;
    vci.subresourceRange.layerCount = 1;
    if (s_vk.CreateImageView(s_vk.dev, &vci, NULL, out_view) != VK_SUCCESS) return 0;
    return 1;
}

static void vk_destroy_tex(PszVkTex *t) {
    if (t->view) { s_vk.DestroyImageView(s_vk.dev, t->view, NULL); t->view = 0; }
    if (t->img)  { s_vk.DestroyImage(s_vk.dev, t->img, NULL); t->img = 0; }
    if (t->mem)  { s_vk.FreeMemory(s_vk.dev, t->mem, NULL); t->mem = 0; }
    t->w = t->h = 0;
}

static void vk_destroy_rt(void) {
    if (s_vk.rt_fb)         { s_vk.DestroyFramebuffer(s_vk.dev, s_vk.rt_fb, NULL); s_vk.rt_fb = 0; }
    if (s_vk.rt_color_view) { s_vk.DestroyImageView(s_vk.dev, s_vk.rt_color_view, NULL); s_vk.rt_color_view = 0; }
    if (s_vk.rt_color_img)  { s_vk.DestroyImage(s_vk.dev, s_vk.rt_color_img, NULL); s_vk.rt_color_img = 0; }
    if (s_vk.rt_color_mem)  { s_vk.FreeMemory(s_vk.dev, s_vk.rt_color_mem, NULL); s_vk.rt_color_mem = 0; }
    if (s_vk.rt_depth_view) { s_vk.DestroyImageView(s_vk.dev, s_vk.rt_depth_view, NULL); s_vk.rt_depth_view = 0; }
    if (s_vk.rt_depth_img)  { s_vk.DestroyImage(s_vk.dev, s_vk.rt_depth_img, NULL); s_vk.rt_depth_img = 0; }
    if (s_vk.rt_depth_mem)  { s_vk.FreeMemory(s_vk.dev, s_vk.rt_depth_mem, NULL); s_vk.rt_depth_mem = 0; }
    s_vk.rt_w = s_vk.rt_h = 0;
}

static int vk_ensure_rt(int w, int h) {
    if (s_vk.rt_fb && s_vk.rt_w == w && s_vk.rt_h == h) return 1;
    if ((VkDeviceSize)w * (VkDeviceSize)h * 4u > VK_READBACK_BYTES) return 0;
    s_vk.DeviceWaitIdle(s_vk.dev);
    vk_destroy_rt();

    if (!vk_create_image2d(w, h, s_vk.color_fmt,
                           VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
                           VK_IMAGE_ASPECT_COLOR_BIT,
                           &s_vk.rt_color_img, &s_vk.rt_color_mem, &s_vk.rt_color_view)) {
        vk_destroy_rt();
        return 0;
    }
    if (!vk_create_image2d(w, h, s_vk.depth_fmt,
                           VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
                           VK_IMAGE_ASPECT_DEPTH_BIT,
                           &s_vk.rt_depth_img, &s_vk.rt_depth_mem, &s_vk.rt_depth_view)) {
        vk_destroy_rt();
        return 0;
    }

    VkImageView atts[2] = { s_vk.rt_color_view, s_vk.rt_depth_view };
    VkFramebufferCreateInfo fci;
    memset(&fci, 0, sizeof(fci));
    fci.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    fci.renderPass = s_vk.rpass;
    fci.attachmentCount = 2;
    fci.pAttachments = atts;
    fci.width = (uint32_t)w;
    fci.height = (uint32_t)h;
    fci.layers = 1;
    if (s_vk.CreateFramebuffer(s_vk.dev, &fci, NULL, &s_vk.rt_fb) != VK_SUCCESS) {
        vk_destroy_rt();
        return 0;
    }
    s_vk.rt_w = w;
    s_vk.rt_h = h;
    return 1;
}

static void vk_upload_slot_internal(int slot, int w, int h, const uint32_t *rgba, int addr_u, int addr_v) {
    VkDeviceSize bytes = (VkDeviceSize)w * (VkDeviceSize)h * 4u;
    if (bytes == 0 || bytes > VK_UPLOAD_STAGING_BYTES) return;
    PszVkTex *t = &s_vk.tex[slot];
    if (!t->img || t->w != w || t->h != h) {
        vk_destroy_tex(t);
        if (!vk_create_image2d(w, h, VK_FORMAT_R8G8B8A8_UNORM,
                               VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
                               VK_IMAGE_ASPECT_COLOR_BIT,
                               &t->img, &t->mem, &t->view)) {
            return;
        }
        t->w = w;
        t->h = h;
    }

    memcpy(s_vk.up_ptr, rgba, (size_t)bytes);
    s_vk.ResetCommandBuffer(s_vk.upload_cmd, 0);
    VkCommandBufferBeginInfo bi;
    memset(&bi, 0, sizeof(bi));
    bi.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    s_vk.BeginCommandBuffer(s_vk.upload_cmd, &bi);

    VkImageMemoryBarrier b1;
    memset(&b1, 0, sizeof(b1));
    b1.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    b1.srcAccessMask = 0;
    b1.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    b1.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    b1.newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    b1.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b1.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b1.image = t->img;
    b1.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    b1.subresourceRange.levelCount = 1;
    b1.subresourceRange.layerCount = 1;
    s_vk.CmdPipelineBarrier(s_vk.upload_cmd, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                            VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, NULL, 0, NULL, 1, &b1);

    VkBufferImageCopy reg;
    memset(&reg, 0, sizeof(reg));
    reg.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    reg.imageSubresource.layerCount = 1;
    reg.imageExtent.width = (uint32_t)w;
    reg.imageExtent.height = (uint32_t)h;
    reg.imageExtent.depth = 1;
    s_vk.CmdCopyBufferToImage(s_vk.upload_cmd, s_vk.up_buf, t->img,
                              VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &reg);

    VkImageMemoryBarrier b2 = b1;
    b2.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
    b2.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
    b2.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    b2.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    s_vk.CmdPipelineBarrier(s_vk.upload_cmd, VK_PIPELINE_STAGE_TRANSFER_BIT,
                            VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, 0, 0, NULL, 0, NULL, 1, &b2);
    s_vk.EndCommandBuffer(s_vk.upload_cmd);

    s_vk.ResetFences(s_vk.dev, 1, &s_vk.fence);
    VkSubmitInfo si;
    memset(&si, 0, sizeof(si));
    si.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    si.commandBufferCount = 1;
    si.pCommandBuffers = &s_vk.upload_cmd;
    s_vk.QueueSubmit(s_vk.queue, 1, &si, s_vk.fence);
    s_vk.WaitForFences(s_vk.dev, 1, &s_vk.fence, VK_TRUE, ~0ULL);

    int su = (addr_u >= 0 && addr_u <= 2) ? addr_u : 0;
    int sv = (addr_v >= 0 && addr_v <= 2) ? addr_v : 0;
    VkDescriptorImageInfo dii;
    dii.sampler = s_vk.samplers[su * 3 + sv];
    dii.imageView = t->view;
    dii.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

    VkWriteDescriptorSet wds;
    memset(&wds, 0, sizeof(wds));
    wds.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    wds.dstSet = s_vk.dsets[slot];
    wds.dstBinding = 0;
    wds.descriptorCount = 1;
    wds.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    wds.pImageInfo = &dii;
    s_vk.UpdateDescriptorSets(s_vk.dev, 1, &wds, 0, NULL);
}

static void vk_shutdown(void) {
    if (s_vk.dev) {
        s_vk.DeviceWaitIdle(s_vk.dev);
        for (int i = 0; i <= PSZ_GPU_MAX_TEX_SLOTS; i++) vk_destroy_tex(&s_vk.tex[i]);
        vk_destroy_rt();
        if (s_vk.vbuf)    s_vk.DestroyBuffer(s_vk.dev, s_vk.vbuf, NULL);
        if (s_vk.vbuf_mem){ s_vk.UnmapMemory(s_vk.dev, s_vk.vbuf_mem); s_vk.FreeMemory(s_vk.dev, s_vk.vbuf_mem, NULL); }
        if (s_vk.up_buf)  s_vk.DestroyBuffer(s_vk.dev, s_vk.up_buf, NULL);
        if (s_vk.up_mem)  { s_vk.UnmapMemory(s_vk.dev, s_vk.up_mem); s_vk.FreeMemory(s_vk.dev, s_vk.up_mem, NULL); }
        if (s_vk.rb_buf)  s_vk.DestroyBuffer(s_vk.dev, s_vk.rb_buf, NULL);
        if (s_vk.rb_mem)  { s_vk.UnmapMemory(s_vk.dev, s_vk.rb_mem); s_vk.FreeMemory(s_vk.dev, s_vk.rb_mem, NULL); }
        for (int i = 0; i < 9; i++) {
            if (s_vk.samplers[i]) s_vk.DestroySampler(s_vk.dev, s_vk.samplers[i], NULL);
        }
        if (s_vk.pipe_opaque)   s_vk.DestroyPipeline(s_vk.dev, s_vk.pipe_opaque, NULL);
        if (s_vk.pipe_blend)    s_vk.DestroyPipeline(s_vk.dev, s_vk.pipe_blend, NULL);
        if (s_vk.pipe_blend_dw) s_vk.DestroyPipeline(s_vk.dev, s_vk.pipe_blend_dw, NULL);
        if (s_vk.rpass)       s_vk.DestroyRenderPass(s_vk.dev, s_vk.rpass, NULL);
        if (s_vk.playout)     s_vk.DestroyPipelineLayout(s_vk.dev, s_vk.playout, NULL);
        if (s_vk.dpool)       s_vk.DestroyDescriptorPool(s_vk.dev, s_vk.dpool, NULL);
        if (s_vk.dsl)         s_vk.DestroyDescriptorSetLayout(s_vk.dev, s_vk.dsl, NULL);
        if (s_vk.fence)       s_vk.DestroyFence(s_vk.dev, s_vk.fence, NULL);
        if (s_vk.cmd_pool)    s_vk.DestroyCommandPool(s_vk.dev, s_vk.cmd_pool, NULL);
        s_vk.DestroyDevice(s_vk.dev, NULL);
    }
    if (s_vk.inst && s_vk.DestroyInstance) s_vk.DestroyInstance(s_vk.inst, NULL);
    if (s_vk.lib) psz_dlclose_vk(s_vk.lib);
    memset(&s_vk, 0, sizeof(s_vk));
}

#define VK_LOAD_INST(fn) do { \
    s_vk.fn = (PFN_vk##fn)s_vk.GetInstanceProcAddr(s_vk.inst, "vk" #fn); \
    if (!s_vk.fn) { vk_shutdown(); return 0; } \
} while (0)

#define VK_LOAD_DEV(fn) do { \
    s_vk.fn = (PFN_vk##fn)s_vk.GetDeviceProcAddr(s_vk.dev, "vk" #fn); \
    if (!s_vk.fn) { vk_shutdown(); return 0; } \
} while (0)

static int32_t vk_addr_mode(int m) {
    if (m == PSZ_GPU_ADDR_REPEAT) return VK_SAMPLER_ADDRESS_MODE_REPEAT;
    if (m == PSZ_GPU_ADDR_MIRROR) return VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT;
    return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
}

static int vk_init(void) {
    if (s_vk.inited) return 1;
    memset(&s_vk, 0, sizeof(s_vk));

    s_vk.lib = psz_dlopen_vk();
    if (!s_vk.lib) return 0;
    s_vk.GetInstanceProcAddr = (PFN_vkGetInstanceProcAddr)psz_dlsym_vk(s_vk.lib, "vkGetInstanceProcAddr");
    if (!s_vk.GetInstanceProcAddr) { vk_shutdown(); return 0; }

    s_vk.EnumerateInstanceExtensionProperties = (PFN_vkEnumerateInstanceExtensionProperties)
        s_vk.GetInstanceProcAddr(NULL, "vkEnumerateInstanceExtensionProperties");
    s_vk.CreateInstance = (PFN_vkCreateInstance)s_vk.GetInstanceProcAddr(NULL, "vkCreateInstance");
    if (!s_vk.CreateInstance) { vk_shutdown(); return 0; }

    int has_portability = 0;
    if (s_vk.EnumerateInstanceExtensionProperties) {
        uint32_t ec = 0;
        if (s_vk.EnumerateInstanceExtensionProperties(NULL, &ec, NULL) == VK_SUCCESS && ec > 0) {
            VkExtensionProperties *props = (VkExtensionProperties *)calloc(ec, sizeof(VkExtensionProperties));
            if (props) {
                if (s_vk.EnumerateInstanceExtensionProperties(NULL, &ec, props) == VK_SUCCESS) {
                    for (uint32_t i = 0; i < ec; i++) {
                        if (strcmp(props[i].extensionName, "VK_KHR_portability_enumeration") == 0) {
                            has_portability = 1;
                            break;
                        }
                    }
                }
                free(props);
            }
        }
    }

    VkApplicationInfo ai;
    memset(&ai, 0, sizeof(ai));
    ai.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    ai.pApplicationName = "Phantasy Star Zero";
    ai.applicationVersion = 1;
    ai.pEngineName = "psz-gpu";
    ai.engineVersion = 1;
    ai.apiVersion = VK_MAKE_VERSION(1, 0, 0);

    const char *inst_exts[1] = { "VK_KHR_portability_enumeration" };
    VkInstanceCreateInfo ici;
    memset(&ici, 0, sizeof(ici));
    ici.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    ici.pApplicationInfo = &ai;
    if (has_portability) {
        ici.flags = VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
        ici.enabledExtensionCount = 1;
        ici.ppEnabledExtensionNames = inst_exts;
    }
    if (s_vk.CreateInstance(&ici, NULL, &s_vk.inst) != VK_SUCCESS) {
        vk_shutdown();
        return 0;
    }

    VK_LOAD_INST(DestroyInstance);
    VK_LOAD_INST(EnumeratePhysicalDevices);
    VK_LOAD_INST(GetPhysicalDeviceQueueFamilyProperties);
    VK_LOAD_INST(GetPhysicalDeviceMemoryProperties);
    VK_LOAD_INST(GetPhysicalDeviceFormatProperties);
    VK_LOAD_INST(EnumerateDeviceExtensionProperties);
    VK_LOAD_INST(CreateDevice);
    VK_LOAD_INST(GetDeviceProcAddr);

    uint32_t pcnt = 0;
    if (s_vk.EnumeratePhysicalDevices(s_vk.inst, &pcnt, NULL) != VK_SUCCESS || pcnt == 0) {
        vk_shutdown();
        return 0;
    }
    VkPhysicalDevice pdevs[16];
    if (pcnt > 16) pcnt = 16;
    if (s_vk.EnumeratePhysicalDevices(s_vk.inst, &pcnt, pdevs) != VK_SUCCESS) {
        vk_shutdown();
        return 0;
    }

    uint32_t chosen_qfam = ~0u;
    for (uint32_t pi = 0; pi < pcnt && !s_vk.phys; pi++) {
        uint32_t qc = 0;
        s_vk.GetPhysicalDeviceQueueFamilyProperties(pdevs[pi], &qc, NULL);
        if (qc == 0) continue;
        if (qc > 32) qc = 32;
        VkQueueFamilyProperties qps[32];
        s_vk.GetPhysicalDeviceQueueFamilyProperties(pdevs[pi], &qc, qps);
        for (uint32_t qi = 0; qi < qc; qi++) {
            if (qps[qi].queueFlags & VK_QUEUE_GRAPHICS_BIT) {
                s_vk.phys = pdevs[pi];
                chosen_qfam = qi;
                break;
            }
        }
    }
    if (!s_vk.phys) { vk_shutdown(); return 0; }
    s_vk.qfam = chosen_qfam;
    s_vk.GetPhysicalDeviceMemoryProperties(s_vk.phys, &s_vk.mem_props);

    /* Prefer B8G8R8A8_UNORM (zero-swizzle ARGB8888); fallback to mandatory R8G8B8A8_UNORM (strict Mali GPUs) */
    {
        VkFormatProperties cfp;
        s_vk.GetPhysicalDeviceFormatProperties(s_vk.phys, VK_FORMAT_B8G8R8A8_UNORM, &cfp);
        if (cfp.optimalTilingFeatures & VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT) {
            s_vk.color_fmt = VK_FORMAT_B8G8R8A8_UNORM;
            s_vk.color_is_rgba = 0;
        } else {
            s_vk.color_fmt = VK_FORMAT_R8G8B8A8_UNORM;
            s_vk.color_is_rgba = 1;
        }
    }

    /* Pick best supported depth format */
    static const VkFormat k_dfmts[3] = {
        VK_FORMAT_D24_UNORM_S8_UINT, VK_FORMAT_D32_SFLOAT, VK_FORMAT_D32_SFLOAT_S8_UINT
    };
    s_vk.depth_fmt = 0;
    for (int i = 0; i < 3; i++) {
        VkFormatProperties fp;
        s_vk.GetPhysicalDeviceFormatProperties(s_vk.phys, k_dfmts[i], &fp);
        if (fp.optimalTilingFeatures & VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT) {
            s_vk.depth_fmt = k_dfmts[i];
            break;
        }
    }
    if (!s_vk.depth_fmt) { vk_shutdown(); return 0; }

    /* Enable VK_KHR_portability_subset if exposed (MoltenVK requirement) */
    int has_port_subset = 0;
    uint32_t dec = 0;
    if (s_vk.EnumerateDeviceExtensionProperties(s_vk.phys, NULL, &dec, NULL) == VK_SUCCESS && dec > 0) {
        VkExtensionProperties *dprops = (VkExtensionProperties *)calloc(dec, sizeof(VkExtensionProperties));
        if (dprops) {
            if (s_vk.EnumerateDeviceExtensionProperties(s_vk.phys, NULL, &dec, dprops) == VK_SUCCESS) {
                for (uint32_t i = 0; i < dec; i++) {
                    if (strcmp(dprops[i].extensionName, "VK_KHR_portability_subset") == 0) {
                        has_port_subset = 1;
                        break;
                    }
                }
            }
            free(dprops);
        }
    }

    float qprio = 1.0f;
    VkDeviceQueueCreateInfo qci;
    memset(&qci, 0, sizeof(qci));
    qci.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    qci.queueFamilyIndex = s_vk.qfam;
    qci.queueCount = 1;
    qci.pQueuePriorities = &qprio;

    const char *dev_exts[1] = { "VK_KHR_portability_subset" };
    VkDeviceCreateInfo dci;
    memset(&dci, 0, sizeof(dci));
    dci.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    dci.queueCreateInfoCount = 1;
    dci.pQueueCreateInfos = &qci;
    if (has_port_subset) {
        dci.enabledExtensionCount = 1;
        dci.ppEnabledExtensionNames = dev_exts;
    }
    if (s_vk.CreateDevice(s_vk.phys, &dci, NULL, &s_vk.dev) != VK_SUCCESS) {
        vk_shutdown();
        return 0;
    }

    VK_LOAD_DEV(DestroyDevice);
    VK_LOAD_DEV(GetDeviceQueue);
    VK_LOAD_DEV(DeviceWaitIdle);
    VK_LOAD_DEV(CreateCommandPool);
    VK_LOAD_DEV(DestroyCommandPool);
    VK_LOAD_DEV(AllocateCommandBuffers);
    VK_LOAD_DEV(ResetCommandBuffer);
    VK_LOAD_DEV(BeginCommandBuffer);
    VK_LOAD_DEV(EndCommandBuffer);
    VK_LOAD_DEV(QueueSubmit);
    VK_LOAD_DEV(CreateFence);
    VK_LOAD_DEV(DestroyFence);
    VK_LOAD_DEV(WaitForFences);
    VK_LOAD_DEV(ResetFences);
    VK_LOAD_DEV(CreateBuffer);
    VK_LOAD_DEV(DestroyBuffer);
    VK_LOAD_DEV(GetBufferMemoryRequirements);
    VK_LOAD_DEV(BindBufferMemory);
    VK_LOAD_DEV(CreateImage);
    VK_LOAD_DEV(DestroyImage);
    VK_LOAD_DEV(GetImageMemoryRequirements);
    VK_LOAD_DEV(BindImageMemory);
    VK_LOAD_DEV(CreateImageView);
    VK_LOAD_DEV(DestroyImageView);
    VK_LOAD_DEV(AllocateMemory);
    VK_LOAD_DEV(FreeMemory);
    VK_LOAD_DEV(MapMemory);
    VK_LOAD_DEV(UnmapMemory);
    VK_LOAD_DEV(InvalidateMappedMemoryRanges);
    VK_LOAD_DEV(CreateSampler);
    VK_LOAD_DEV(DestroySampler);
    VK_LOAD_DEV(CreateShaderModule);
    VK_LOAD_DEV(DestroyShaderModule);
    VK_LOAD_DEV(CreateDescriptorSetLayout);
    VK_LOAD_DEV(DestroyDescriptorSetLayout);
    VK_LOAD_DEV(CreateDescriptorPool);
    VK_LOAD_DEV(DestroyDescriptorPool);
    VK_LOAD_DEV(AllocateDescriptorSets);
    VK_LOAD_DEV(UpdateDescriptorSets);
    VK_LOAD_DEV(CreatePipelineLayout);
    VK_LOAD_DEV(DestroyPipelineLayout);
    VK_LOAD_DEV(CreateRenderPass);
    VK_LOAD_DEV(DestroyRenderPass);
    VK_LOAD_DEV(CreateFramebuffer);
    VK_LOAD_DEV(DestroyFramebuffer);
    VK_LOAD_DEV(CreateGraphicsPipelines);
    VK_LOAD_DEV(DestroyPipeline);
    VK_LOAD_DEV(CmdPipelineBarrier);
    VK_LOAD_DEV(CmdCopyBufferToImage);
    VK_LOAD_DEV(CmdCopyImageToBuffer);
    VK_LOAD_DEV(CmdBeginRenderPass);
    VK_LOAD_DEV(CmdEndRenderPass);
    VK_LOAD_DEV(CmdSetViewport);
    VK_LOAD_DEV(CmdSetScissor);
    VK_LOAD_DEV(CmdBindPipeline);
    VK_LOAD_DEV(CmdBindVertexBuffers);
    VK_LOAD_DEV(CmdBindDescriptorSets);
    VK_LOAD_DEV(CmdDraw);

    s_vk.GetDeviceQueue(s_vk.dev, s_vk.qfam, 0, &s_vk.queue);

    /* Command pool + 2 command buffers + fence */
    VkCommandPoolCreateInfo cpci;
    memset(&cpci, 0, sizeof(cpci));
    cpci.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    cpci.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    cpci.queueFamilyIndex = s_vk.qfam;
    if (s_vk.CreateCommandPool(s_vk.dev, &cpci, NULL, &s_vk.cmd_pool) != VK_SUCCESS) { vk_shutdown(); return 0; }

    VkCommandBuffer cbs[2];
    VkCommandBufferAllocateInfo cbai;
    memset(&cbai, 0, sizeof(cbai));
    cbai.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    cbai.commandPool = s_vk.cmd_pool;
    cbai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    cbai.commandBufferCount = 2;
    if (s_vk.AllocateCommandBuffers(s_vk.dev, &cbai, cbs) != VK_SUCCESS) { vk_shutdown(); return 0; }
    s_vk.draw_cmd = cbs[0];
    s_vk.upload_cmd = cbs[1];

    VkFenceCreateInfo fci;
    memset(&fci, 0, sizeof(fci));
    fci.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    if (s_vk.CreateFence(s_vk.dev, &fci, NULL, &s_vk.fence) != VK_SUCCESS) { vk_shutdown(); return 0; }

    /* Descriptor set layout + pool + 1025 descriptor sets */
    VkDescriptorSetLayoutBinding dslb;
    memset(&dslb, 0, sizeof(dslb));
    dslb.binding = 0;
    dslb.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    dslb.descriptorCount = 1;
    dslb.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;

    VkDescriptorSetLayoutCreateInfo dslci;
    memset(&dslci, 0, sizeof(dslci));
    dslci.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    dslci.bindingCount = 1;
    dslci.pBindings = &dslb;
    if (s_vk.CreateDescriptorSetLayout(s_vk.dev, &dslci, NULL, &s_vk.dsl) != VK_SUCCESS) { vk_shutdown(); return 0; }

    VkDescriptorPoolSize dps = { VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, PSZ_GPU_MAX_TEX_SLOTS + 1 };
    VkDescriptorPoolCreateInfo dpci;
    memset(&dpci, 0, sizeof(dpci));
    dpci.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    dpci.maxSets = PSZ_GPU_MAX_TEX_SLOTS + 1;
    dpci.poolSizeCount = 1;
    dpci.pPoolSizes = &dps;
    if (s_vk.CreateDescriptorPool(s_vk.dev, &dpci, NULL, &s_vk.dpool) != VK_SUCCESS) { vk_shutdown(); return 0; }

    VkDescriptorSetLayout layouts[PSZ_GPU_MAX_TEX_SLOTS + 1];
    for (int i = 0; i <= PSZ_GPU_MAX_TEX_SLOTS; i++) layouts[i] = s_vk.dsl;
    VkDescriptorSetAllocateInfo dsai;
    memset(&dsai, 0, sizeof(dsai));
    dsai.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    dsai.descriptorPool = s_vk.dpool;
    dsai.descriptorSetCount = PSZ_GPU_MAX_TEX_SLOTS + 1;
    dsai.pSetLayouts = layouts;
    if (s_vk.AllocateDescriptorSets(s_vk.dev, &dsai, s_vk.dsets) != VK_SUCCESS) { vk_shutdown(); return 0; }

    /* Pipeline layout */
    VkPipelineLayoutCreateInfo plci;
    memset(&plci, 0, sizeof(plci));
    plci.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    plci.setLayoutCount = 1;
    plci.pSetLayouts = &s_vk.dsl;
    if (s_vk.CreatePipelineLayout(s_vk.dev, &plci, NULL, &s_vk.playout) != VK_SUCCESS) { vk_shutdown(); return 0; }

    /* Render pass (color -> TRANSFER_SRC_OPTIMAL, depth -> DEPTH_STENCIL_ATTACHMENT_OPTIMAL) */
    VkAttachmentDescription atts[2];
    memset(atts, 0, sizeof(atts));
    atts[0].format = s_vk.color_fmt;
    atts[0].samples = VK_SAMPLE_COUNT_1_BIT;
    atts[0].loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    atts[0].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    atts[0].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    atts[0].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    atts[0].initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    atts[0].finalLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;

    atts[1].format = s_vk.depth_fmt;
    atts[1].samples = VK_SAMPLE_COUNT_1_BIT;
    atts[1].loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    atts[1].storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    atts[1].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    atts[1].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    atts[1].initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    atts[1].finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

    VkAttachmentReference cref = { 0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL };
    VkAttachmentReference dref = { 1, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL };
    VkSubpassDescription sub;
    memset(&sub, 0, sizeof(sub));
    sub.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    sub.colorAttachmentCount = 1;
    sub.pColorAttachments = &cref;
    sub.pDepthStencilAttachment = &dref;

    VkSubpassDependency dep;
    memset(&dep, 0, sizeof(dep));
    dep.srcSubpass = 0;
    dep.dstSubpass = VK_SUBPASS_EXTERNAL;
    dep.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    dep.dstStageMask = VK_PIPELINE_STAGE_TRANSFER_BIT;
    dep.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
    dep.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;

    VkRenderPassCreateInfo rpci;
    memset(&rpci, 0, sizeof(rpci));
    rpci.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    rpci.attachmentCount = 2;
    rpci.pAttachments = atts;
    rpci.subpassCount = 1;
    rpci.pSubpasses = &sub;
    rpci.dependencyCount = 1;
    rpci.pDependencies = &dep;
    if (s_vk.CreateRenderPass(s_vk.dev, &rpci, NULL, &s_vk.rpass) != VK_SUCCESS) { vk_shutdown(); return 0; }

    /* Shader modules */
    VkShaderModule vmod = 0, fmod = 0;
    VkShaderModuleCreateInfo smci;
    memset(&smci, 0, sizeof(smci));
    smci.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    smci.codeSize = sizeof(k_psz_vk_vert_spv);
    smci.pCode = k_psz_vk_vert_spv;
    if (s_vk.CreateShaderModule(s_vk.dev, &smci, NULL, &vmod) != VK_SUCCESS) { vk_shutdown(); return 0; }
    smci.codeSize = sizeof(k_psz_vk_frag_spv);
    smci.pCode = k_psz_vk_frag_spv;
    if (s_vk.CreateShaderModule(s_vk.dev, &smci, NULL, &fmod) != VK_SUCCESS) {
        s_vk.DestroyShaderModule(s_vk.dev, vmod, NULL);
        vk_shutdown();
        return 0;
    }

    VkPipelineShaderStageCreateInfo stages[2];
    memset(stages, 0, sizeof(stages));
    stages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    stages[0].module = vmod;
    stages[0].pName = "main";
    stages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    stages[1].module = fmod;
    stages[1].pName = "main";

    VkVertexInputBindingDescription vbind = { 0, (uint32_t)sizeof(PszGpuVert), VK_VERTEX_INPUT_RATE_VERTEX };
    VkVertexInputAttributeDescription vattr[3] = {
        { 0, 0, VK_FORMAT_R32G32B32A32_SFLOAT, (uint32_t)offsetof(PszGpuVert, x) },
        { 1, 0, VK_FORMAT_R32G32_SFLOAT,       (uint32_t)offsetof(PszGpuVert, u) },
        { 2, 0, VK_FORMAT_R8G8B8A8_UNORM,      (uint32_t)offsetof(PszGpuVert, col) },
    };
    VkPipelineVertexInputStateCreateInfo vi;
    memset(&vi, 0, sizeof(vi));
    vi.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    vi.vertexBindingDescriptionCount = 1;
    vi.pVertexBindingDescriptions = &vbind;
    vi.vertexAttributeDescriptionCount = 3;
    vi.pVertexAttributeDescriptions = vattr;

    VkPipelineInputAssemblyStateCreateInfo ia;
    memset(&ia, 0, sizeof(ia));
    ia.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    ia.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;

    VkPipelineViewportStateCreateInfo vp;
    memset(&vp, 0, sizeof(vp));
    vp.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    vp.viewportCount = 1;
    vp.scissorCount = 1;

    VkPipelineRasterizationStateCreateInfo rs;
    memset(&rs, 0, sizeof(rs));
    rs.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    rs.polygonMode = VK_POLYGON_MODE_FILL;
    rs.cullMode = VK_CULL_MODE_NONE;
    rs.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    rs.lineWidth = 1.0f;

    VkPipelineMultisampleStateCreateInfo ms;
    memset(&ms, 0, sizeof(ms));
    ms.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

    VkPipelineDepthStencilStateCreateInfo ds;
    memset(&ds, 0, sizeof(ds));
    ds.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    ds.depthTestEnable = VK_TRUE;
    ds.depthWriteEnable = VK_TRUE;
    ds.depthCompareOp = VK_COMPARE_OP_LESS_EQUAL;

    VkPipelineColorBlendAttachmentState cba;
    memset(&cba, 0, sizeof(cba));
    cba.blendEnable = VK_FALSE;
    cba.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;
    cba.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    cba.colorBlendOp = VK_BLEND_OP_ADD;
    cba.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    cba.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    cba.alphaBlendOp = VK_BLEND_OP_ADD;
    cba.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
                         VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;

    VkPipelineColorBlendStateCreateInfo cb;
    memset(&cb, 0, sizeof(cb));
    cb.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    cb.logicOp = VK_LOGIC_OP_COPY;
    cb.attachmentCount = 1;
    cb.pAttachments = &cba;

    int32_t dyn_states[2] = { VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR };
    VkPipelineDynamicStateCreateInfo dyn;
    memset(&dyn, 0, sizeof(dyn));
    dyn.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
    dyn.dynamicStateCount = 2;
    dyn.pDynamicStates = dyn_states;

    VkGraphicsPipelineCreateInfo gpci;
    memset(&gpci, 0, sizeof(gpci));
    gpci.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    gpci.stageCount = 2;
    gpci.pStages = stages;
    gpci.pVertexInputState = &vi;
    gpci.pInputAssemblyState = &ia;
    gpci.pViewportState = &vp;
    gpci.pRasterizationState = &rs;
    gpci.pMultisampleState = &ms;
    gpci.pDepthStencilState = &ds;
    gpci.pColorBlendState = &cb;
    gpci.pDynamicState = &dyn;
    gpci.layout = s_vk.playout;
    gpci.renderPass = s_vk.rpass;

    VkResult pr1 = s_vk.CreateGraphicsPipelines(s_vk.dev, 0, 1, &gpci, NULL, &s_vk.pipe_opaque);
    ds.depthWriteEnable = VK_FALSE;
    cba.blendEnable = VK_TRUE;
    VkResult pr2 = s_vk.CreateGraphicsPipelines(s_vk.dev, 0, 1, &gpci, NULL, &s_vk.pipe_blend);
    ds.depthWriteEnable = VK_TRUE;
    VkResult pr3 = s_vk.CreateGraphicsPipelines(s_vk.dev, 0, 1, &gpci, NULL, &s_vk.pipe_blend_dw);
    s_vk.DestroyShaderModule(s_vk.dev, vmod, NULL);
    s_vk.DestroyShaderModule(s_vk.dev, fmod, NULL);
    if (pr1 != VK_SUCCESS || pr2 != VK_SUCCESS || pr3 != VK_SUCCESS) { vk_shutdown(); return 0; }

    /* 9 samplers (U/V CLAMP, REPEAT, MIRROR) */
    for (int u = 0; u < 3; u++) {
        for (int v = 0; v < 3; v++) {
            VkSamplerCreateInfo sci;
            memset(&sci, 0, sizeof(sci));
            sci.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
            sci.magFilter = VK_FILTER_NEAREST;
            sci.minFilter = VK_FILTER_NEAREST;
            sci.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
            sci.addressModeU = vk_addr_mode(u);
            sci.addressModeV = vk_addr_mode(v);
            sci.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
            sci.compareOp = VK_COMPARE_OP_NEVER;
            sci.borderColor = VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK;
            if (s_vk.CreateSampler(s_vk.dev, &sci, NULL, &s_vk.samplers[u * 3 + v]) != VK_SUCCESS) {
                vk_shutdown();
                return 0;
            }
        }
    }

    /* Vertex, staging upload, and readback buffers */
    if (!vk_create_buffer((VkDeviceSize)PSZ_GPU_MAX_3D_VERTS * sizeof(PszGpuVert),
                          VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
                          VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, 0,
                          &s_vk.vbuf, &s_vk.vbuf_mem, &s_vk.vbuf_ptr, NULL)) {
        vk_shutdown();
        return 0;
    }
    if (!vk_create_buffer(VK_UPLOAD_STAGING_BYTES,
                          VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                          VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, 0,
                          &s_vk.up_buf, &s_vk.up_mem, &s_vk.up_ptr, NULL)) {
        vk_shutdown();
        return 0;
    }
    if (!vk_create_buffer(VK_READBACK_BYTES,
                          VK_BUFFER_USAGE_TRANSFER_DST_BIT,
                          VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_CACHED_BIT,
                          VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                          &s_vk.rb_buf, &s_vk.rb_mem, &s_vk.rb_ptr, &s_vk.rb_coherent)) {
        vk_shutdown();
        return 0;
    }

    /* Upload 1x1 white texture to slot PSZ_GPU_MAX_TEX_SLOTS */
    uint32_t white = 0xffffffffu;
    vk_upload_slot_internal(PSZ_GPU_MAX_TEX_SLOTS, 1, 1, &white, PSZ_GPU_ADDR_CLAMP, PSZ_GPU_ADDR_CLAMP);

    s_vk.inited = 1;
    return 1;
}

static void vk_upload_texture(int slot, int w, int h, const uint32_t *rgba,
                              int addr_u, int addr_v) {
    if (!s_vk.inited || slot < 0 || slot >= PSZ_GPU_MAX_TEX_SLOTS) return;
    vk_upload_slot_internal(slot, w, h, rgba, addr_u, addr_v);
}

static void vk_clear_textures(void) {
    if (!s_vk.inited) return;
    s_vk.DeviceWaitIdle(s_vk.dev);
    for (int i = 0; i < PSZ_GPU_MAX_TEX_SLOTS; i++) {
        vk_destroy_tex(&s_vk.tex[i]);
    }
}

static int vk_render_frame(int w, int h, uint32_t clear_argb,
                           const PszGpuVert *verts, uint32_t vert_cnt,
                           const PszGpuBatch *batches, uint32_t batch_cnt,
                           uint32_t *out_argb) {
    if (!s_vk.inited || w <= 0 || h <= 0 || !out_argb) return 0;
    if (!vk_ensure_rt(w, h)) return 0;

    if (vert_cnt > 0) {
        memcpy(s_vk.vbuf_ptr, verts, (size_t)vert_cnt * sizeof(PszGpuVert));
    }

    s_vk.ResetCommandBuffer(s_vk.draw_cmd, 0);
    VkCommandBufferBeginInfo bi;
    memset(&bi, 0, sizeof(bi));
    bi.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    s_vk.BeginCommandBuffer(s_vk.draw_cmd, &bi);

    float ca = (float)(clear_argb >> 24) * (1.0f / 255.0f);
    float cr = (float)((clear_argb >> 16) & 0xffu) * (1.0f / 255.0f) * ca;
    float cg = (float)((clear_argb >> 8) & 0xffu)  * (1.0f / 255.0f) * ca;
    float cb = (float)(clear_argb & 0xffu)         * (1.0f / 255.0f) * ca;

    VkClearValue clears[2];
    memset(clears, 0, sizeof(clears));
    clears[0].color.float32[0] = cr;
    clears[0].color.float32[1] = cg;
    clears[0].color.float32[2] = cb;
    clears[0].color.float32[3] = ca;
    clears[1].depthStencil.depth = 1.0f;
    clears[1].depthStencil.stencil = 0;

    VkRenderPassBeginInfo rpbi;
    memset(&rpbi, 0, sizeof(rpbi));
    rpbi.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    rpbi.renderPass = s_vk.rpass;
    rpbi.framebuffer = s_vk.rt_fb;
    rpbi.renderArea.extent.width = (uint32_t)w;
    rpbi.renderArea.extent.height = (uint32_t)h;
    rpbi.clearValueCount = 2;
    rpbi.pClearValues = clears;
    s_vk.CmdBeginRenderPass(s_vk.draw_cmd, &rpbi, VK_SUBPASS_CONTENTS_INLINE);

    VkViewport vp = { 0.0f, 0.0f, (float)w, (float)h, 0.0f, 1.0f };
    VkRect2D sc = { { 0, 0 }, { (uint32_t)w, (uint32_t)h } };
    s_vk.CmdSetViewport(s_vk.draw_cmd, 0, 1, &vp);
    s_vk.CmdSetScissor(s_vk.draw_cmd, 0, 1, &sc);

    if (vert_cnt > 0 && batch_cnt > 0) {
        VkDeviceSize voff = 0;
        s_vk.CmdBindVertexBuffers(s_vk.draw_cmd, 0, 1, &s_vk.vbuf, &voff);
        int cur_pipe = -1;
        int cur_slot = -2;
        for (uint32_t bi_i = 0; bi_i < batch_cnt; bi_i++) {
            const PszGpuBatch *b = &batches[bi_i];
            if (b->vert_count == 0) continue;
            int want_pipe = (b->pass_mode == 0u) ? 0 : (b->depth_write ? 2 : 1);
            if (want_pipe != cur_pipe) {
                cur_pipe = want_pipe;
                VkPipeline pipe = (want_pipe == 0) ? s_vk.pipe_opaque
                                : (want_pipe == 2 ? s_vk.pipe_blend_dw : s_vk.pipe_blend);
                s_vk.CmdBindPipeline(s_vk.draw_cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipe);
            }
            int slot = (b->tex_slot >= 0 && b->tex_slot < PSZ_GPU_MAX_TEX_SLOTS && s_vk.tex[b->tex_slot].view)
                     ? (int)b->tex_slot : PSZ_GPU_MAX_TEX_SLOTS;
            if (slot != cur_slot) {
                cur_slot = slot;
                s_vk.CmdBindDescriptorSets(s_vk.draw_cmd, VK_PIPELINE_BIND_POINT_GRAPHICS,
                                           s_vk.playout, 0, 1, &s_vk.dsets[slot], 0, NULL);
            }
            s_vk.CmdDraw(s_vk.draw_cmd, b->vert_count, 1, b->first_vert, 0);
        }
    }

    s_vk.CmdEndRenderPass(s_vk.draw_cmd);

    VkBufferImageCopy creg;
    memset(&creg, 0, sizeof(creg));
    creg.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    creg.imageSubresource.layerCount = 1;
    creg.imageExtent.width = (uint32_t)w;
    creg.imageExtent.height = (uint32_t)h;
    creg.imageExtent.depth = 1;
    s_vk.CmdCopyImageToBuffer(s_vk.draw_cmd, s_vk.rt_color_img,
                              VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, s_vk.rb_buf, 1, &creg);
    s_vk.EndCommandBuffer(s_vk.draw_cmd);

    s_vk.ResetFences(s_vk.dev, 1, &s_vk.fence);
    VkSubmitInfo si;
    memset(&si, 0, sizeof(si));
    si.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    si.commandBufferCount = 1;
    si.pCommandBuffers = &s_vk.draw_cmd;
    if (s_vk.QueueSubmit(s_vk.queue, 1, &si, s_vk.fence) != VK_SUCCESS) return 0;
    s_vk.WaitForFences(s_vk.dev, 1, &s_vk.fence, VK_TRUE, ~0ULL);

    VkDeviceSize nbytes = (VkDeviceSize)w * (VkDeviceSize)h * 4u;
    if (!s_vk.rb_coherent) {
        VkMappedMemoryRange rng;
        memset(&rng, 0, sizeof(rng));
        rng.sType = VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE;
        rng.memory = s_vk.rb_mem;
        rng.offset = 0;
        rng.size = VK_WHOLE_SIZE;
        s_vk.InvalidateMappedMemoryRanges(s_vk.dev, 1, &rng);
    }
    if (!s_vk.color_is_rgba) {
        memcpy(out_argb, s_vk.rb_ptr, (size_t)nbytes);
    } else {
        const uint32_t *src = (const uint32_t *)s_vk.rb_ptr;
        int npix = w * h;
        for (int i = 0; i < npix; i++) {
            uint32_t p = src[i];
            out_argb[i] = (p & 0xff00ff00u) | ((p & 0xffu) << 16) | ((p >> 16) & 0xffu);
        }
    }
    return 1;
}

const PszGpuOps g_psz_gpu_vulkan = {
    PSZ_GPU_VULKAN,
    "VK",
    "VULKAN",
    NULL,
    vk_init,
    vk_shutdown,
    vk_upload_texture,
    vk_clear_textures,
    vk_render_frame,
};
