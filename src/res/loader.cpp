#include <iostream>
#include <stdexcept>
#include <SDL2/SDL_image.h>

#include "loader.hpp"
#include "private/resource_manager.hpp"

namespace kr {
namespace res {

Loader::Loader(const char* proj_path)
{
	ResourceManager::CreateInfo info;
	info.project_path = proj_path;
	p_res_mngr = new ResourceManager(info);
	p_obj_loader = new OBJLoader(p_res_mngr);
}

Loader::~Loader()
{
	delete p_obj_loader;
	delete p_res_mngr;
}

ImageResource Loader::load_image(const std::string& path)
{
	ImageResource res;
	// Loading image.
	res.surface = IMG_Load(path.c_str());
	if (!res.surface) {
		throw std::runtime_error(
			std::string("Couldn't load the texture: ") + IMG_GetError());
	}

	res.width  = res.surface->w;
	res.height = res.surface->h;
	res.pixels = res.surface->pixels;
	//res.format = gfx::format_from_sdl(res.surface->format->format);
	res.size   = res.surface->pitch * res.height;

	return res;
}

void Loader::free_image(const ImageResource& image)
{
	SDL_FreeSurface(image.surface);
}

OBJModel Loader::load_model(const std::string& path)
{
	return p_obj_loader->load(path);
}

}}
