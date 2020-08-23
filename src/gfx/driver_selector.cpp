#include <iostream>
#include <stdexcept>

#include "private/gl/window.hpp"
#include "private/gl/device.hpp"

#include "driver_selector.hpp"

namespace kr {
namespace gfx {

DriverSelector::DriverSelector(DriverType type)
	: m_type(type)
{
}

void DriverSelector::set_driver(DriverType type)
{
	m_type = type;
}

Window* DriverSelector::create_window(const Window::CreateInfo& info) const
{
	switch (m_type) {
		case DriverType::OpenGL:
			return new opengl::Window(info);
		case DriverType::Vulkan:
			return nullptr;
	}

	throw std::runtime_error("Unknown backend selected.");
}

Device* DriverSelector::create_device(const Device::CreateInfo& info) const
{
	switch (m_type) {
		case DriverType::OpenGL:
			return new opengl::Device(info);
		case DriverType::Vulkan:
			return nullptr;
	}

	throw std::runtime_error("Unknown backend selected.");
}

}}
