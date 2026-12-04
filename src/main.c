
#include <raylib.h>
#include <raymath.h>
#include <rlgl.h>

int main() {
	SetTraceLogLevel(LOG_WARNING);
	SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
	InitWindow(800, 600, "Ski");
	SetTargetFPS(60);

	Model model = LoadModel("logo.glb");

	Mesh plane_mesh = GenMeshPlane(100, 100, 100, 100);
	Model plane = LoadModelFromMesh(plane_mesh);

	Texture2D tex = LoadTexture("out.png");
	SetTextureWrap(tex, TEXTURE_WRAP_MIRROR_CLAMP);

	Shader shader = LoadShader("shader.vert", "shader.frag");

	int heightmap_loc = GetShaderLocation(shader, "heightmap");
	rlEnableShader(shader.id);
	rlActiveTextureSlot(1);
	rlEnableTexture(tex.id);
	rlSetUniformSampler(heightmap_loc, 1);

	plane.materials[0].shader = shader;

	Camera3D cam = {
		(Vector3){0.0f, 10.0f, -20.0f},
		(Vector3){0.0f, 0.0f, 0.0f},
		(Vector3){0.0f, 1.0f, 0.0f},
		87.0f,
		CAMERA_PERSPECTIVE
	};
	DisableCursor();

	while (!WindowShouldClose()) {
		model.transform = MatrixRotateXYZ((Vector3){GetTime(), GetTime(), GetTime()});

		UpdateCamera(&cam, CAMERA_FREE);
		
		BeginDrawing();
		ClearBackground(BLACK);

		BeginMode3D(cam);
		DrawModel(model, (Vector3){0.0f, 15.0f, 0.0f}, 25.0f, WHITE);

		BeginShaderMode(shader);
		DrawModel(plane, (Vector3){0.0f, -0.1f, 0.0f}, 1.0f, WHITE);
		EndShaderMode();
		EndMode3D();
		
		EndDrawing();
	}

	CloseWindow();
}
