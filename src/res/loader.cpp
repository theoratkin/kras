#include <iostream>
#include <fstream>
#include <stdexcept>
#include <SDL2/SDL_image.h>

#include "loader.hpp"
#include "core/filesys.hpp"
#include "private/wavefront/obj_loader.hpp"

namespace kr {
namespace res {

bool Model::Vertex::operator==(const Vertex& other) const
{
	return
		pos == other.pos &&
		normal == other.normal &&
		texcoord == other.texcoord &&
		color == other.color &&
		material == other.material;
}

Loader::Loader(Reader* reader, gfx::Device* device)
	: p_reader(reader), p_device(device)
{
	p_obj_loader = new OBJLoader(reader);
}

Loader::~Loader()
{
	delete p_obj_loader;
}

gfx::Image* Loader::image(const std::string& path)
{
	// Loading image.
	SDL_Surface* surface = IMG_Load(path.c_str());
	if (!surface) {
		throw std::runtime_error(
			std::string("Couldn't load the texture: ") + IMG_GetError());
	}

	gfx::Image::Info info;
	{
		info.format     = gfx::format_from_sdl(surface->format->format);
		info.width      = surface->w;
		info.height     = surface->h;
		info.pixels     = surface->pixels;
		info.mag_filter = kr::gfx::Filter::Nearest;
		info.min_filter = kr::gfx::Filter::Nearest;
		info.gen_mipmap = true;
	}
	gfx::Image* image = p_device->create_image(info);

	SDL_FreeSurface(surface);

	return image;
}

Model Loader::model(const std::string& path)
{
	return p_obj_loader->load(path);
}

}}
