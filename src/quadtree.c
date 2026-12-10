
#include <quadtree.h>

#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include <float.h>

#define LEAF_NODE_SIZE 16

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// Because I am are based
static inline u32 log2u32(u32 n) {
	assert(n != 0);
	return sizeof(u32) * 8 - 1 - __builtin_clz(n);
}

static inline u32 calculate_subdivisions(u32 heightmap_size, u32 leaf_size) {
	return log2u32((f32)heightmap_size / leaf_size);
}

static inline u32 calculate_node_count(u32 heightmap_size, u32 leaf_size) {
	u32 n_subdivisions = calculate_subdivisions(heightmap_size, leaf_size);
	u32 sum = 0;
	for (u32 m = 0; m <= n_subdivisions; m++) {
		sum += powf(4, m);
	}
	return sum;
}

static inline u32 calculate_first_leaf_index(u32 heightmap_size, u32 leaf_size) {
	u32 n_subdivisions = calculate_subdivisions(heightmap_size, leaf_size);

	u32 sum = 0;
	for (u32 m = 0; m < n_subdivisions; m++) {
		sum += powf(4, m);
	}
	return sum;
}

Quadtree quadtree_malloc(Image *heightmap) {
	assert(heightmap->width == heightmap->height);
	u32 heightmap_size = heightmap->width;

	u32 node_count = calculate_node_count(heightmap_size, LEAF_NODE_SIZE);
	
	Quadtree tree = {
		.nodes = malloc(sizeof(QuadtreeNode) * node_count)
	};
	QuadtreeNode *root = &tree.nodes[0];
	
	root->aabb.min = (Vector2I){0, 0};
	root->aabb.max = (Vector2I){heightmap_size, heightmap_size};
	
	for (u32 i = 1; i < node_count; i += 4) {
		QuadtreeNode *parent = &tree.nodes[(i - 1) / 4];

		u32 half_w = (parent->aabb.max.x - parent->aabb.min.x) * 0.5;
		u32 half_h = (parent->aabb.max.y - parent->aabb.min.y) * 0.5;

		// North-West
		QuadtreeNode *node = &tree.nodes[i];
		node->aabb.min = (Vector2I){parent->aabb.min.x, parent->aabb.min.y + half_h};
		node->aabb.max = (Vector2I){parent->aabb.min.x + half_w, parent->aabb.max.y};

		// North-East
		node = &tree.nodes[i + 1];
		node->aabb.min = (Vector2I){parent->aabb.min.x + half_w, parent->aabb.min.y + half_h};
		node->aabb.max = parent->aabb.max;

		// South-West
		node = &tree.nodes[i + 2];
		node->aabb.min = parent->aabb.min;
		node->aabb.max = (Vector2I){parent->aabb.min.x + half_w, parent->aabb.min.y + half_h};

		// South-East
		node = &tree.nodes[i + 3];
		node->aabb.min = (Vector2I){parent->aabb.min.x + half_w, parent->aabb.min.y};
		node->aabb.max = (Vector2I){parent->aabb.max.x, parent->aabb.min.y + half_h};
	}

	u32 first_leaf_index = calculate_first_leaf_index(heightmap_size, LEAF_NODE_SIZE);

	// printf("Node count: %d\n", node_count);
	// printf("First leaf index: %d\n", first_leaf_index);

	for (i32 i = node_count - 1; i >= 0; i--) {
		QuadtreeNode *node = &tree.nodes[i];

		f32 height_min = FLT_MAX;
		f32 height_max = -FLT_MAX;

		if (i >= (i32)first_leaf_index) {
			for (u32 y = node->aabb.min.y; y < node->aabb.max.y; y++) {
				for (u32 x = node->aabb.min.x; x < node->aabb.max.x; x++) {
					u8 value = ((u8 *)heightmap->data)[y * heightmap_size + x];
					height_min = MIN(value, height_min);
					height_max = MAX(value, height_max);
				}
			}
		} else {
			for (u32 c = i * 4 + 1; c < (u32)(i * 4 + 4); c++) {
				QuadtreeNode *child = &tree.nodes[c];
				height_min = MIN(child->height_min, height_min);
				height_max = MAX(child->height_max, height_max);
			}
		}

		node->height_min = height_min;
		node->height_max = height_max;
	}
	tree.helper_array = darray_malloc(sizeof(u32), 100);

	return tree;
}

void quadtree_free(Quadtree *tree) {
	free(tree->nodes);
	darray_free(tree->helper_array);
}

Darray quadtree_intersect_ray(Quadtree *tree, Ray ray) {
	darray_len_set(tree->helper_array, 0);

	u32 root = 0;
	darray_push(&tree->helper_array, &root);

	u32 heightmap_size = tree->nodes[root].aabb.max.x - tree->nodes[root].aabb.min.x;
	f32 heightmap_height = tree->nodes[root].height_max - tree->nodes[root].height_min;

	u32 first_leaf_index = calculate_first_leaf_index(heightmap_size, LEAF_NODE_SIZE);

	Darray intersected = darray_malloc(sizeof(RayCollision), 10);

	for (u32 i; darray_pop(tree->helper_array, &i); ) {
		QuadtreeNode *node = &tree->nodes[i];
		
		BoundingBox box = {
			.min = (Vector3){(f32)node->aabb.min.x / heightmap_size, (f32)node->aabb.min.y / heightmap_size, node->height_min / heightmap_height},
			.max = (Vector3){(f32)node->aabb.max.x / heightmap_size, (f32)node->aabb.max.y / heightmap_size, node->height_max / heightmap_height},	
		};
		RayCollision collision = GetRayCollisionBox(ray, box);
		if (collision.hit) {
			if (i >= first_leaf_index) {
				darray_push(&intersected, &collision);
			}
			else {
				for (u32 c = 4 * i + 1; c <= 4 * i + 4; c++) {
					darray_push(&tree->helper_array, &c);
				}				
			}
		}
	}
	return intersected;
}
