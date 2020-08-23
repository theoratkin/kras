#pragma once

#include "../../window.hpp"

namespace kr {
namespace gfx {
namespace opengl {

class Window : public gfx::Window {
public:
	Window(const CreateInfo& info);
	virtual ~Window();

	virtual SDL_Window* window() const override { return p_window; }

private:
	void create_window(const CreateInfo& info);

private:
	SDL_Window* p_window;
};

}}}
