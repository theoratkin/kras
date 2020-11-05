#pragma once

#include <glslang/Public/ShaderLang.h>

#include "res/reader.hpp"

namespace kr {
namespace scc {

class CompilerSPIRV {
public:
	CompilerSPIRV(Reader* reader);

	std::vector<uint32_t> compile(const std::string& path);

private:
	EShLanguage get_stage(const std::string& stage) const;

	static bool glslang_initialized;
	Reader* p_reader;
};

}}
