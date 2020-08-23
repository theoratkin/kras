#include <fstream>
#include <stdexcept>
#include <iostream>

#include "resource_manager.hpp"
#include "core/filesys.hpp"

namespace kr {
namespace res {

ResourceManager::ResourceManager(const CreateInfo& info) :
	m_project_path(info.project_path)
{
}

bool ResourceManager::exists(std::string path)
{
	return Filesys::file_exists(resolve(path));
}

std::string ResourceManager::resolve(std::string path)
{
	static const std::string prefix = "res://";
	if (!path.compare(0, prefix.size(), prefix))
		path = path.substr(prefix.size());

	return m_project_path + "/" + path;
}

Resource ResourceManager::load(std::string path)
{
	path = resolve(path);
	std::ifstream file(path, std::ios::in | std::ios::ate);
	if (!file.is_open())
		throw std::runtime_error("Failed to load resource: " + path);

	size_t size = file.tellg();
	Resource res(size);

	file.seekg(0);
	file.read(res.m_data.data(), size);

	file.close();

	return res;
}

}}
