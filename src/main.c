
#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include <assert.h>
#include <stdio.h>
#include <float.h>

#include "camera.h"

typedef struct {
	Vector3 min;
	Vector3 max;
} AABB;

typedef struct {
	Model model;
} Building;

bool ray_aabb_intersect(Ray ray, AABB aabb, float t0, float t1) {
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

	if (tmin > tymax || tymin > tmax) {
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

	if (tmin > tzmax || tzmin > tmax) {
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
			AABB aabb = (AABB){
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

			AABB world_space = {
				.min = world_min,
				.max = world_max,	
			};
			bool collision = ray_aabb_intersect(ray, world_space, 0.0f, FLT_MAX);
			
			DrawCube(pos, delta.x, delta.y, delta.z, collision ? YELLOW : BLUE);
			if (collision) {
				printf("WE WON\n");
			}

			// printf("Pos: (%.4f, %.4f, %.4f)\n", aabb.min.x, aabb.min.y, aabb.min.z);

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
		.radial_distance = 1.0f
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

		// NOTE: Draw Model on cursor
		// if (IsKeyPressed(KEY_ONE)) {
			Ray ray = {
				.position = raylib_cam.position,
				.direction = Vector3Subtract(raylib_cam.position, raylib_cam.target)
			};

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
