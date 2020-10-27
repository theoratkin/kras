#pragma once

#include "vertex_input.hpp"

namespace kr {
namespace gfx {

struct Shader {
	const char* source = nullptr;
};

enum class IndexType { UInt16, UInt32 };

class Pipeline {
public:
	struct Info {
		const char* name;
		Shader vs;
		Shader fs;
		VertexInput input;
	};

	virtual ~Pipeline() {}
};

}}
