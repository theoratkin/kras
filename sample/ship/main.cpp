#include <iostream>

#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <gfx/gfx.hpp>
#include <res/res.hpp>
#include <event/event_collector.hpp>
#include <node/node.hpp>
#include <node/mesh.hpp>
#include <node/camera.hpp>
#include <renderer/mesh.hpp>

class App {
public:
	App() {}

	void init()
	{
		init_context();

		init_pipelines();

		init_ship();

		p_camera = new kr::node::Camera("camera");
		p_camera->set_aspect(1.6f);
		p_camera->set_fov(90);
		p_camera->set_near(0.1f);
		p_camera->set_far(100.0f);
		p_camera->set_position(glm::vec3(0, 0, -10));
		p_camera->recalculate_projection_matrix();

		p_renderer->set_camera(p_camera);
	}

	void run()
	{
		while (!p_event->is_close_requested()) {
			p_event->poll();

			p_ship->uniform(m_colors_location, m_colors.data());
			p_ship->update();

			p_device->render();
		}
	}

private:
	void init_ship()
	{
		m_ship_model = p_loader->load_model("ship.obj");

		for (const auto& material : m_ship_model.materials)
			m_colors.push_back(glm::make_vec4(material.diffuse));

		m_colors_location = p_ship_pipeline->get_uniform_location("Colors");

		kr::node::Mesh::Info mesh;
		{
			mesh.model = m_ship_model;
			mesh.pipeline = p_ship_pipeline;
		}
		p_ship = new kr::node::Mesh("ship", p_renderer, p_loader, mesh);
		p_ship->set_position(glm::vec3(0, -1, 0));
		p_ship->rotate(glm::vec3(0, 180, 0));
	}

	void init_pipelines()
	{
		kr::gfx::Pipeline::Info info;
		{
			info.name = "Ship";
			info.vs.source = "./sample/ship/shader.vert";
			info.fs.source = "./sample/ship/shader.frag";
		}
		p_ship_pipeline = p_device->create_pipeline(info);
	}

	void init_context()
	{
		kr::gfx::Device::Info device;
		{
			device.driver = kr::gfx::Driver::OpenGL;
			device.window.title = "Ship";
			device.window.w = 1280;
			device.window.h = 768;
			device.window.x = 0;
			device.window.y = 0;
			device.window.resizable = true;
		}
		p_device = kr::gfx::create_device(device);

		p_loader = new kr::res::Loader("./sample/ship");

		p_event = new kr::event::EventCollector();

		p_renderer = new kr::renderer::MeshRenderer(p_device);
	}

private:
	kr::gfx::Device* p_device;
	kr::gfx::Pipeline* p_ship_pipeline;
	kr::res::OBJModel m_ship_model;
	std::vector<glm::vec4> m_colors;
	kr::event::EventCollector* p_event;
	kr::res::Loader* p_loader;
	int m_colors_location;

	kr::renderer::MeshRenderer* p_renderer;
	kr::node::Mesh* p_ship;
	kr::node::Camera* p_camera;
};

int main(int argc, const char** argv)
{
	App app;

	try {
		app.init();
		app.run();
	}
	catch (const std::exception& e) {
		std::cerr << e.what() << std::endl;
		return EXIT_FAILURE;
	}


	return EXIT_SUCCESS;
}

