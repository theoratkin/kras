#pragma once

#include "window.hpp"

#include "pipeline.hpp"
#include "buffer.hpp"
#include "image.hpp"
#include "command_buffer.hpp"

namespace kr {
namespace gfx {

class Device {
public:
	struct CreateInfo {
		Window* window;
	};

	virtual ~Device() {}

	virtual Pipeline* create_pipeline(const Pipeline::CreateInfo& info) = 0;
	virtual Buffer* create_buffer(const Buffer::CreateInfo& info) = 0;
	virtual Image* create_image(const Image::CreateInfo& info) = 0;
	virtual CommandBuffer* create_command_buffer() = 0;

	virtual void submit(CommandBuffer* buffer) = 0;
	virtual void present() = 0;
};

}}
