#pragma once

#include "opengl.h"

#include "../../pipeline.hpp"

namespace kr {
namespace gfx {
namespace opengl {

class Pipeline : public gfx::Pipeline {
public:
	Pipeline(const CreateInfo& info);
	virtual ~Pipeline();

	virtual void bind() override;
	virtual void bind_index_buffer(gfx::Buffer* buffer, IndexType index_type) override;
	virtual void bind_vertex_buffers(uint32_t first_binding, uint32_t binding_count, gfx::Buffer* buffer) override;
	virtual void bind_descriptor_sets(uint32_t first_set, uint32_t count, gfx::DescriptorSet* sets) override;
	virtual void draw(size_t vertices_count) override;

private:
	GLenum get_gl_stage(ShaderStage stage);

protected:
	void load_stages(const Shader shaders[], size_t count);
	void load_stage(const char* data, GLint size, ShaderStage stage);
	void link_shader();
	void bind_uniform_blocks();

protected:
	unsigned m_vertex_array;
	GLenum m_index_type;

	CreateInfo m_info;

	// Shaders.
	std::vector<GLuint> m_stages_id;
	GLuint m_program_id = -1;
};

}}}
