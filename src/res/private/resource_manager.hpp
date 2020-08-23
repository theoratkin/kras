#pragma once

#include <string>
#include "resource.hpp"

namespace kr {
namespace res {

class ResourceManager {
public:
	struct CreateInfo {
		std::string project_path;
	};

	ResourceManager(const CreateInfo& info);

	bool exists(std::string path);

	Resource load(std::string path);

private:
	std::string resolve(std::string path);

private:
	std::string m_project_path;
};

}}
