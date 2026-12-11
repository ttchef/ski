
#include <map.h>

Map map_create(const char *filepath, Shader shader) {
	Map map = {0};

	map.image = LoadImage(filepath);
	map.texture = LoadTextureFromImage(map.image);
	map.quadtree = quadtree_malloc(&map.image);

	SetTextureWrap(map.texture, TEXTURE_WRAP_MIRROR_CLAMP);
	
	Mesh plane_mesh = GenMeshPlane(100, 100, 100, 100);
	map.plane = LoadModelFromMesh(plane_mesh);
	
	map.plane.materials[0].shader = shader;
	map.plane.materials[0].maps[MATERIAL_MAP_METALNESS].texture = map.texture;

	return map;
}

void map_draw(Map *map) {
	DrawModel(map->plane, (Vector3){0}, 1.0f, WHITE);
}

void map_destroy(Map *map) {
	UnloadImage(map->image);
	UnloadTexture(map->texture);
	UnloadModel(map->plane);
	quadtree_free(&map->quadtree);
}
