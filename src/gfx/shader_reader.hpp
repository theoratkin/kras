#pragma once

#include <string>
#include <fstream>

namespace kr {
namespace gfx {

// A class that reads shader's source.
class ShaderReader {
public:
	virtual ~ShaderReader() {}

	virtual bool exists(const char* path) const = 0;
	virtual void open(const char* path) = 0;
	virtual void read(char* data) = 0;
	virtual unsigned length() const = 0;
	virtual void close() = 0;
};

// Basic implementation of ShaderReader.
class BasicShaderReader : public ShaderReader {
public:
	~BasicShaderReader() {}

	virtual bool exists(const char* path) const override;
	virtual void open(const char* path) override;
	virtual void read(char* data) override;
	virtual unsigned length() const override;
	virtual void close() override;

private:
	std::ifstream m_file;
	char* m_content = nullptr;
	int m_length = 0;
};

}}
