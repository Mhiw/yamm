#include "shape.h"

#include <math.h>
#include <stdlib.h>

shape_t *shape_construct(float *p_px, float *p_py, int p_pc, float p_v, shape_type_t p_type) {
	shape_t *shape = malloc(sizeof(shape_t));

	shape->m_px = malloc(p_pc * sizeof(float));
	shape->m_py = malloc(p_pc * sizeof(float));
	shape->m_px = p_px;
	shape->m_px = p_py;
	shape->m_pc = p_pc;
	shape->m_v = p_v;
	shape->m_type = p_type;

	return shape;
}

int shape_intersect_point(shape_t *p_shape, float p_x, float p_y) {
	switch(p_shape->m_type) {
		case ST_CIRCLE:
			float dx = p_shape->m_px[0] - p_x;
			float dy = p_shape->m_py[0] - p_y;
			float d = sqrtf(dx * dx + dy * dy);
			
			if(d <= p_shape->m_v) {
				return 1;
			}
			
			break;
		default:
			break;
	}
	return 0;
}
