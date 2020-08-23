#include <stdexcept>
#include <string>
#include <SDL2/SDL.h>
#include "window.hpp"

namespace kr {
namespace gfx {
namespace opengl {

Window::Window(const CreateInfo& info)
{
	create_window(info);
}

Window::~Window()
{
	SDL_DestroyWindow(p_window);
	SDL_Quit();
}

void Window::create_window(const CreateInfo& info)
{
	// Initialize video.
	int res = SDL_Init(SDL_INIT_VIDEO);
	if (res != 0) {
		throw std::runtime_error(
			std::string("Failed to initialize SDL: ") + SDL_GetError()
		);
	}

	// Create window.
	p_window = SDL_CreateWindow(
		info.title,
		info.x, info.y,
		info.w, info.h,
		info.flags | SDL_WINDOW_OPENGL
	);
	if (!p_window) {
		throw std::runtime_error(
			std::string("Couldn't create window: ") + SDL_GetError()
		);
	}
}

}}}
