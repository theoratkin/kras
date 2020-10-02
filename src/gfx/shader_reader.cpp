#include "shader_reader.hpp"
#include "core/filesys.hpp"

namespace kr {
namespace gfx {

bool BasicShaderReader::exists(const char* path) const
{
	return Filesys::file_exists(path);
}

void BasicShaderReader::open(const char* path)
{
	m_file.open(path, std::ios_base::binary | std::ios_base::ate);
	m_length = m_file.tellg();
}

void BasicShaderReader::read(char* data)
{
	m_file.seekg(0, m_file.beg);
	m_file.read(data, m_length);
}

size_t BasicShaderReader::length() const
{
	return m_length;
}

void BasicShaderReader::close()
{
	m_file.close();
	m_length = 0;
}

}}
