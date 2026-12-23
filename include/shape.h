#ifndef SHAPE_H
#define SHAPE_H

typedef enum {
	ST_CIRCLE
} shape_type_t;

typedef struct {
	float *m_px;
	float *m_py;
	int m_pc;
	float m_v;
	shape_type_t m_type;
} shape_t;

shape_t *shape_construct(float *p_px, float *p_py, int p_pc, float p_v, shape_type_t p_type);
int shape_intersect_point(shape_t *p_shape, float p_x, float p_y);

#endif
