#pragma once

#include <glslang/Public/ShaderLang.h>

#include "shader_reader.hpp"

namespace kr {
namespace scc {

class CompilerSPIRV {
public:
	CompilerSPIRV(ShaderReader* reader);

	std::vector<uint32_t> compile(const std::string& path);

private:
	EShLanguage get_stage(const std::string& stage) const;

	static bool glslang_initialized;
	ShaderReader* p_reader;
};

}}
