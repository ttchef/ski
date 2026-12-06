
#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include <assert.h>
#include <stdio.h>
#include <float.h>

#include "camera.h"

// TODO: Define in assets preprocessing step or smth
// log_4(n) * 4 where n = heightmap size
#define QUADTREE_NODE_COUNT 20

typedef struct {
	Vector2 min;
	Vector2 max;
} AABB2;

typedef struct {
	Vector3 min;
	Vector3 max;
} AABB3;

typedef struct {
	 AABB2 aabb;
	 // NOTE: Seperated because of later initialization
	 float height_min;
	 float height_max;	
} QuadtreeNode;

typedef struct {
	float x;
	float y;
	float width;
	float height;
	QuadtreeNode nodes[QUADTREE_NODE_COUNT];
} Quadtree;

typedef struct {
	Model model;
} Building;

Quadtree quadtree_new(float x, float y, float width, float height, unsigned char *heightmap) {
	Quadtree tree = {
		.x = x,
		.y = y,
		.width = width,
		.height = height,	
	};

	QuadtreeNode *root = &tree.nodes[0];

	float half_w = width * 0.5f;
	float half_h = height * 0.5f;
	
	root->aabb.min = (Vector2){x - half_w, y - half_h};
	root->aabb.max = (Vector2){x + half_w, y + half_h};
	
	for (int i = 1; i < QUADTREE_NODE_COUNT; i += 4) {
		QuadtreeNode *parent = &tree.nodes[(i - 1) / 4];

		float half_w = (parent->aabb.max.x - parent->aabb.min.x) * 0.5;
		float half_h = (parent->aabb.max.y - parent->aabb.min.y) * 0.5;

		// North-West
		QuadtreeNode *node = &tree.nodes[i];
		node->aabb.min = (Vector2){parent->aabb.min.x, parent->aabb.min.y + half_h};
		node->aabb.max = (Vector2){parent->aabb.min.x + half_w, parent->aabb.max.y};

		// North-East
		node = &tree.nodes[i + 1];
		node->aabb.min = (Vector2){parent->aabb.min.x + half_w, parent->aabb.min.y + half_h};
		node->aabb.max = parent->aabb.max;

		// South-West
		node = &tree.nodes[i + 2];
		node->aabb.min = parent->aabb.min;
		node->aabb.max = (Vector2){parent->aabb.min.x + half_w, parent->aabb.min.y + half_h};

		// South-East
		node = &tree.nodes[i + 3];
		node->aabb.min = (Vector2){parent->aabb.min.x + half_w, parent->aabb.min.y};
		node->aabb.max = (Vector2){parent->aabb.max.x, parent->aabb.min.y + half_h};
	}

	return tree;
}

RayCollision quadtree_intersect_ray(Quadtree *tree, Ray ray) {
	
}

// TODO: Find the issue in my next life
bool ray_aabb_intersect(Ray ray, AABB3 aabb, float t0, float t1) {
	float tmin, tmax, tymin, tymax, tzmin, tzmax;
	if (ray.direction.x >= 0) {
		tmin = (aabb.min.x - ray.position.x) / ray.direction.x;
		tmax = (aabb.max.x - ray.position.x) / ray.direction.x;
	} else {
		tmin = (aabb.max.x - ray.position.x) / ray.direction.x;
		tmax = (aabb.min.x - ray.position.x) / ray.direction.x;
	}

	if (ray.direction.y >= 0) {
		tymin = (aabb.min.x - ray.position.y) / ray.direction.y;
		tymax = (aabb.max.x - ray.position.y) / ray.direction.y;
	} else {
		tymin = (aabb.max.x - ray.position.y) / ray.direction.y;
		tymax = (aabb.min.x - ray.position.y) / ray.direction.y;
	}

	if ((tmin > tymax) || (tymin > tmax)) {
		return false;
	}

	if (tymin > tmin) {
		tmin = tymin;
	}
	if (tymax < tmax) {
		tmax = tymax;
	}

	if (ray.direction.z >= 0) {
		tzmin = (aabb.min.z - ray.position.z) / ray.direction.z;
		tzmax = (aabb.max.z - ray.position.z) / ray.direction.z;
	} else {
		tzmin = (aabb.max.z - ray.position.z) / ray.direction.z;
		tzmax = (aabb.min.z - ray.position.z) / ray.direction.z;
	}

	if ((tmin > tzmax) || (tzmin > tmax)) {
		return false;
	}
	if (tzmin > tmin) {
		tmin = tzmin;
	}
	if (tzmax < tmax) {
		tmax = tzmax;
	}
	return ((tmin < t1) && (tmax > t0));
}

