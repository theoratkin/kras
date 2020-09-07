#include <cstdlib>
#include <iostream>

#include "pipeline.hpp"

#include "core/filesys.hpp"

#include <json/single_include/nlohmann/json.hpp>

namespace kr {
namespace gfx {
namespace gl {

Pipeline::Pipeline(const Info& info)
{
	CCResult vsres = cross_compile(Stage::Vertex, info.vs.source);
	CCResult fsres = cross_compile(Stage::Fragment, info.fs.source);
}

Pipeline::~Pipeline()
{
}

Pipeline::CCResult Pipeline::cross_compile(Stage stage, const char* path)
{
	CCResult res;
	std::string command;

	std::string outdir = Filesys::dirname(path) + "/.cache/";
	std::string basename = Filesys::basename(path);

	res.shader_path = outdir + Filesys::remove_suffix(basename) + "_330";
	res.reflection_path = outdir + basename + ".json";

	command = "glslcc --lang=glsl --profile=330 ";
	switch (stage) {
		case Stage::Vertex:
			command += "--vert=";
			res.shader_path += ".vert";
			break;
		case Stage::Fragment:
			command += "--frag=";
			res.shader_path += ".frag";
			break;
	}

	command += path;

	command += " --reflect=";
	command += res.reflection_path;

	command += " --output=";
	command += res.shader_path;

	std::cout << command << '\n';

	Filesys::mkdir(outdir);

	::system(command.c_str());

	return res;
}

}}}
