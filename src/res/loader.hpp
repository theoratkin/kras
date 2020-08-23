#pragma once

#include <string>
#include <SDL2/SDL.h>

#include "gfx/format.hpp"

#include "private/wavefront/obj_loader.hpp"

namespace kr {
namespace res {

struct ImageResource {
	SDL_Surface* surface;
	uint32_t width, height;
	void* pixels;
	gfx::Format format;
	unsigned size;
};

class Loader {
public:
	Loader(const char* proj_path);
	~Loader();

	ImageResource load_image(const std::string& path);
	void free_image(const ImageResource& image);

	OBJModel load_model(const std::string& path);

public:
	ResourceManager* resource_manager() const noexcept
	{ return p_res_mngr; }

private:
	ResourceManager* p_res_mngr;
	OBJLoader* p_obj_loader;
};

}}
