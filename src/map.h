
#ifndef MAP_H
#define MAP_H

#include <types.h>
#include <quadtree.h>

#include <raylib.h> 

typedef struct {
	Image image;
	Texture2D texture;
	Quadtree quadtree;
	Model plane;
} Map;

// TODO: Later change to accept data and size so its not tied to filepath
Map map_create(const char *filepath, Shader shader);

void map_draw(Map *map);

void map_destroy(Map *map);

#endif // MAP_H
