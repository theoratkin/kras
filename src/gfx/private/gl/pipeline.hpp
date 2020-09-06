#pragma once

#include "gfx/pipeline.hpp"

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
		std::string shader_path;
		std::string reflection_path;
	};

public:
	Pipeline(const Info& info);
	~Pipeline();

private:
	CCResult cross_compile(Stage stage, const char* path);
};

}}}
