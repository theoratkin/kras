#include <iostream>

#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <core/time.hpp>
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

		init_cube();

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
		kr::Time time;
		while (!p_event->is_close_requested()) {
			p_event->poll();
			time.update();

			p_cube->rotate(glm::vec3(0, 10, 0), time.delta());

			p_ship->update();
			p_cube->update();

			p_device->render();
		}
	}

private:
	void init_ship()
	{
		m_ship_model = p_loader->load_model("ship.obj");

		std::vector<glm::vec4> colors;
		for (const auto& material : m_ship_model.materials)
			colors.push_back(glm::make_vec4(material.diffuse));

		kr::node::Mesh::Info mesh;
		{
			mesh.model = m_ship_model;
			mesh.pipeline = p_ship_pipeline;
		}
		p_ship = new kr::node::Mesh("ship", p_renderer, p_loader, mesh);
		p_ship->set_position(glm::vec3(0, -1, 0));
		p_ship->rotate(glm::vec3(0, 180, 0));
		p_ship->uniform("Colors", colors.data());
	}

	void init_cube()
	{
		m_cube_model = p_loader->load_model("cube.obj");

		kr::res::Image res = p_loader->load_image("./sample/ship/box.png");
		kr::gfx::Image::Info image;
		{
			image.format     = res.format;
			image.width      = res.width;
			image.height     = res.height;
			image.pixels     = res.pixels;
			image.mag_filter = kr::gfx::Filter::Nearest;
			image.min_filter = kr::gfx::Filter::Nearest;
			image.gen_mipmap = true;
		}
		p_cube_texture = p_device->create_image(image);

		kr::node::Mesh::Info mesh;
		{
			mesh.model = m_cube_model;
			mesh.pipeline = p_cube_pipeline;
		}
		p_cube = new kr::node::Mesh("cube", p_renderer, p_loader, mesh);
		p_cube->set_position(glm::vec3(10, -1, 0));
		p_cube->rotate(glm::vec3(0, 0, 0));
		p_cube->uniform("texsampler", p_cube_texture);
	}

	void init_pipelines()
	{
		kr::gfx::Pipeline::Info info;
		{
			info.name = "Ship";
			info.vs.source = "ship.vert";
			info.fs.source = "ship.frag";
			info.reader = p_reader;
		}
		p_ship_pipeline = p_device->create_pipeline(info);

		{
			info.name = "Cube";
			info.vs.source = "cube.vert";
			info.fs.source = "cube.frag";
			info.reader = p_reader;
		}
		p_cube_pipeline = p_device->create_pipeline(info);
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

		p_reader = new kr::res::ProjectFileReader("./sample/ship");

		p_loader = new kr::res::Loader("./sample/ship");

		p_event = new kr::event::EventCollector();

		p_renderer = new kr::renderer::MeshRenderer(p_device);
	}

private:
	kr::gfx::Device* p_device;
	kr::gfx::Pipeline* p_ship_pipeline;
	kr::gfx::Pipeline* p_cube_pipeline;
	kr::res::Model m_cube_model;
	kr::gfx::Image* p_cube_texture;
	kr::res::Model m_ship_model;
	kr::event::EventCollector* p_event;
	kr::res::ProjectFileReader* p_reader;
	kr::res::Loader* p_loader;

	kr::renderer::MeshRenderer* p_renderer;
	kr::node::Mesh* p_ship;
	kr::node::Mesh* p_cube;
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

