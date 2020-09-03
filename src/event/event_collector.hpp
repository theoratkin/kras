#pragma once

namespace kr {
namespace event {

class EventCollector {
public:
	EventCollector();

	void poll();
	bool is_close_requested() const { return m_quit; }

private:
	bool m_quit = false;
};

}}
