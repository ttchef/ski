
#include <stdio.h>

#include <raylib.h>

int main() {
	SetTraceLogLevel(LOG_WARNING);
	SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
	InitWindow(800, 600, "Wsp");

	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(BLACK);
		
		EndDrawing();
	}

	CloseWindow();
}
