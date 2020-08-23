#pragma once

#include "window.hpp"

#include "pipeline.hpp"
#include "buffer.hpp"
#include "image.hpp"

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

	virtual void clear_screen() = 0;
	virtual void present() = 0;
};

}}
