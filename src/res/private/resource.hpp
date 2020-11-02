#pragma once

#include <vector>
#include <streambuf>

namespace kr {
namespace res {

class ResourceManager;

struct Resource {
	struct StreamBuf : public std::basic_streambuf<char, std::char_traits<char>> {
		StreamBuf(std::vector<char>& vec)
		{
			setg(vec.data(), vec.data(), vec.data() + vec.size());
		}
	};

	Resource() {}
	Resource(size_t size) : m_data(size) {}

	std::vector<char>& data() { return m_data; }
	const uint64_t size() { return m_data.size(); }
	StreamBuf streambuf() { return StreamBuf(m_data); }

private:
	friend ResourceManager;
	std::vector<char> m_data;
};

}}
