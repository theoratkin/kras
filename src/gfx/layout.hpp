#pragma once

#include <vector>
#include "shader.hpp"

namespace kr {
namespace gfx {

enum DescriptorType {
    CombinedImageSampler,
    UniformBuffer
};

struct Layout {

	struct Binding {
		uint32_t binding;
		uint32_t count;
		DescriptorType type;
		ShaderStage stage;

		Binding() {}
		Binding(
			uint32_t binding,
			uint32_t count,
			DescriptorType type,
			ShaderStage stage
		) :
			binding(binding),
			count(count),
			type(type),
			stage(stage)
		{}
	};

	struct CreateInfo {
		std::vector<Binding> bindings;
	};

	Layout(const CreateInfo& info)
		: m_bindings(info.bindings) {}

	const std::vector<Binding>& bindings() const
	{ return m_bindings; }

private:
	std::vector<Binding> m_bindings;
};

}}
