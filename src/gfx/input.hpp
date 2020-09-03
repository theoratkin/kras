#pragma once

#include <vector>

#include "buffer.hpp"
#include "image.hpp"

namespace kr {
namespace gfx {

struct Descriptor {
	Buffer* buffer = nullptr;
	Image* image = nullptr;
	bool is_buffer;
	bool is_image;

	Descriptor(Buffer* buffer)
		: buffer(buffer), is_buffer(true), is_image(false) {}
	Descriptor(Image* image)
		: image(image), is_buffer(false), is_image(true) {}
};

struct Input {
	Pipeline* pipeline;
	Buffer* indices;
	Buffer* vertices;
	std::vector<Descriptor> descriptors;
};

}}
