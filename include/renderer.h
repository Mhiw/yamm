#ifndef RENDERER_H
#define RENDERER_H

#include <SDL2/SDL.h>

typedef struct {
	int *m_pixels;
	int m_width, m_height, m_ox, m_oy;
	SDL_Window *m_sdl_window;
	SDL_Renderer *m_sdl_renderer;
	SDL_Texture *m_sdl_render_texture;
} renderer_t;

renderer_t *renderer_create_renderer(int p_width, int p_height);
void renderer_clear(renderer_t *p_renderer, int p_color);
void renderer_plot(renderer_t *p_renderer, int p_x, int p_y, int p_pixel);
void renderer_blit_buffer(renderer_t *p_renderer, int *p_buffer, int p_w, int p_h, int p_x, int p_y);
void renderer_display(renderer_t *p_renderer);
void renderer_set_offset(renderer_t *p_renderer, int p_ox, int p_oy);
int renderer_hex_to_argb(int p_hex, int *p_a, int *p_r, int *p_g, int *p_b);
int renderer_argb_to_hex(int p_a, int p_r, int p_g, int p_b);
void renderer_draw_rect(renderer_t *p_renderer, int p_x, int p_y, int p_w, int p_h, int p_pixel, int p_filled);

#endif
