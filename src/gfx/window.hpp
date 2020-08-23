#pragma once

class SDL_Window;

namespace kr {
namespace gfx {

class Window {
public:
	struct CreateInfo {
		const char* title;
		int w, h;
		int x, y;
		uint32_t flags = 0;
	};

public:
	virtual ~Window() {};

	virtual SDL_Window* window() const = 0;
};

}}
