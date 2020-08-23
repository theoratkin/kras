#pragma once

#include <string>
#include <vector>

#include "shader_reader.hpp"

namespace kr {
namespace gfx {

enum ShaderStage {
	Vert,
	TesC,
	TesE,
	Geom,
	Frag,
	Comp
};

struct Shader {
	std::string path;
	std::string entry;
	ShaderReader* reader = nullptr;
	ShaderStage stage;

	Shader() {}

	Shader(
		const std::string& path,
		const std::string& entry,
		ShaderReader* reader,
		ShaderStage stage
	) :
		path(path),
		entry(entry),
		reader(reader),
		stage(stage)
	{}

	Shader(
		const std::string& path,
		ShaderStage stage
	) :
		path(path),
		stage(stage)
	{}
};

}}
