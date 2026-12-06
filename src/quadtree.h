
#ifndef QUADTREE_H
#define QUADTREE_H

typedef struct QuadtreeNode {
	struct QuadtreeNode *nw;
	struct QuadtreeNode *ne;
	struct QuadtreeNode *se;
	struct QuadtreeNode *sw;
} QuadtreeNode;

typedef struct {
	float x;
	float y;
	float width;
	float height;

	QuadtreeNode root;
} Quadtree;

Quadtree quadtree_malloc(float x, float y, float width, float height);

void quadtree_free(Quadtree *tree);

#endif // QUADTREE_H
