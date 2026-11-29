#pragma once
#include <GLFW/glfw3.h>


//Size:8*1+4*2=16bytes
struct WindowDescriptor
{
    const char* Title = "";
    int32_t Width = 0, Height = 0;
};

//Size:16*1+8*1=24bytes
class Window
{
public:
    //C-tors
    Window() = default;
    Window(const WindowDescriptor& wndDesc) { InitContext(wndDesc); }
    ~Window() { Shutdown(); }

    //No shallow copies for now
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    //Main logic
    bool InitContext(const WindowDescriptor& wndDesc) 
    {
        if(glfwInit() != GLFW_TRUE)
        {
            NR_DCLOG("Cant init GLFW");
            return false;
        }

        //Hardcoding for now
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        nm_Context = glfwCreateWindow(wndDesc.Width, wndDesc.Height, wndDesc.Title, nullptr, nullptr);
        if(!nm_Context)
        {
            NR_DCLOG("Cant create window");
            return false;
        }


        nm_WndDesc = wndDesc;
        return true;
    }

    void Shutdown()
    {
        if (nm_Context)
        {
            glfwDestroyWindow(nm_Context);
            nm_Context = nullptr;
        }

        glfwTerminate();
    }

    
    void PollEvents() const { glfwPollEvents(); }
    void SwapBuffers() const { glfwSwapBuffers(nm_Context); }
    
    //Getters
    void GetSize(int32_t& Width, int32_t& Height) const { Width = nm_WndDesc.Width; Height = nm_WndDesc.Height; }
    bool ShouldClose() const { return glfwWindowShouldClose(nm_Context); }

    //Operators
    operator GLFWwindow*() { return nm_Context; }
    operator const GLFWwindow*() const { return nm_Context; }

private:
    WindowDescriptor nm_WndDesc;
    GLFWwindow* nm_Context = nullptr;
};
