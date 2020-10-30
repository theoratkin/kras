#pragma once

#include "node.hpp"
#include "gfx/device.hpp"
#include "renderer/mesh.hpp"
#include "res/res.hpp"

namespace kr {
namespace node {

class Mesh : public Node {
public:
	Mesh(const std::string& name, renderer::MeshRenderer* renderer, res::Loader* loader);
	~Mesh();

	virtual void update() override;

	void set_model(const std::string& path);
	void set_model(res::OBJModel model);
	void set_pipeline(gfx::Pipeline* pipeline);
	void refresh();

	void uniform(int index, void* data, size_t size = 0, size_t offset = 0);

private:
	gfx::Input* p_input;
	gfx::Device* p_device;
	gfx::Pipeline* p_pipeline;
	renderer::MeshRenderer* p_renderer;
	res::Loader* p_loader;
	res::OBJModel m_model;

	std::vector<gfx::Buffer*> m_ubos;

	int m_transform_ubo_id = -1;
	int m_camera_ubo_id = -1;
	int m_mvp_offset = -1;
	int m_model_offset = -1;
	int m_view_offset = -1;
	int m_proj_offset = -1;
};

}}
