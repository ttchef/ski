
#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include <assert.h>
#include <stdio.h>

#include "camera.h"

typedef struct {
	Vector3 min;
	Vector3 max;
} AABB;

typedef struct {
	Model model;
} Building;

bool intersect(Ray ray, Image *heightmap) {
	
	ray.position.x = ray.position.x / heightmap->width;
	ray.position.y = ray.position.y / 30.0f;
	ray.position.z = ray.position.z / heightmap->height;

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
			DrawCubeWires(pos, delta.x, delta.y, delta.z, BLUE);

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
