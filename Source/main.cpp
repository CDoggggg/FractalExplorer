#include <windows.h>

#define GLFW_EXPOSE_NATIVE_WIN32

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <GLFW/glfw3native.h>

#include "imgui.h"
#include "Template/Log.h"
#include "Template/ShaderProgram.h"
#include "Template/Window.h"

#include "RendererController.h"
#include "CallbackController.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

#include "resID.h"

#define INITIAL_WINDOW_WIDTH  800
#define INITIAL_WINDOW_HEIGHT 800

#define MSAA_SAMPLES 16

int main() {
	Log::debug("Starting main");

	glfwInit();

	{ // Extra scope to ensure all GL related destructors are called (for example in Window class) before glfwTerminate
		// Enable MSAA x16
		glfwWindowHint(GLFW_SAMPLES, MSAA_SAMPLES);

		Window window(INITIAL_WINDOW_WIDTH, INITIAL_WINDOW_HEIGHT, "Assignment 1: Fractals");

		// Set window icon from embedded resource
		SetClassLongPtr(glfwGetWin32Window(window.getGLFWwindow()), GCLP_HICON, reinterpret_cast<LONG_PTR>(LoadIcon(GetModuleHandle(nullptr), MAKEINTRESOURCE(ICON_ID))));

		// Make ImGUI context
		{
			IMGUI_CHECKVERSION();
			ImGui::CreateContext();
			ImGui_ImplGlfw_InitForOpenGL(window.getGLFWwindow(), false);
			ImGui_ImplOpenGL3_Init("#version 330");
			glfwSetCharCallback(window.getGLFWwindow(), ImGui_ImplGlfw_CharCallback);

			ImGuiIO& io = ImGui::GetIO();
			io.IniFilename = nullptr;
		}

		// Shaders - get shader data from embedded resources
		const HMODULE hModule = GetModuleHandle(nullptr);
		const auto vertexSource = std::string(
			static_cast<const char *>(LockResource(LoadResource(hModule, FindResource(hModule, MAKEINTRESOURCE(VERTEX_SHADER_ID), RT_RCDATA)))),
			SizeofResource(hModule, FindResource(hModule, MAKEINTRESOURCE(VERTEX_SHADER_ID), RT_RCDATA)));
		const auto fragmentSource = std::string(
			static_cast<const char *>(LockResource(LoadResource(hModule, FindResource(hModule, MAKEINTRESOURCE(FRAGMENT_SHADER_ID), RT_RCDATA)))),
			SizeofResource(hModule, FindResource(hModule, MAKEINTRESOURCE(FRAGMENT_SHADER_ID), RT_RCDATA)));
		const ShaderProgram shader(vertexSource, fragmentSource, false);

		RendererController rendererController(INITIAL_WINDOW_WIDTH, INITIAL_WINDOW_HEIGHT);

		// Callbacks
		const auto callback_ptr = std::make_shared<CallbackController>(rendererController, window.getGLFWwindow());
		window.setCallbacks(callback_ptr);

		rendererController.ComputeAllAndPush();

		// Render loop
		while (!window.shouldClose()) {
			glfwPollEvents();

			shader.use();

			rendererController.Render();

			window.swapBuffers();
		}
		// Destroy ImGUI context
		{
			ImGui_ImplOpenGL3_Shutdown();
			ImGui_ImplGlfw_Shutdown();
			ImGui::DestroyContext();
		}
	}

	glfwTerminate();
	return 0;
}