bool intersect(Ray ray, Image *heightmap) {	
	// ray.position.x = (ray.position.x + 50) / heightmap->width;
	// ray.position.y = ray.position.y / 30.0f;
	// ray.position.z = (ray.position.z + 50) / heightmap->height;

	// printf("Ray (%.4f, %.4f, %.4f)\n", ray.direction.x, ray.direction.y, ray.direction.z);

	float BOX_WIDTH = 1.0f / heightmap->width;
	float BOX_HEIGHT = 1.0f / 255.0f;
	float BOX_DEPTH = 1.0f / heightmap->height;

	int count = 0;
	for (int z = 0; z < heightmap->height; z++) {
		for (int x = 0; x < heightmap->width; x++) {
			float height = ((unsigned char*)heightmap->data)[z * heightmap->width + x];
			AABB3 aabb = (AABB3){
				.min = {x * BOX_WIDTH, height * BOX_HEIGHT, z * BOX_DEPTH},
				.max = {x * BOX_WIDTH + BOX_WIDTH, height * BOX_HEIGHT + BOX_HEIGHT, z * BOX_DEPTH + BOX_DEPTH},
			};

			// TEST
			Vector3 world_min = {
				aabb.min.x * 100 - 50, aabb.min.y * 30, aabb.min.z * 100 - 50,	
			};
			Vector3 world_max = {
				aabb.max.x * 100 - 50, aabb.max.y * 30, aabb.max.z * 100 - 50,	
			};
			Vector3 delta = Vector3Subtract(world_max, world_min);
			Vector3 pos = Vector3Subtract(world_max, Vector3Scale(delta, 0.5f));

			BoundingBox world_space = {
				.min = world_min,
				.max = world_max,	
			};
			RayCollision collision = GetRayCollisionBox(ray, world_space);
			
			DrawCubeWires(pos, delta.x, delta.y, delta.z, collision.hit ? YELLOW : BLUE);

			if (count++ > 50000) {
				break;
			}
		}
	}

	return false;
}

int main() {
	SetTraceLogLevel(LOG_WARNING);
	SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
	InitWindow(800, 600, "Ski");
	SetTargetFPS(60);

	Model logo = LoadModel("assets/models/logo.glb");
	Model box = LoadModel("assets/models/box.glb");

	Mesh plane_mesh = GenMeshPlane(100, 100, 100, 100);
	Model plane = LoadModelFromMesh(plane_mesh);

	Mesh sphere_mesh = GenMeshSphere(1.0f, 15, 10);
	Model sphere = LoadModelFromMesh(sphere_mesh);

	Image heightmap = LoadImage("assets/textures/out.png");
	printf("Format: %d\n", heightmap.format);
	Texture2D tex = LoadTextureFromImage(heightmap);
	SetTextureWrap(tex, TEXTURE_WRAP_MIRROR_CLAMP);

	Shader shader = LoadShader("src/shaders/shader.vert", "src/shaders/shader.frag");

	int heightmap_loc = GetShaderLocation(shader, "heightmap");
	rlEnableShader(shader.id);
	rlActiveTextureSlot(1);
	rlEnableTexture(tex.id);
	rlSetUniformSampler(heightmap_loc, 1);

	plane.materials[0].shader = shader;

	SceneCamera camera = {
		.radial_distance = 1.0f,
		.cursor_visible = true,
	};

	Building building = {
		.model = LoadModel("assets/models/building.glb"),
	};

	while (!WindowShouldClose()) {
		logo.transform = MatrixRotateXYZ((Vector3){GetTime(), GetTime(), GetTime()});
		box.transform = MatrixScale(0.1f, 100.0f, 0.1f);

		scene_camera_update(&camera);

		Camera3D raylib_cam = scene_camera_to_raylib(&camera);
		
		BeginDrawing();
		ClearBackground(BLACK);

		BeginMode3D(raylib_cam);
		DrawModel(logo, (Vector3){0.0f, 15.0f, 0.0f}, 25.0f, WHITE);
		DrawModel(box, (Vector3){0.0f, 0.0f, 0.0f}, 1.0f, WHITE);
		DrawModel(sphere, (Vector3){0.0f, 0.0f, 0.0f}, 1.0f, WHITE);
		DrawCube((Vector3){0.0f, 0.0f, 0.0f}, 100.0f, 1.0f, 1.0f, RED);
		DrawCube((Vector3){0.0f, 0.0f, 0.0f}, 1.0f, 1.0f, 100.0f, BLUE);

		BeginShaderMode(shader);
		DrawModel(plane, (Vector3){0.0f, -0.1f, 0.0f}, 1.0f, WHITE);
		EndShaderMode();


		Ray ray = GetScreenToWorldRay(GetMousePosition(), raylib_cam);

		// NOTE: Draw Model on cursor
		// if (IsKeyPressed(KEY_ONE)) {

			if (intersect(ray, &heightmap)) {
				
			}

			// TODO: Figure out cursor 3d world position
			DrawModel(building.model, (Vector3){0.0f, 35.0f, 0.0f}, 15.0f, WHITE);
		// }
		
		EndMode3D();
		
		EndDrawing();
	}

	CloseWindow();
}
