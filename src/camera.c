
#include <raylib.h>
#include <raymath.h>

#include "camera.h"

void scene_camera_update(SceneCamera *camera) {
	Vector2 delta = GetMouseDelta();

	if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
		camera->cursor_visible = false;
		DisableCursor();
	} else if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) {
		camera->cursor_visible = true;
		EnableCursor();
	}

	if (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)) {
		const float sensitivity = 0.05f;
		camera->target.x += (delta.y * cosf(camera->azimuthal_angle) + delta.x * sinf(camera->azimuthal_angle)) * sensitivity;
		camera->target.z += (-delta.x * cosf(camera->azimuthal_angle) + delta.y * sinf(camera->azimuthal_angle)) * sensitivity;
	} else if (!camera->cursor_visible) {
		const float sensitivity = 0.0005f;
		camera->azimuthal_angle += delta.x * sensitivity;
		camera->polar_angle += -delta.y * sensitivity;

		camera->polar_angle = Clamp(camera->polar_angle, 0.01f, PI - 0.01f);
	}
	
	float scroll = GetMouseWheelMove();
	camera->radial_distance *= expf(-scroll * 0.1f);
}

Camera3D scene_camera_to_raylib(SceneCamera *camera) {
	// NOTE: Physics coordinate system
	Vector3 position = (Vector3){
		.x = camera->radial_distance * sinf(camera->polar_angle) * cosf(camera->azimuthal_angle),
		.z = camera->radial_distance * sinf(camera->polar_angle) * sinf(camera->azimuthal_angle),
		.y = camera->radial_distance * cosf(camera->polar_angle),	
	};
	position = Vector3Add(camera->target, position);
	
	return (Camera3D){
		.position = position,
		.target = camera->target,
		.fovy = 87.0f,
		.projection = CAMERA_PERSPECTIVE,
		.up = (Vector3){0.0f, 1.0f, 0.0f},
	};
}
