

#include <types.h>
#include <camera.h>
#include <quadtree.h>

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include <assert.h>
#include <stdio.h>
#include <float.h>

typedef struct {
	Model model;
	Vector3 position;
} Building;

typedef struct {
	f32 money;	
} Player;

typedef struct {
	f64 time;
} Engine;

static const f32 HEIGHT_SCALE = 30.0f;

i32 main(void) {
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

	Image heightmap = LoadImage("assets/textures/heightmap.png");
	Texture2D tex = LoadTextureFromImage(heightmap);
	SetTextureWrap(tex, TEXTURE_WRAP_MIRROR_CLAMP);

	Shader shader = LoadShader("src/shaders/shader.vert", "src/shaders/shader.frag");

	Font font = LoadFontEx("assets/fonts/ovelion.ttf", 128, NULL, 0);

	i32 heightmap_loc = GetShaderLocation(shader, "heightmap");
	rlEnableShader(shader.id);
	rlActiveTextureSlot(1);
	rlEnableTexture(tex.id);
	rlSetUniformSampler(heightmap_loc, 1);

	plane.materials[0].shader = shader;

	SceneCamera camera = {
		.radial_distance = 1.0f,
		.cursor_visible = true,
	};
	
	Model house = LoadModel("assets/models/building.glb");
	
	Quadtree tree = quadtree_malloc(&heightmap);
	Building *buildings = darray_malloc(sizeof(Building), 10);

	Engine engine = {0};
	Player player = {0};

	while (!WindowShouldClose()) {
		f32 dt = GetFrameTime();
		engine.time += dt;

		if (engine.time >= 1.0) {
			engine.time = 0.0;
			player.money += 100.0f;
		}
		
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
			Ray ray = GetScreenToWorldRay(GetMousePosition(), raylib_cam);

			// NOTE: Convert ray
			Ray local = {
				.position  = { (ray.position.x + 50) / 100, (ray.position.z + 50) / 100, ray.position.y / HEIGHT_SCALE },
				.direction = { ray.direction.x / 100, ray.direction.z / 100, ray.direction.y / HEIGHT_SCALE },
			};

			Darray hits = quadtree_intersect_ray(&tree, local);

			f32 nearest = FLT_MAX;
			for (u32 i = 0; i < darray_len(hits); i++) {
				f32 d = ((RayCollision *)hits)[i].distance;
				if (d < nearest) {
					nearest = d;
				}
			}

			if (nearest < FLT_MAX) {
				bool enough_money = player.money > 500.0f;
				Vector3 p = Vector3Add(ray.position, Vector3Scale(ray.direction, nearest));
				DrawModel(house, p, 5.0f, enough_money ? YELLOW : RED);

				if (enough_money && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
					Building building = {
						.model = house,
						.position = p	
					};
					darray_push((Darray*)&buildings, &building);
					player.money -= 500.0f;
				}
			}

			darray_free(hits);
		}

		for (u32 i = 0; i < darray_len(buildings); i++) {
			Building *b = &buildings[i];
			DrawModel(b->model, b->position, 5.0f, WHITE);
		}
		
		EndMode3D();

		DrawTextEx(font, TextFormat("Money: %.2f", player.money), (Vector2){10, 10}, 35, 1.0f, WHITE);
		
		EndDrawing();
	}

	UnloadTexture(tex);
	UnloadImage(heightmap);
	UnloadModel(box);
	UnloadModel(logo);
	UnloadModel(plane);
	UnloadModel(sphere);
	UnloadModel(house);
	UnloadShader(shader);
	UnloadFont(font);

	CloseWindow();
	quadtree_free(&tree);
	darray_free(buildings);
}
