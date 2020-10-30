#include <iostream>
#include "mesh.hpp"

namespace kr {
namespace node {

Mesh::Mesh(const std::string& name, renderer::MeshRenderer* renderer, res::Loader* loader)
	: Node(name), p_renderer(renderer), p_loader(loader)
{
	p_device = renderer->device();
	p_input = new gfx::Input();
	p_device->add_input(p_input);
}

Mesh::~Mesh()
{
	delete p_input;
}

void Mesh::set_model(const std::string& path)
{
	m_model = p_loader->load_model(path);
}

void Mesh::set_model(res::OBJModel model)
{
	m_model = model;
}

void Mesh::set_pipeline(gfx::Pipeline* pipeline)
{
	p_pipeline = pipeline;
}

void Mesh::refresh()
{
	auto res = p_renderer->add_model(p_pipeline, m_model);
	p_input->pipeline = p_pipeline;
	p_input->indices = res.indices;
	p_input->vertices = res.vertices;
	
	auto ubos = p_pipeline->get_vs_reflection().uniform;
	auto fs_ubos = p_pipeline->get_fs_reflection().uniform;
	ubos.insert(ubos.end(), fs_ubos.begin(), fs_ubos.end());

	for (const auto& ubo : ubos) {
		size_t size = 0;
		for (const auto& member : ubo.members) {
			size += member.size;
		}

		kr::gfx::Buffer::Info info;
		{
			info.usage = kr::gfx::BufferUsage::Uniform;
			info.size = size;
		}

		gfx::Buffer* buffer = p_device->create_buffer(info);
		m_ubos.push_back(buffer);
		p_input->descriptors.push_back(gfx::Descriptor(buffer));
	}
}

void Mesh::uniform(int index, void* data)
{
	m_ubos[index]->write(data);
}

}}
