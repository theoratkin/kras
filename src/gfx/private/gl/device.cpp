#include <iostream>

#include "device.hpp"
#include "opengl.h"

#include "pipeline.hpp"
#include "buffer.hpp"
#include "image.hpp"

namespace kr {
namespace gfx {
namespace opengl {

Device::Device(const CreateInfo& info)
	: p_window(info.window)
{
	std::cout << "Using OpenGL renderer.\n\n";
	init_gl_context();
	glEnable(GL_DEPTH_TEST);
}

Device::~Device()
{
	SDL_GL_DeleteContext(m_context);
}

gfx::Pipeline* Device::create_pipeline(const Pipeline::CreateInfo& info)
{
	return new Pipeline(info);
}

gfx::Buffer* Device::create_buffer(const Buffer::CreateInfo& info)
{
	return new Buffer(info);
}

gfx::Image* Device::create_image(const Image::CreateInfo& info)
{
	return new Image(info);
}

void Device::clear_screen()
{
	glClearColor(
		0, 0, 0, 1
	);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Device::present()
{
	SDL_GL_SwapWindow(p_window->window());
}

void Device::set_gl_attributes()
{
	SDL_GL_SetAttribute(
		SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
}

void Device::init_gl_context()
{
	set_gl_attributes();

	m_context = SDL_GL_CreateContext(p_window->window());

	if (m_context == nullptr) {
		throw std::runtime_error("Couldn't create OpenGL context!\n");
	}

#ifndef __APPLE__
	glewExperimental = GL_TRUE;
	if (glewInit() != GLEW_OK) {
		throw std::runtime_error("Couldn't initialize GLEW!\n");
	}
	if (!GLEW_VERSION_2_1) {
		throw std::runtime_error("GLEW 2.1 required!\n");
	}
#endif
}

}}}
