#pragma once

#include "device.hpp"
#include "window.hpp"

namespace kr {
namespace gfx {

enum class DriverType {
	Vulkan,
	OpenGL
};

class DriverSelector {
public:
	DriverSelector(DriverType type);

	void set_driver(DriverType type);

	Window* create_window(const Window::CreateInfo& info) const;
	Device* create_device(const Device::CreateInfo& info) const;

private:
	DriverType m_type;
};

}}
