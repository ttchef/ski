

#include <types.h>
#include <camera.h>
#include <quadtree.h>
#include <building.h>
#include <engine.h>

#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

#include <assert.h>
#include <stdio.h>
#include <float.h>

typedef struct {
	f32 money;	
} Player;

typedef struct {
	u8 seconds;
	u8 minutes;
	u8 hours;
} DayTime;

static const f32 HEIGHT_SCALE = 30.0f;
// NOTE: Seconds
static const f32 DAY_LENGTH = 100.0f;

static const u32 HOURS_IN_DAY = 24;
static const u32 MINUTES_IN_HOUR = 60;
static const u32 SECONDS_IN_MINUTE = 60;

static DayTime day_time(f32 t) {
	f32 hours = HOURS_IN_DAY * t;
	t = hours - (u32)hours;

	f32 minutes = MINUTES_IN_HOUR * t;
	t = minutes - (u32)minutes;

	f32 seconds = SECONDS_IN_MINUTE * t;

	return (DayTime){
		.hours = hours,
		.minutes = minutes,
		.seconds = seconds,
	};
}

static Color lerp_skycolor(f32 t) {
	if (t < 0.25f) {
		t = t / 0.25f;
		return ColorLerp(BLACK, ORANGE, t);
	}
	if (t < 0.5f) {
		t = (t - 0.25f) / 0.25f;
		return ColorLerp(ORANGE, SKYBLUE, t);
	}
	if (t < 0.75f) {
		t = (t - 0.5f) / 0.25f;
		return ColorLerp(SKYBLUE, DARKBLUE, t);
	}
	else {
		t = (t - 0.75f) / 0.25f;
		return ColorLerp(DARKBLUE, BLACK, t);		
	}
}

i32 main(void) {	
	SetTraceLogLevel(LOG_WARNING);
	SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
	InitWindow(800, 600, "Ski");
	SetTargetFPS(60);

	Engine engine = engine_create();
	SetWindowSize(engine.window_width, engine.window_height);
	
	Player player = {0};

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

	shader.locs[SHADER_LOC_MAP_METALNESS] = GetShaderLocation(shader, "heightmap");
	
	plane.materials[0].shader = shader;
	plane.materials[0].maps[MATERIAL_MAP_METALNESS].texture = tex;

	SceneCamera camera = {
		.radial_distance = 1.0f,
		.cursor_visible = true,
	};
		
	Quadtree tree = quadtree_malloc(&heightmap);

	while (!WindowShouldClose()) {
		engine.window_width = GetScreenWidth();
		engine.window_height = GetScreenHeight();
		
		f32 dt = GetFrameTime();
		engine.money_cooldown += dt;
		engine.day_cooldown += dt;

		if (engine.money_cooldown >= 1.0f) {
			engine.money_cooldown = 0.0f;
			player.money += 100.0f;
		}

		if (engine.day_cooldown >= DAY_LENGTH) {
			engine.day_cooldown = 0.0f;
		}
		
		logo.transform = MatrixRotateXYZ((Vector3){GetTime(), GetTime(), GetTime()});
		box.transform = MatrixScale(0.1f, 100.0f, 0.1f);

		scene_camera_update(&camera);

		Camera3D raylib_cam = scene_camera_to_raylib(&camera);
		
		BeginDrawing();
		ClearBackground(BLACK);

		// NOTE: Background Sky
		DrawRectangle(0, 0, engine.window_width, engine.window_height, lerp_skycolor(engine.day_cooldown / DAY_LENGTH));

		BeginMode3D(raylib_cam);
		DrawModel(logo, (Vector3){0.0f, 15.0f, 0.0f}, 25.0f, WHITE);
		DrawModel(box, (Vector3){0.0f, 0.0f, 0.0f}, 1.0f, WHITE);
		DrawModel(sphere, (Vector3){0.0f, 0.0f, 0.0f}, 1.0f, WHITE);
		DrawCube((Vector3){0.0f, 0.0f, 0.0f}, 100.0f, 1.0f, 1.0f, RED);
		DrawCube((Vector3){0.0f, 0.0f, 0.0f}, 1.0f, 1.0f, 100.0f, BLUE);

		BeginShaderMode(shader);
		DrawModel(plane, (Vector3){0.0f, -0.1f, 0.0f}, 1.0f, WHITE);
		EndShaderMode();

		if (IsKeyPressed(KEY_ONE)) {
			engine.selected_building = BUILDING_KIND_HOUSE;
		}
		else if (IsKeyPressed(KEY_TWO)) {
			engine.selected_building = BUILDING_KIND_PALAST;
		}

		if (IsKeyDown(KEY_A)) {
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
				BuildingDesc desc = engine_current_building(&engine);
				
				bool enough_money = player.money > desc.price;
				Vector3 p = Vector3Add(ray.position, Vector3Scale(ray.direction, nearest));
				DrawModel(desc.model, p, 5.0f, enough_money ? YELLOW : RED);

				if (enough_money && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
					BuildingInstance building = {
						.kind = engine.selected_building,
						.position = p,
					};
					darray_push((Darray*)&engine.building_instances, &building);
					player.money -= desc.price;
				}
			}

			darray_free(hits);
		}

		for (u32 i = 0; i < darray_len(engine.building_instances); i++) {
			BuildingInstance *b = &engine.building_instances[i];
			BuildingDesc *desc = &engine.building_descriptions[b->kind];
			DrawModel(desc->model, b->position, 5.0f, WHITE);
		}
		
		EndMode3D();

		DrawTextEx(font, TextFormat("Money: %.2f", player.money), (Vector2){10, 10}, 35, 1.0f, WHITE);

		DayTime time = day_time(engine.day_cooldown / DAY_LENGTH);
		DrawTextEx(font, TextFormat("Day Time: %02u:%02u:%02u", time.hours, time.minutes, time.seconds), (Vector2){10, 50}, 35, 1.0f, WHITE);
		
		EndDrawing();
	}

	UnloadTexture(tex);
	UnloadImage(heightmap);
	UnloadModel(box);
	UnloadModel(logo);
	UnloadModel(plane);
	UnloadModel(sphere);
	UnloadShader(shader);
	UnloadFont(font);

	CloseWindow();
	quadtree_free(&tree);
	engine_destroy(&engine);
}
