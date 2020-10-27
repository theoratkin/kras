#pragma once

#include <string>
#include <fstream>

namespace kr {
namespace scc {

// A class that reads shader's source.
class ShaderReader {
public:
	virtual ~ShaderReader() {}

	virtual bool exists(const char* path) const = 0;
	virtual void open(const char* path) = 0;
	virtual void read(char* data) = 0;
	virtual size_t length() const = 0;
	virtual void close() = 0;
};

// Basic implementation of ShaderReader.
class BasicShaderReader : public ShaderReader {
public:
	~BasicShaderReader() {}

	virtual bool exists(const char* path) const override;
	virtual void open(const char* path) override;
	virtual void read(char* data) override;
	virtual size_t length() const override;
	virtual void close() override;

private:
	std::ifstream m_file;
	char* m_content = nullptr;
	size_t m_length = 0;
};

}}
