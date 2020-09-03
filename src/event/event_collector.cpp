#include <iostream>
#include <SDL2/SDL.h>

#include "event_collector.hpp"

namespace kr {
namespace event {

EventCollector::EventCollector()
{
}

void EventCollector::poll()
{
	SDL_Event event;
	while (SDL_PollEvent(&event))
	{
		switch (event.type) {
			case SDL_QUIT:
				m_quit = true;
				break;
		}
	}
}

}}
