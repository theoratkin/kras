#pragma once

#include "vertex_input.hpp"
#include "res/reader.hpp"
#include "scc/compiler_glsl.hpp"

namespace kr {
namespace gfx {

enum class IndexType { UInt16, UInt32 };

struct Shader {
	const char* source = nullptr;
};

class Pipeline {
public:
	struct Info {
		const char* name;
		Shader vs;
		Shader fs;
		VertexInput input;
		res::Reader* reader;
	};

	virtual ~Pipeline() {}

	virtual scc::Reflection get_vs_reflection() = 0;
	virtual scc::Reflection get_fs_reflection() = 0;

	virtual int get_uniform_location(const std::string& name) = 0;
};

}}
