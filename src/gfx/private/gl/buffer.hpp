#pragma once

#include "opengl.h"
#include "../../buffer.hpp"

namespace kr {
namespace gfx {
namespace opengl {

// Manages a buffer or multiple identical buffers.
class Buffer : public gfx::Buffer {
public:
	Buffer(const CreateInfo& info);
	virtual ~Buffer();

	virtual void write(
		void* data,
		uint32_t size,
		uint32_t offset
	) override;

	unsigned id() const noexcept { return m_buffer; }
	
private:
	unsigned m_buffer;
	GLenum m_target;
};

}}}
