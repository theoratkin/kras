#include <iostream>

#include <gfx/gfx.hpp>
#include <res/res.hpp>

#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

using namespace kr::gfx;
using namespace kr::res;

struct UniformBufferObject {
	glm::mat4 transform;
};

class App {
public:
	App() {}

	void init()
	{
		DriverSelector sel(DriverType::OpenGL);

		// Window
		Window::CreateInfo window;
		{
			window.title = "Ship";
			window.w = 1280;
			window.h = 800;
			window.x = SDL_WINDOWPOS_CENTERED;
			window.y = SDL_WINDOWPOS_CENTERED;
			window.flags = SDL_WINDOW_RESIZABLE;
		}
		p_window = sel.create_window(window);

		// Device
		Device::CreateInfo device;
		{
			device.window = p_window;
		}
		p_device = sel.create_device(device);

		// Pipeline
		Pipeline::CreateInfo pipeline;

		auto reader = new BasicShaderReader();
		Shader vert;
		{
			vert.path = "sample/shipgfx/shader.vert";
			vert.stage = ShaderStage::Vert;
			vert.entry = "main";
			vert.reader = reader;
		}
		Shader frag;
		{
			frag.path = "sample/shipgfx/shader.frag";
			frag.stage = ShaderStage::Frag;
			frag.entry = "main";
			frag.reader = reader;
		}
		pipeline.shaders = { vert, frag };

		pipeline.vertex_input.bindings = {
			VertexInput::BindingDesc(0, sizeof(OBJVertex), VertexInput::Rate::Vertex)
		};

		pipeline.vertex_input.attributes = {
			VertexInput::AttrDesc(0, 0, Format::RGB32SF, offsetof(OBJVertex, pos)),
			VertexInput::AttrDesc(0, 1, Format::RGB32SF, offsetof(OBJVertex, normal)),
			VertexInput::AttrDesc(0, 2, Format::R32SF, offsetof(OBJVertex, material))
		};

		Layout::CreateInfo layout;
		layout.bindings = {
			Layout::Binding(0, 1, DescriptorType::UniformBuffer, ShaderStage::Vert),
			Layout::Binding(1, 1, DescriptorType::UniformBuffer, ShaderStage::Frag)
		};
		pipeline.layouts.push_back(new Layout(layout));

		p_pipeline = p_device->create_pipeline(pipeline);

		// Model
		p_loader = new Loader("sample/shipgfx");
		m_model = p_loader->load_model("ship.obj");

		for (const auto& material : m_model.materials) {
			m_colors.push_back({
				material.diffuse[0],
				material.diffuse[1],
				material.diffuse[2],
				1.0f
			});
		}

		// Index buffer
		Buffer::CreateInfo buffer;
		{
			buffer.usage = BufferUsage::IndexBuffer;
			buffer.size = m_model.indices.size() * sizeof(m_model.indices[0]);
			buffer.data = m_model.indices.data();
		}
		p_index_buffer = p_device->create_buffer(buffer);

		// Vertex buffer
		{
			buffer.usage = BufferUsage::VertexBuffer;
			buffer.size = m_model.vertices.size() * sizeof(m_model.vertices[0]);
			buffer.data = m_model.vertices.data();
		}
		p_vertex_buffer = p_device->create_buffer(buffer);

		// Transform uniform buffer.
		{
			buffer.usage = BufferUsage::UniformBuffer;
			buffer.size = sizeof(UniformBufferObject);
		}
		p_transform = p_device->create_buffer(buffer);

		// Colors uniform buffer.
		{
			buffer.usage = BufferUsage::UniformBuffer;
			buffer.size = sizeof(m_colors[0]) * m_colors.size();
		}
		p_colors = p_device->create_buffer(buffer);

		// Descriptor writes.
		DescriptorSet set;
		set.descriptors = {
			Descriptor(p_transform, 0, sizeof(UniformBufferObject)),
			Descriptor(p_colors,    0, sizeof(m_colors[0]) * m_colors.size())
		};
		m_descriptor_sets.push_back(set);

		// Commands
		p_commands = p_device->create_command_buffer();
		p_commands->begin();
			p_commands->begin_render_pass();
				p_commands->bind_pipeline(p_pipeline);
				p_commands->bind_index_buffer(p_index_buffer);
				p_commands->bind_vertex_buffer(p_vertex_buffer);
				p_commands->bind_descriptor_set(p_descriptor_set);
				p_commands->draw_indexed(m_model.indices.size());
			p_commands->end_render_pass();
		p_commands->end();
	}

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

	void run()
	{
		SDL_Event event;

		while (true)
		{
			bool quit = false;
			while (SDL_PollEvent(&event)) {
				switch (event.type) {
					case SDL_QUIT:
						quit = true;
						break;
				}
			}
			if (quit) {
				break;
			}

			p_colors->write(m_colors.data(), sizeof(m_colors[0]) * m_colors.size(), 0);

			UniformBufferObject ubo = {};
			glm::mat4 model = transform_matrix();
			glm::mat4 view = view_matrix();
			glm::mat4 proj = projection_matrix();
			ubo.transform = proj * view * model;
			p_transform->write(&ubo, sizeof(ubo), 0);

			p_device->submit(p_commands);
			p_device->present();
		}
	}

private:
	Loader* p_loader;
	OBJModel m_model;

	Window* p_window;
	Device* p_device;

	Pipeline* p_pipeline;
	Buffer* p_index_buffer;
	Buffer* p_vertex_buffer;
	Buffer* p_transform;
	Buffer* p_colors;
	std::vector<glm::vec4> m_colors;

	std::vector<DescriptorSet> m_descriptor_sets;

	CommandBuffer* p_commands;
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
