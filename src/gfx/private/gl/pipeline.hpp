#pragma once

#include "gfx/pipeline.hpp"

namespace kr {
namespace gfx {
namespace gl {

class Pipeline : public gfx::Pipeline {
public:
	Pipeline(const Info& info);
	~Pipeline();
};

}}}
