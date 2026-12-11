

#include <types.h>
#include <camera.h>
#include <quadtree.h>
#include <building.h>
#include <engine.h>
#include <map.h>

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
	
	Player player = {
		.money = 1000.0
	};

	Model logo = LoadModel("assets/models/logo.glb");
	Model box = LoadModel("assets/models/box.glb");
	Mesh sphere_mesh = GenMeshSphere(1.0f, 15, 10);
	Model sphere = LoadModelFromMesh(sphere_mesh);

	Font font = LoadFontEx("assets/fonts/ovelion.ttf", 128, NULL, 0);

	Shader shader = LoadShader("src/shaders/shader.vert", "src/shaders/shader.frag");

	Map map = map_create("assets/textures/heightmap.png", shader, 9000, 3200);

	shader.locs[SHADER_LOC_MAP_METALNESS] = GetShaderLocation(shader, "heightmap");

	SceneCamera camera = {
		.radial_distance = 1.0f,
		.cursor_visible = true,
	};

	rlSetClipPlanes(0.1, 10000.0);
		
	while (!WindowShouldClose()) {
		engine.window_width = GetScreenWidth();
		engine.window_height = GetScreenHeight();
		
		f32 dt = GetFrameTime();
		engine.money_cooldown += dt;
		engine.day_cooldown += dt;
		engine.person_cooldown += dt;

		if (engine.money_cooldown >= 1.0f) {
			engine.money_cooldown = 0.0f;
			player.money += darray_len(engine.persons);
		}

		if (engine.day_cooldown >= DAY_LENGTH) {
			engine.day_cooldown = 0.0f;
		}

		if (engine.person_cooldown >= 3.0f) {
			engine.person_cooldown = 0.0f;

			// Find First Gate
			for (u32 i = 0; i < darray_len(engine.building_instances); i++) {
				BuildingInstance *b = &engine.building_instances[i];
				if (b->kind == BUILDING_KIND_GATE) {
						Person person = {
						.position = b->position,	
					};
					darray_push((Darray *)&engine.persons, &person);	
				}
			}
		}

		for (u32 i = 0; i < darray_len(engine.persons); i++) {
			Person *p = &engine.persons[i];

			Vector3 nearest_delta = {0};
			f32 nearest = FLT_MAX;

			for (u32 j = 0; j < darray_len(engine.building_instances); j++) {
				BuildingInstance *b = &engine.building_instances[j];
				if (b->kind == BUILDING_KIND_LIFT) {
					Vector3 delta = Vector3Subtract(b->position, p->position);
					f32 distance = Vector3Length(delta);
					if (distance < nearest) {
						nearest = distance;
						nearest_delta = delta;
					}
				}
			}
			Vector3 direction = Vector3Normalize(nearest_delta);
			
			p->position = Vector3Add(p->position, Vector3Scale(direction, dt));
		}
		
		logo.transform = MatrixRotateXYZ((Vector3){GetTime(), GetTime(), GetTime()});
		box.transform = MatrixScale(0.1f, 100.0f, 0.1f);

		if (IsKeyPressed(KEY_ONE)) {
			engine.selected_building = BUILDING_KIND_GATE;
		}
		else if (IsKeyPressed(KEY_TWO)) {
			engine.selected_building = BUILDING_KIND_LIFT;
		}

		scene_camera_update(&camera);

		Camera3D raylib_cam = scene_camera_to_raylib(&camera);
		
		BeginDrawing();
		ClearBackground(BLACK);

		// NOTE: Background Sky
		DrawRectangle(0, 0, engine.window_width, engine.window_height, lerp_skycolor(engine.day_cooldown / DAY_LENGTH));

		BeginMode3D(raylib_cam);
		DrawModel(logo, (Vector3){0.0f, 25.0f, 0.0f}, 25.0f, WHITE);
		DrawModel(box, (Vector3){0.0f, 0.0f, 0.0f}, 1.0f, WHITE);
		DrawModel(sphere, (Vector3){0.0f, 0.0f, 0.0f}, 1.0f, WHITE);
		DrawCube((Vector3){0.0f, 0.0f, 0.0f}, 100.0f, 1.0f, 1.0f, RED);
		DrawCube((Vector3){0.0f, 0.0f, 0.0f}, 1.0f, 1.0f, 100.0f, BLUE);

		BeginShaderMode(shader);
		map_draw(&map);
		EndShaderMode();

		if (IsKeyDown(KEY_A)) {
			Ray ray = GetScreenToWorldRay(GetMousePosition(), raylib_cam);
			MapIntersection intersection = map_intersect(&map, ray);

			if (intersection.hit) {
				BuildingDesc desc = engine_current_building(&engine);
				
				bool enough_money = player.money > desc.price;
				DrawModel(desc.model, intersection.point, 1.0f, enough_money ? YELLOW : RED);

				if (enough_money && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
					BuildingInstance building = {
						.kind = engine.selected_building,
						.position = intersection.point,
					};
					darray_push((Darray*)&engine.building_instances, &building);
					player.money -= desc.price;
				}
			}
		}

		for (u32 i = 0; i < darray_len(engine.building_instances); i++) {
			BuildingInstance *b = &engine.building_instances[i];
			BuildingDesc *desc = &engine.building_descriptions[b->kind];
			DrawModel(desc->model, b->position, 1.0f, WHITE);
		}

		for (u32 i = 0; i < darray_len(engine.persons); i++) {
			Person *p = &engine.persons[i];
			DrawCube(p->position, 0.7f, 1.95f, 0.7f, GREEN);
		}
		
		EndMode3D();

		DrawTextEx(font, TextFormat("Money: %.2f", player.money), (Vector2){10, 10}, 35, 1.0f, WHITE);

		DayTime time = day_time(engine.day_cooldown / DAY_LENGTH);
		DrawTextEx(font, TextFormat("Day Time: %02u:%02u:%02u", time.hours, time.minutes, time.seconds), (Vector2){10, 50}, 35, 1.0f, WHITE);

		DrawTextEx(font, TextFormat("Visitors: %u", darray_len(engine.persons)), (Vector2){10, 90}, 35, 1.0f, WHITE);
		
		EndDrawing();
	}

	UnloadModel(box);
	UnloadModel(logo);
	UnloadModel(sphere);
	UnloadShader(shader);
	UnloadFont(font);

	map_destroy(&map);
	engine_destroy(&engine);

	CloseWindow();
}
