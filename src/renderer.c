#include "renderer.h"

#include <SDL2/SDL.h>
#include <SDL_timer.h>
#include <stb_image_write.h>

renderer_t *renderer_create_renderer(int p_width, int p_height) {
	renderer_t *renderer = malloc(sizeof(renderer_t));

	renderer->m_width = p_width;
	renderer->m_height = p_height;

	renderer->m_pixels = malloc(p_width * p_height * sizeof(int));
	if(renderer->m_pixels == NULL) {
		fprintf(stderr, "Failed to allocation buffer.\n");
	}

	renderer->m_ox = 0;
	renderer->m_oy = 0;

	renderer->m_sdl_window = SDL_CreateWindow("MAPMAKER", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, p_width, p_height, 0);
	if(renderer->m_sdl_window == NULL) {
		fprintf(stderr, "SDL_CreateWindow failed. Error: %s\n", SDL_GetError());
	}

	renderer->m_sdl_renderer = SDL_CreateRenderer(renderer->m_sdl_window, 0, 0);
	if(renderer->m_sdl_renderer == NULL) {
		fprintf(stderr, "SDL_Createrenderer_t failed. Error: %s\n", SDL_GetError());
	}

	renderer->m_sdl_render_texture = SDL_CreateTexture(renderer->m_sdl_renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, p_width, p_height);
	if(renderer->m_sdl_render_texture == NULL) {
		fprintf(stderr, "SDL_CreateTexture failed. Error: %s\n", SDL_GetError());
	}

	return renderer;
}

void renderer_clear(renderer_t *p_renderer, int p_color) {
	for(int i = 0; i < p_renderer->m_width; ++i) {
		for(int j = 0; j < p_renderer->m_height; ++j) {
			renderer_plot(p_renderer, i, j, p_color);
		}
	}
}

void renderer_plot(renderer_t *p_renderer, int p_x, int p_y, int p_pixel) {
	if(p_x >= 0 && p_x < p_renderer->m_width && p_y >= 0 && p_y < p_renderer->m_height) {
		p_renderer->m_pixels[p_y * p_renderer->m_width + p_x] = p_pixel;
	}
}

void renderer_blit_buffer(renderer_t *p_renderer, int *p_buffer, int p_w, int p_h, int p_x, int p_y) {
	for(int i = 0; i < p_w; ++i) {
		for(int j = 0; j < p_h; ++j) {
			renderer_plot(p_renderer, p_x + i - p_renderer->m_ox, p_y + j - p_renderer->m_oy, p_buffer[j * p_w + i]);
		}
	}
}

void renderer_display(renderer_t *p_renderer) {
	SDL_UpdateTexture(p_renderer->m_sdl_render_texture, NULL, p_renderer->m_pixels, p_renderer->m_width * 4);
	SDL_RenderCopy(p_renderer->m_sdl_renderer, p_renderer->m_sdl_render_texture, NULL, NULL);
	SDL_RenderPresent(p_renderer->m_sdl_renderer);
}

void renderer_set_offset(renderer_t *p_renderer, int p_ox, int p_oy) {
	p_renderer->m_ox = p_ox;
	p_renderer->m_oy = p_oy;
}

int renderer_hex_to_argb(int p_hex, int *p_a, int *p_r, int *p_g, int *p_b) {
	//printf();
	return 0;
}

int renderer_argb_to_hex(int p_a, int p_r, int p_g, int p_b) {
	return (p_a << 24) | (p_r << 16) | (p_g << 8) | p_b;
}

void renderer_draw_rect(renderer_t *p_renderer, int p_x, int p_y, int p_w, int p_h, int p_pixel, int p_filled) {
	for(int i = p_x; i < p_x + p_w; ++i) {
		for(int j = p_y; j < p_y + p_h; ++j) {
			if(i == p_x || j == p_y || i == p_x + p_w - 1 || j == p_y + p_h - 1 || p_filled) {
				renderer_plot(p_renderer, i, j, p_pixel);
			}
		}
	}
}
