
#include <map.h>

#include <raymath.h>

Map map_create(const char *filepath, Shader shader, u32 size, f32 height) {
	Map map = {0};

	map.image = LoadImage(filepath);
	map.texture = LoadTextureFromImage(map.image);
	map.quadtree = quadtree_malloc(&map.image);

	SetTextureWrap(map.texture, TEXTURE_WRAP_MIRROR_CLAMP);
	
	Mesh plane_mesh = GenMeshPlane(size, size, 250, 250);
	map.plane = LoadModelFromMesh(plane_mesh);
	
	map.plane.materials[0].shader = shader;
	map.plane.materials[0].maps[MATERIAL_MAP_METALNESS].texture = map.texture;

	map.size = size;
	map.height = height;

	return map;
}

MapIntersection map_intersect(Map *map, Ray ray) {
	u32 half_size = map->size / 2;

	Ray local = {
		.position  = { (ray.position.x + half_size) / map->size, (ray.position.z + half_size) / map->size, ray.position.y / map->height },
		.direction = { ray.direction.x / map->size, ray.direction.z / map->size, ray.direction.y / map->height },
	};

	Darray hits = quadtree_intersect_ray(&map->quadtree, local);

	f32 nearest = FLT_MAX;
	for (u32 i = 0; i < darray_len(hits); i++) {
		f32 d = ((RayCollision *)hits)[i].distance;
		if (d < nearest) {
			nearest = d;
		}
	}

	MapIntersection result = {0};

	if (nearest < FLT_MAX) {
		Vector3 point = Vector3Add(ray.position, Vector3Scale(ray.direction, nearest));
		result.point = point;
		result.hit = true;
	}

	darray_free(hits);

	return result;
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
