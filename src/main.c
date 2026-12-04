
#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include "camera.h"

typedef struct {
	Model model;
} Building;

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

	Texture2D tex = LoadTexture("assets/textures/out.png");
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
		if (IsKeyDown(KEY_ONE)) {
			// TODO: Figure out cursor 3d world position
			DrawModel(building.model, (Vector3){0.0f, 35.0f, 0.0f}, 50.0f, WHITE);
		}
		
		EndMode3D();
		
		EndDrawing();
	}

	CloseWindow();
}
