#include <iostream>

#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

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
		// Device.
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

		// Pipeline.
		kr::gfx::Pipeline::Info pipeline;
		{
			pipeline.name = "Ship";
			pipeline.vs.source = "./sample/shipgfx/shader.vert";
			pipeline.fs.source = "./sample/shipgfx/shader.frag";
		}
		p_pipeline = p_device->create_pipeline(pipeline);

		// Model.
		p_loader = new kr::res::Loader("./sample/shipgfx");
		m_model = p_loader->load_model("ship.obj");

		for (const auto& material : m_model.materials) {
			m_colors.push_back({
				material.diffuse[0],
				material.diffuse[1],
				material.diffuse[2],
				1.0f
			});
		}

		p_event = new kr::event::EventCollector();

		p_renderer = new kr::renderer::MeshRenderer(p_device);

		p_ship = new kr::node::Mesh("ship", p_renderer, p_loader);
		p_ship->set_position(glm::vec3(0, -1, 0));
		p_ship->rotate(glm::vec3(0, 180, 0));
		p_ship->set_model(m_model);
		p_ship->set_pipeline(p_pipeline);
		p_ship->refresh();

		p_camera = new kr::node::Camera("camera");
		p_camera->set_aspect(1.6f);
		p_camera->set_fov(90);
		p_camera->set_near(0.1f);
		p_camera->set_far(100.0f);
		p_camera->set_position(glm::vec3(0, 0, -10));
		p_camera->recalculate_projection_matrix();
	}

	void run()
	{
		while (!p_event->is_close_requested()) {
			p_event->poll();

			glm::mat4 model = p_ship->transform_matrix();
			glm::mat4 view = p_camera->view_matrix();
			glm::mat4 proj = p_camera->projection_matrix();
			glm::mat4 mvp = proj * view * model;
			p_ship->uniform(0, &mvp);
			p_ship->uniform(1, m_colors.data());

			p_device->render();
		}
	}

private:
	kr::gfx::Device* p_device;
	kr::gfx::Pipeline* p_pipeline;
	kr::res::OBJModel m_model;
	std::vector<glm::vec4> m_colors;
	kr::gfx::Input m_input;
	kr::event::EventCollector* p_event;
	kr::res::Loader* p_loader;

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

