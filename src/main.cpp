#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>
#include "logger.h"
#include <filesystem>

#ifdef WIN32
#include <windows.h>
#endif

#include "system_monitor.h"

static void glfw_error_callback(int error, const char* description)
{
    LOG_ERROR("GLFW Error {}: {}", error, description);
}

// Ensure config directory exists and return imgui.ini path
static std::string setup_config_directory()
{
    std::filesystem::path config_dir = "config";
    
    // Create config directory if it doesn't exist
    if (!std::filesystem::exists(config_dir))
    {
        std::filesystem::create_directories(config_dir);
        LOG_INFO("Created config directory: {}", config_dir.string());
    }
    
    std::filesystem::path imgui_ini_path = config_dir / "imgui.ini";
    return imgui_ini_path.string();
}

class ColorPanel
{
private:
    ImVec4 background_color{0.45f, 0.55f, 0.60f, 1.00f};
    bool show_color_picker = false;
    SystemMonitor system_monitor;

public:
    bool initialize()
    {
        return system_monitor.initialize();
    }
    
    void shutdown()
    {
        system_monitor.shutdown();
    }
    void render()
    {
        // Update system monitoring data
        system_monitor.update();
        const auto& stats = system_monitor.get_stats();
        
        // Create main window with fixed size to accommodate status bar
        ImGui::SetNextWindowSize(ImVec2(400, 200), ImGuiCond_FirstUseEver);
        ImGui::Begin(u8"ColorPanel - 调色盘工具", nullptr, ImGuiWindowFlags_NoResize);
        
        ImGui::Text(u8"欢迎使用调色盘工具！");
        ImGui::Spacing();
        
        // Set background color button
        if (ImGui::Button(u8"设置背景色", ImVec2(120, 30)))
        {
            show_color_picker = true;
        }
        
        ImGui::SameLine();
        
        // Show current background color
        ImGui::ColorButton(u8"当前背景色", background_color, ImGuiColorEditFlags_None, ImVec2(50, 30));
        
        ImGui::Spacing();
        ImGui::Text(u8"当前背景色 RGB: %.2f, %.2f, %.2f", 
                   background_color.x, background_color.y, background_color.z);
        
        ImGui::Separator();
        
        // Status bar at the bottom
        render_status_bar(stats);
        
        ImGui::End();
        
        // Color picker dialog
        if (show_color_picker)
        {
            ImGui::Begin(u8"颜色选择器", &show_color_picker, ImGuiWindowFlags_AlwaysAutoResize);
            
            ImGui::Text(u8"选择您喜欢的背景颜色：");
            ImGui::Spacing();
            
            // Color picker control
            if (ImGui::ColorPicker4("##picker", (float*)&background_color, 
                                  ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_NoSmallPreview))
            {
                // Real-time preview when color changes
            }
            
            ImGui::Spacing();
            
            if (ImGui::Button(u8"确定", ImVec2(100, 30)))
            {
                show_color_picker = false;
                LOG_INFO("Background color changed to RGB({:.2f}, {:.2f}, {:.2f})", 
                           background_color.x, background_color.y, background_color.z);
            }
            
            ImGui::SameLine();
            
            if (ImGui::Button(u8"取消", ImVec2(100, 30)))
            {
                show_color_picker = false;
            }
            
            ImGui::End();
        }
    }
    
private:
    void render_status_bar(const SystemStats& stats)
    {
        ImGui::Text(u8"系统状态");
        
        // CPU Usage
        ImGui::Text("CPU: %.1f%%", stats.cpu_usage);
        ImGui::SameLine();
        ImGui::ProgressBar(stats.cpu_usage / 100.0f, ImVec2(80, 0));
        
        ImGui::SameLine();
        ImGui::Dummy(ImVec2(10, 0)); // Spacing
        ImGui::SameLine();
        
        // Memory Usage
        ImGui::Text(u8"内存: %zu/%zu MB (%.1f%%)", 
                   stats.memory_used_mb, stats.memory_total_mb, stats.memory_usage);
        
        // GPU Info on second line
        if (!stats.gpu_name.empty() && stats.gpu_name != "Unknown")
        {
            ImGui::Text("GPU: %s", stats.gpu_name.c_str());
            if (stats.gpu_usage > 0.0f)
            {
                ImGui::SameLine();
                ImGui::Text("(%.1f%%)", stats.gpu_usage);
            }
        }
        else
        {
            ImGui::Text("GPU: %s", stats.gpu_name.c_str());
        }
    }

public:
    const ImVec4& getBackgroundColor() const { return background_color; }
};

// Application entry point for both console and WIN32
int run_application()
{
    // Initialize logger first
    Logger::init();
    LOG_INFO("ColorPanel application starting");
    
    // Set GLFW error callback
    glfwSetErrorCallback(glfw_error_callback);
    
    if (!glfwInit())
    {
        LOG_ERROR("Failed to initialize GLFW");
        return -1;
    }

    // GL 3.0 + GLSL 130
    const char* glsl_version = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

    // Create window
    GLFWwindow* window = glfwCreateWindow(800, 600, u8"ColorPanel - 调色盘工具", nullptr, nullptr);
    if (window == nullptr)
    {
        LOG_ERROR("Failed to create GLFW window");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // 启用垂直同步

    // 初始化GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        LOG_ERROR("Failed to initialize GLAD");
        glfwTerminate();
        return -1;
    }

    // Setup config directory and ImGui ini file path
    static std::string imgui_ini_path = setup_config_directory();
    
    // Setup ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    
    // Set custom ini file path
    io.IniFilename = imgui_ini_path.c_str();

    // Setup ImGui style
    ImGui::StyleColorsDark();
    
    // Load Chinese font to support Chinese characters
    io.Fonts->AddFontFromFileTTF("c:\\windows\\fonts\\simhei.ttf", 18.0f, NULL, io.Fonts->GetGlyphRangesChineseFull());
    // Fallback to default font if Chinese font is not available
    if (io.Fonts->Fonts.Size == 0) {
        io.Fonts->AddFontDefault();
    }

    // 设置平台/渲染器绑定
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    // Create ColorPanel application
    ColorPanel color_panel;
    
    // Initialize system monitoring
    if (!color_panel.initialize())
    {
        LOG_WARN("System monitoring initialization failed, but continuing...");
    }
    
    LOG_INFO("ColorPanel GUI initialized successfully");

    // 主循环
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        // 开始ImGui帧
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // 渲染调色盘界面
        color_panel.render();

        // 渲染
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        
        // 使用选择的背景色清屏
        const auto& bg_color = color_panel.getBackgroundColor();
        glClearColor(bg_color.x, bg_color.y, bg_color.z, bg_color.w);
        glClear(GL_COLOR_BUFFER_BIT);
        
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    // Cleanup
    color_panel.shutdown();
    
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    LOG_INFO("ColorPanel application terminated");
    Logger::shutdown();
    return 0;
}

// WIN32 application entry point
#ifdef WIN32
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    return run_application();
}
#endif

// Console application entry point
int main()
{
    return run_application();
}