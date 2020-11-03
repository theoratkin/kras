#include <iostream>
#include <fstream>
#include <stdexcept>
#include <SDL2/SDL_image.h>

#include "loader.hpp"
#include "core/filesys.hpp"
#include "private/wavefront/obj_loader.hpp"

namespace kr {
namespace res {

Image::~Image()
{
	SDL_FreeSurface(surface);
}

bool Model::Vertex::operator==(const Vertex& other) const
{
	return
		pos == other.pos &&
		normal == other.normal &&
		texcoord == other.texcoord &&
		color == other.color &&
		material == other.material;
}

Loader::Loader(const char* proj_path)
{
	m_project_path = proj_path;
	p_obj_loader = new OBJLoader(this);
}

Loader::~Loader()
{
	delete p_obj_loader;
}

Image Loader::load_image(const std::string& path)
{
	Image res;
	// Loading image.
	res.surface = IMG_Load(path.c_str());
	if (!res.surface) {
		throw std::runtime_error(
			std::string("Couldn't load the texture: ") + IMG_GetError());
	}

	res.width  = res.surface->w;
	res.height = res.surface->h;
	res.pixels = res.surface->pixels;
	res.format = gfx::format_from_sdl(res.surface->format->format);
	res.size   = res.surface->pitch * res.height;

	return res;
}

Model Loader::load_model(const std::string& path)
{
	return p_obj_loader->load(path);
}

bool Loader::exists(std::string path)
{
	return Filesys::file_exists(resolve(path));
}

std::string Loader::resolve(std::string path)
{
	static const std::string prefix = "res://";
	if (!path.compare(0, prefix.size(), prefix))
		path = path.substr(prefix.size());

	return m_project_path + "/" + path;
}

Data Loader::load(std::string path)
{
	path = resolve(path);
	std::ifstream file(path, std::ios::in | std::ios::ate);
	if (!file.is_open())
		throw std::runtime_error("Failed to load resource: " + path);

	size_t size = file.tellg();
	Data res(size);

	file.seekg(0);
	file.read(res.m_data.data(), size);

	file.close();

	return res;
}

}}
