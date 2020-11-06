#include <iostream>
#include <fstream>
#include <stdexcept>

#define STB_IMAGE_IMPLEMENTATION
#define STBI_NO_STDIO
#include <stb/stb_image.h>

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
	p_reader->open(path);
	std::vector<stbi_uc> data(p_reader->length());
	p_reader->read(data.data());
	p_reader->close();

	int width, height, channels;

	stbi_uc* pixels = stbi_load_from_memory(
		data.data(),
		data.size(),
		&width, &height,
		&channels,
		STBI_rgb_alpha
	);

	if (!pixels)
		throw std::runtime_error(path + ": failed to load the image");

	gfx::Image::Info info;
	{
		info.format     = gfx::Format::RGBA8UN;
		info.width      = width;
		info.height     = height;
		info.pixels     = pixels;
		info.mag_filter = kr::gfx::Filter::Nearest;
		info.min_filter = kr::gfx::Filter::Nearest;
		info.gen_mipmap = true;
	}
	gfx::Image* image = p_device->create_image(info);

	stbi_image_free(pixels);

	return image;
}

Model Loader::model(const std::string& path)
{
	return p_obj_loader->load(path);
}

}}
