#pragma once

#include <vector>
#include <streambuf>

namespace kr {
namespace res {

class ResourceManager;

class ResourceStreamBuf : public std::basic_streambuf<char, std::char_traits<char>> {
public:
    ResourceStreamBuf(std::vector<char>& vec)
	{
        setg(vec.data(), vec.data(), vec.data() + vec.size());
    }
};

struct Resource {
	Resource() {}
	Resource(size_t size) : m_data(size) {}

	std::vector<char>& data() { return m_data; }
	const uint64_t size() { return m_data.size(); }
	ResourceStreamBuf streambuf() { return ResourceStreamBuf(m_data); }

private:
	friend ResourceManager;
	std::vector<char> m_data;
};

}}
