#pragma once

#include <SPIRV-Cross/spirv_glsl.hpp>

#include "shader_reader.hpp"

#include "gfx/format.hpp"

namespace kr {
namespace scc {

struct Type {
	int size;
	const char* name;
	gfx::Format format;
};

struct Resource {
	std::string name;
	int id;
	Type type;
	int location = -1;
	int set = -1;
	int binding = -1;
	int attachment = -1;
	int count = -1;
	bool readonly = false;
	bool writeonly = false;
	std::vector<Resource> members;
};

struct Reflection {
	std::vector<Resource> input;
	std::vector<Resource> uniform;
};

class CompilerGLSL {
public:
	typedef spirv_cross::CompilerGLSL::Options Options;

	CompilerGLSL(std::vector<uint32_t> spirv);
	~CompilerGLSL();

	Reflection reflect();
	std::string compile(const Options& options);

private:
	Type get_type(const spirv_cross::SPIRType& type);
	void reflect_resource(const spirv_cross::SmallVector<spirv_cross::Resource>& ress, std::vector<Resource>& reflection);

	ShaderReader* p_reader;
	std::vector<uint32_t> m_spirv;
	spirv_cross::CompilerGLSL* p_glsl;
};

}}
