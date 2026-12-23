#include "shape.h"
#include "renderer.h"

#include <SDL2/SDL.h>

typedef struct {
	renderer_t *m_renderer;
} state_t;

state_t state;

int main(void) {
	state.m_renderer = renderer_create_renderer(640, 480);

	shape_t *c = shape_construct(&(float){0.5f}, &(float){0.5f}, 1, 0.5, ST_CIRCLE);

	int running = 1;
	while(running) {
		SDL_Event event;
		while(SDL_PollEvent(&event)) {
			if(event.type == SDL_QUIT) {
				running = 0;
			}
		}
		
		renderer_clear(state.m_renderer, 0xff111111);

		renderer_display(state.m_renderer);
	}

	SDL_Quit();

	return 0;
}
