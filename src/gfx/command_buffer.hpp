#pragma once

#include "pipeline.hpp"
#include "buffer.hpp"
#include "descriptor.hpp"

namespace kr {
namespace gfx {

class CommandBuffer {
public:
	~CommandBuffer() {}

	virtual void begin() = 0;
	virtual void end() = 0;

	virtual void begin_render_pass() = 0;
	virtual void end_render_pass() = 0;

	virtual void bind_pipeline(Pipeline* pipeline) = 0;

	virtual void bind_index_buffer(Buffer* buffer) = 0;
	virtual void bind_vertex_buffer(Buffer* buffer) = 0;
	virtual void bind_descriptor_set(DescriptorSet* buffer) = 0;

	virtual void draw_indexed(size_t count) = 0;
};

}}
