#include <jni.h>
#include <pthread.h>
#include <dlfcn.h>
#include <link.h>
#include <unistd.h>
#include <cstring>
#include <cstdint>
#include <cmath>
#include <mutex>
#include <atomic>
#include <android/log.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include "And64InlineHook.hpp"
#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_internal.h>
#include "halas_menu.h"

extern "C" void ESP_Init(uintptr_t);
extern "C" void ESP_Render(ImDrawList*, int, int);
extern "C" void ESP_SetHookReady();

static std::atomic<uintptr_t> g_il2cpp_base{0};
static std::atomic<bool> g_imgui_ready{false}, g_imgui_failed{false};
static std::mutex g_init_mtx, g_swap_mtx;
static EGLContext g_init_ctx = EGL_NO_CONTEXT;
using PFN_Swap = EGLBoolean(*)(EGLDisplay, EGLSurface);
static PFN_Swap orig_Swap = nullptr;

static int find_il2cpp_cb(struct dl_phdr_info* info, size_t, void*) {
    if (info->dlpi_name && strstr(info->dlpi_name, "libil2cpp.so")) {
        g_il2cpp_base.store((uintptr_t)info->dlpi_addr);
        return 1;
    }
    return 0;
}
static uintptr_t find_base() {
    dl_iterate_phdr(find_il2cpp_cb, nullptr);
    return g_il2cpp_base.load();
}

static bool InitImGui() {
    std::lock_guard<std::mutex> lk(g_init_mtx);
    if (g_imgui_ready.load()) return true;
    if (g_imgui_failed.load()) return false;
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    halas::SetupStyle();
    halas::LoadFonts(nullptr, 17.f);
    if (!ImGui_ImplOpenGL3_Init("#version 300 es")) {
        ImGui::DestroyContext();
        g_imgui_failed.store(true);
        return false;
    }
    g_init_ctx = eglGetCurrentContext();
    g_imgui_ready.store(true);
    ESP_SetHookReady();
    return true;
}

static EGLBoolean hk_Swap(EGLDisplay dpy, EGLSurface surf) {
    if (!orig_Swap) return EGL_FALSE;
    if (!dpy || surf == EGL_NO_SURFACE) return orig_Swap(dpy, surf);
    EGLContext cur = eglGetCurrentContext();
    if (cur == EGL_NO_CONTEXT || g_imgui_failed.load()) return orig_Swap(dpy, surf);
    if (!g_imgui_ready.load()) {
        if (!InitImGui()) return orig_Swap(dpy, surf);
    }
    if (cur != g_init_ctx) return orig_Swap(dpy, surf);
    std::unique_lock<std::mutex> lock(g_swap_mtx, std::try_to_lock);
    if (!lock.owns_lock()) return orig_Swap(dpy, surf);
    if (!ImGui::GetCurrentContext()) return orig_Swap(dpy, surf);
    EGLint w = 0, h = 0;
    if (!eglQuerySurface(dpy, surf, EGL_WIDTH, &w)) return orig_Swap(dpy, surf);
    if (!eglQuerySurface(dpy, surf, EGL_HEIGHT, &h)) return orig_Swap(dpy, surf);
    if (w <= 0 || h <= 0) return orig_Swap(dpy, surf);
    ImGuiIO& io = ImGui::GetIO();
    ImGui_ImplOpenGL3_NewFrame();
    io.DisplaySize = ImVec2((float)w, (float)h);
    io.DeltaTime = 1.f / 60.f;
    ImGui::NewFrame();
    ESP_Render(ImGui::GetBackgroundDrawList(), w, h);
    halas::Draw();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    return orig_Swap(dpy, surf);
}

static void* worker(void*) {
    void* egl = nullptr;
    for (int i = 0; i < 300 && !egl; i++) {
        egl = dlopen("libEGL.so", RTLD_NOW | RTLD_GLOBAL);
        if (!egl) usleep(100000);
    }
    if (!egl) return nullptr;
    void* sa = dlsym(egl, "eglSwapBuffers");
    if (!sa) return nullptr;
    A64HookFunction(sa, (void*)hk_Swap, (void**)&orig_Swap);
    for (int i = 0; i < 600; i++) {
        uintptr_t b = find_base();
        if (b) { ESP_Init(b); return nullptr; }
        usleep(100000);
    }
    return nullptr;
}

extern "C" JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM* vm, void*) {
    pthread_t th;
    pthread_create(&th, nullptr, worker, nullptr);
    pthread_detach(th);
    return JNI_VERSION_1_6;
}
