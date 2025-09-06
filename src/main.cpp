#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>
#include <spdlog/spdlog.h>
#include <iostream>

static void glfw_error_callback(int error, const char* description)
{
    spdlog::error("GLFW Error {}: {}", error, description);
}

class ColorPanel
{
private:
    ImVec4 background_color{0.45f, 0.55f, 0.60f, 1.00f};
    bool show_color_picker = false;

public:
    void render()
    {
        // Create main window
        ImGui::Begin(u8"ColorPanel - 调色盘工具");
        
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
                spdlog::info("Background color changed to RGB({:.2f}, {:.2f}, {:.2f})", 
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
    
    const ImVec4& getBackgroundColor() const { return background_color; }
};

int main()
{
    // 设置GLFW错误回调
    glfwSetErrorCallback(glfw_error_callback);
    
    if (!glfwInit())
    {
        spdlog::error("Failed to initialize GLFW");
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
        spdlog::error("Failed to create GLFW window");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // 启用垂直同步

    // 初始化GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        spdlog::error("Failed to initialize GLAD");
        glfwTerminate();
        return -1;
    }

    // Setup ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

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

    // 创建调色盘应用
    ColorPanel color_panel;
    
    spdlog::info("ColorPanel application started");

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

    // 清理
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    spdlog::info("ColorPanel application terminated");
    return 0;
}