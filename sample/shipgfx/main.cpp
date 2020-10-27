#include <iostream>

#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <gfx/gfx.hpp>
#include <res/res.hpp>
#include <event/event_collector.hpp>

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

			// Vertex input.
			pipeline.input.bindings = {
				kr::gfx::VertexInput::BindingDesc(0, sizeof(kr::res::OBJVertex), kr::gfx::VertexInput::Rate::Vertex)
			};
			// Attributes.
			pipeline.input.attributes = {
				kr::gfx::VertexInput::AttrDesc(0, 0, kr::gfx::Format::RGB32SF, offsetof(kr::res::OBJVertex, pos)),
				kr::gfx::VertexInput::AttrDesc(0, 1, kr::gfx::Format::RGB32SF, offsetof(kr::res::OBJVertex, normal)),
				kr::gfx::VertexInput::AttrDesc(0, 2, kr::gfx::Format::R32SF, offsetof(kr::res::OBJVertex, material))
			};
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

		kr::gfx::Buffer::Info buffer;

		// Index buffer.
		{
			buffer.usage = kr::gfx::BufferUsage::Index;
			buffer.size = m_model.indices_sizeb();
			buffer.data = m_model.indices.data();
		}
		p_indices = p_device->create_buffer(buffer);

		// Vertex buffer.
		{
			buffer.usage = kr::gfx::BufferUsage::Vertex;
			buffer.size = m_model.vertices_sizeb();
			buffer.data = m_model.vertices.data();
		}
		p_vertices = p_device->create_buffer(buffer);

		// Transform.
		{
			buffer.usage = kr::gfx::BufferUsage::Uniform;
			buffer.size = sizeof(glm::mat4);
		}
		p_transform = p_device->create_buffer(buffer);

		// Colors.
		{
			buffer.usage = kr::gfx::BufferUsage::Uniform;
			buffer.size = m_colors.size() * sizeof(m_colors[0]);
		}
		p_colors = p_device->create_buffer(buffer);

		// Input.
		m_input.indices = p_indices;
		m_input.vertices = p_vertices;
		m_input.descriptors = {
			kr::gfx::Descriptor(p_transform),
			kr::gfx::Descriptor(p_colors)
		};
		m_input.pipeline = p_pipeline;
		p_device->add_input(m_input);

		p_event = new kr::event::EventCollector();
	}

	void run()
	{
		while (!p_event->is_close_requested()) {
			p_event->poll();

			glm::mat4 model = transform_matrix();
			glm::mat4 view = view_matrix();
			glm::mat4 proj = projection_matrix();
			glm::mat4 mvp = proj * view * model;
			p_transform->write(&mvp);
			p_colors->write(m_colors.data());

			p_device->render();
		}
	}

private:
	glm::mat4 transform_matrix() const
	{
		glm::mat4 transform(1);
		transform = glm::translate(transform, glm::vec3(0, -1, 0));
		transform = glm::rotate(transform, glm::radians(0.0f), glm::vec3(1, 0, 0));
		transform = glm::rotate(transform, glm::radians(180.0f), glm::vec3(0, 1, 0));
		transform = glm::rotate(transform, glm::radians(0.0f), glm::vec3(0, 0, 1));
		transform = glm::scale(transform, glm::vec3(1, 1, 1));
		return transform;
	}

	glm::mat4 view_matrix() const
	{
		glm::mat4 view(1);
		view = glm::rotate(view, glm::radians(0.0f), glm::vec3(1, 0, 0));
		view = glm::rotate(view, glm::radians(0.0f), glm::vec3(0, 1, 0));
		view = glm::rotate(view, glm::radians(0.0f), glm::vec3(0, 0, 1));
		// Negate X and Y but leave Z as-is.
		glm::vec3 t = glm::vec3(0, 0, -10);
		view = glm::translate(view, t);
		return view;
	}

	glm::mat4 projection_matrix()
	{
		return glm::perspective(
			glm::radians(90.0f), 16.0f/9.0f, 0.1f, 100.0f
		);
	}

private:
	kr::gfx::Device* p_device;
	kr::gfx::Pipeline* p_pipeline;
	kr::res::OBJModel m_model;
	kr::gfx::Buffer* p_indices;
	kr::gfx::Buffer* p_vertices;
	kr::gfx::Buffer* p_transform;
	kr::gfx::Buffer* p_colors;
	std::vector<glm::vec4> m_colors;
	kr::gfx::Input m_input;
	kr::event::EventCollector* p_event;
	kr::res::Loader* p_loader;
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

