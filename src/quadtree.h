
#ifndef QUADTREE_H
#define QUADTREE_H

// NOTE: This quadtree is always expected to be a tree-pyramid

#include <darray.h>

#include <raylib.h>

typedef struct {
	u32 x;
	u32 y;
} Vector2I;

typedef struct {
	Vector2I min;
	Vector2I max;
} AABB2I;

typedef struct {
	 AABB2I aabb;
	 // NOTE: Seperated because of later initialization
	 f32 height_min;
	 f32 height_max;	
} QuadtreeNode;

typedef struct {
	QuadtreeNode *nodes;
	Darray helper_array;
} Quadtree;

typedef struct {
	int node_index;
	float t_min;
	float t_max;
} QuadtreeIntersection;

Quadtree quadtree_malloc(Image *heightmap);

void quadtree_free(Quadtree *tree);

Darray quadtree_intersect_ray(Quadtree *tree, Ray ray);

#endif // QUADTREE_H
