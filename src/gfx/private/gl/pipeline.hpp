#pragma once

#include <vector>

#include "gfx/pipeline.hpp"

#include "opengl.h"

namespace kr {
namespace gfx {
namespace gl {

enum class Stage {
	Vertex,
	Fragment
};

class Pipeline : public gfx::Pipeline {
private:
	struct CCResult {
		std::string path;
		std::string reflection_path;
		Stage stage;
	};

public:
	Pipeline(const Info& info);
	~Pipeline();

private:
	CCResult cross_compile(Stage stage, const char* path);
	void load_cc_res(const CCResult& shader);
	void load_stage(const char* data, GLint size, Stage stage);
	void link_shader();
	GLenum get_gl_stage(Stage stage);

private:
	unsigned m_vertex_array;

	// Shaders.
	std::vector<GLuint> m_stages_id;
	GLuint m_program_id = -1;
};

}}}
