#pragma once

#include <vector>

#include "shader.hpp"
#include "buffer.hpp"
#include "image.hpp"
#include "vertex_input.hpp"
#include "layout.hpp"
#include "descriptor.hpp"

namespace kr {
namespace gfx {

enum class IndexType { UInt16, UInt32 };

class Pipeline {
public:
	struct CreateInfo {
		std::vector<Shader> shaders;
		VertexInput vertex_input;
		std::vector<Layout*> layouts;
	};

	virtual ~Pipeline() {}

	// TODO: Move it to command buffer.
	virtual void bind() = 0;
	virtual void bind_index_buffer(Buffer* buffer, IndexType index_type) = 0;
	virtual void bind_vertex_buffers(uint32_t first_binding, uint32_t binding_count, Buffer* buffer) = 0;
	virtual void bind_descriptor_sets(uint32_t first_set, uint32_t count, DescriptorSet* sets) = 0;
	virtual void draw(size_t vertices_count) = 0;
};

}}
