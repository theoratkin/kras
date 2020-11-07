#include <iostream>
#include <fstream>
#include <stdexcept>

#define STB_IMAGE_IMPLEMENTATION
#define STBI_NO_STDIO
#include <stb/stb_image.h>

#include <lua.hpp>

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
	if (m_images.count(path))
		return m_images[path];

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

	m_images[path] = image;

	return image;
}

Model Loader::model(const std::string& path)
{
	return p_obj_loader->load(path);
}

gfx::Pipeline* Loader::pipeline(const std::string& path)
{
	if (m_pipelines.count(path))
		return m_pipelines[path];

	p_reader->open(path);
	std::vector<char> data(p_reader->length());
	p_reader->read(data.data());
	p_reader->close();

	lua_State* L = luaL_newstate();
	if (!L) {
		throw std::runtime_error("Couldn't create Lua state");
	}

	int error = luaL_loadbuffer(L, data.data(), data.size(), path.c_str()) || lua_pcall(L, 0, 0, 0);
	if (error) {
		auto except = std::runtime_error(lua_tostring(L, -1));
		lua_pop(L, 1); // Pop error message from the stack
		throw except;
	}

	gfx::Pipeline::Info info;

	lua_getglobal(L, "name");
	info.name = lua_tostring(L, -1);
	if (!info.name)
		throw std::runtime_error(path + ": pipeline name should be a string");

	lua_getglobal(L, "vs");
	std::string vspath = path + "@vs";
	info.vs.path = vspath.c_str();
	info.vs.source = lua_tostring(L, -1);
	if (!info.vs.source)
		throw std::runtime_error(path + ": vertex source should be a string");

	lua_getglobal(L, "fs");
	std::string fspath = path + "@fs";
	info.fs.path = fspath.c_str();
	info.fs.source = lua_tostring(L, -1);
	if (!info.fs.source)
		throw std::runtime_error(path + ": fragment source should be a string");

	info.reader = p_reader;

	gfx::Pipeline* pipeline = p_device->create_pipeline(info);

	lua_close(L);

	m_pipelines[path] = pipeline;

	return pipeline;
}

}}
