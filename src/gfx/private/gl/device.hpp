#pragma once

#include <SDL2/SDL.h>

#include "../../device.hpp"

namespace kr {
namespace gfx {
namespace opengl {

class Device : public gfx::Device {
public:
	Device(const CreateInfo& info);
	virtual ~Device();

	virtual gfx::Pipeline* create_pipeline(const Pipeline::CreateInfo& info) override;
	virtual gfx::Buffer* create_buffer(const Buffer::CreateInfo& info) override;
	virtual gfx::Image* create_image(const Image::CreateInfo& info) override;

	virtual void submit(CommandBuffer* buffer) override;
	virtual void present() override;

private:
	void set_gl_attributes();
	void init_gl_context();

private:
	Window* p_window;
	SDL_GLContext m_context;
};

}}}
