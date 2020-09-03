#pragma once

namespace kr {
namespace gfx {

struct Shader {
	const char* source = nullptr;
};

class Pipeline {
public:
	struct Info {
		const char* name;
		Shader vs;
		Shader fs;
	};

	virtual ~Pipeline() {}
};

}}
