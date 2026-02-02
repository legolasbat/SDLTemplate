#include "SDL3/SDL_render.h"
#include <imgui.h>
#include <backends/imgui_impl_sdl3.h>
#include <backends/imgui_impl_opengl3.h>
#include <SDL3/SDL.h>
#include <glad/glad.h>

typedef struct {
	SDL_Window* window;
	SDL_GLContext glContext;
} AppState;


int main(int argc, char* argv[]) {
	// Init systems
	if(!SDL_Init(SDL_INIT_EVENTS | SDL_INIT_VIDEO)) {
		SDL_Log("Couldn't initialize SDL: %s\n", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);

	AppState* as = (AppState*)SDL_calloc(1, sizeof(AppState));
	if(!as) {
		return SDL_APP_FAILURE;
	}

	// Create window and renderer
	as->window = SDL_CreateWindow("", 800, 600, SDL_WINDOW_RESIZABLE | SDL_WINDOW_OPENGL);
	if (as->window == nullptr) {
		SDL_Log("Couldn't craete window: %s\n", SDL_GetError());
		SDL_Quit();
		return SDL_APP_FAILURE;
	}

	// Create OpenGL context
	as->glContext = SDL_GL_CreateContext(as->window);
	if (as->glContext == nullptr) {
		SDL_Log("SDL_GL_CreateContext Error: %s\n", SDL_GetError());
		SDL_DestroyWindow(as->window);
		SDL_Quit();
		return SDL_APP_FAILURE;
	}

	// Load OpenGL functions using glad
	if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
		SDL_Log("Failed to initialize GLAD");
		SDL_GL_DestroyContext(as->glContext);
		SDL_DestroyWindow(as->window);
		SDL_Quit();
		return SDL_APP_FAILURE;
	}

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
	io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;

	ImGui::StyleColorsDark();

	ImGui_ImplSDL3_InitForOpenGL(as->window, as->glContext);
	ImGui_ImplOpenGL3_Init("#version 460");

	bool done = false;

	while(!done) {
		// Event handle
		SDL_Event event;
		while(SDL_PollEvent(&event)) {
			ImGui_ImplSDL3_ProcessEvent(&event);
			
			if(event.type == SDL_EVENT_KEY_DOWN || event.type == SDL_EVENT_QUIT) {
				done = true;
			}
		}
		
		// Start frame
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplSDL3_NewFrame();
		ImGui::NewFrame();

		// Menu bar
		if(ImGui::BeginMainMenuBar()) {
			if(ImGui::BeginMenu("File")) {
				if(ImGui::MenuItem("Close")) {
					done = true;
				}
				ImGui::EndMenu();
			}
			ImGui::EndMainMenuBar();
		}

		// Update window size
		int w = 0, h = 0;
		SDL_GetWindowSizeInPixels(as->window, &w, &h);
		glViewport(0, 0, w, h);
		glClear(GL_COLOR_BUFFER_BIT);

		// Render
		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		//view port stuff
		if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
		{
			SDL_Window* backup_current_window = SDL_GL_GetCurrentWindow();
			SDL_GLContext backup_current_context = SDL_GL_GetCurrentContext();
			ImGui::UpdatePlatformWindows();
			ImGui::RenderPlatformWindowsDefault();
			SDL_GL_MakeCurrent(backup_current_window, backup_current_context);
		}

		SDL_GL_SwapWindow(as->window);
	}
	
	// Cleanup
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplSDL3_Shutdown();
	ImGui::DestroyContext();

	if(as) {
		SDL_GL_DestroyContext(as->glContext);
		SDL_DestroyWindow(as->window);
		SDL_free(as);
	}

	SDL_Quit();

	return 0;
}
