#include <cstdlib>
#include <iostream>

#include <json/single_include/nlohmann/json.hpp>

#include "core/filesys.hpp"

#include "gfx/shader_reader.hpp"

#include "pipeline.hpp"

namespace kr {
namespace gfx {
namespace gl {

Pipeline::Pipeline(const Info& info)
{
	CCResult vsres = cross_compile(Stage::Vertex, info.vs.source);
	CCResult fsres = cross_compile(Stage::Fragment, info.fs.source);

	load_cc_res(vsres);
	load_cc_res(fsres);
	link_shader();

	glGenVertexArrays(1, &m_vertex_array);
}

Pipeline::~Pipeline()
{
	// Check if this shader has been initialized.
	if (m_program_id != (unsigned)-1)
	{
		// Stop the shader.
		glUseProgram(0);

		// Delete individual stages.
		for (size_t i = 0; i < m_stages_id.size(); ++i) {
			if (m_stages_id[i] != (unsigned)-1) {
				glDetachShader(m_program_id, m_stages_id[i]);
				glDeleteShader(m_stages_id[i]);
			}
		}

		// Delete the program.
		glDeleteProgram(m_program_id);
	}

	glDeleteVertexArrays(1, &m_vertex_array);
}

// TODO: This whole thing is so ugly. I need to make my own cross compiler.
Pipeline::CCResult Pipeline::cross_compile(Stage stage, const char* path)
{
	CCResult res;
	std::string command;

	std::string outdir = Filesys::dirname(path) + "/.cache/";
	std::string basename = Filesys::basename(path);

	res.path = outdir + Filesys::remove_suffix(basename) + "_330";
	res.reflection_path = outdir + basename + ".json";

	command = "glslcc --lang=glsl --profile=330 ";
	switch (stage) {
		case Stage::Vertex:
			command += "--vert=";
			res.path += ".vert";
			break;
		case Stage::Fragment:
			command += "--frag=";
			res.path += ".frag";
			break;
	}

	command += path;

	command += " --reflect=";
	command += res.reflection_path;

	command += " --output=";
	command += res.path;

	std::cout << command << '\n';

	Filesys::mkdir(outdir);

	::system(command.c_str());

	res.path = Filesys::remove_suffix(res.path);
	switch (stage) {
		case Stage::Vertex:
			res.path += "_vs.vert";
			break;
		case Stage::Fragment:
			res.path += "_fs.frag";
			break;
	}
	res.stage = stage;

	return res;
}


void Pipeline::load_cc_res(const CCResult& shader)
{
	BasicShaderReader reader;
	std::cout << "Loading shader `" << shader.path << "'\n\n";
	reader.open(shader.path.c_str());
	char* source = new char[reader.length() + 1];
	reader.read(source);
	source[reader.length()] = '\0';
	load_stage(source, reader.length(), shader.stage);
	reader.close();
	delete [] source;
}

/* Shaders */

void Pipeline::load_stage(const char* data, GLint size, Stage stage)
{
	GLenum type   = get_gl_stage(stage);
	GLuint shader = glCreateShader(type);

	// Compiling shader.
	glShaderSource(shader, 1, &data, &size);
	glCompileShader(shader);

	// Getting compilation status.
	GLint status;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &status);

	// Compilation failed.
	if (status == GL_FALSE) {
		// Storing logs in a buffer.
		GLint length;
		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
		std::vector<char> buffer(length);
		glGetShaderInfoLog(shader, length, nullptr, buffer.data());

		// Deleting the shader.
		glDeleteShader(shader);

		// Printing logs.
		throw std::runtime_error(buffer.data());
	}

	// If compilation went well, add this shader to the pipeline.
	m_stages_id.push_back(shader);
}

void Pipeline::link_shader()
{
	// Creating shader.
	m_program_id = glCreateProgram();

	// Attaching shaders.
	for (GLuint stage : m_stages_id)
		glAttachShader(m_program_id, stage);

	// Linking and validating program.
	glLinkProgram(m_program_id);
	glValidateProgram(m_program_id);
}


GLenum Pipeline::get_gl_stage(Stage stage)
{
	switch (stage) {
		case Stage::Vertex:
			return GL_VERTEX_SHADER;
		case Stage::Fragment:
			return GL_FRAGMENT_SHADER;
	}

	return 0;
}

}}}
