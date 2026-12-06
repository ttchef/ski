
#ifndef CAMERA_H
#define CAMERA_H

#include <raylib.h>
#include <raymath.h>

typedef struct {
	Vector3 target;

	float polar_angle;
	float azimuthal_angle;
	float radial_distance;

	bool cursor_visible;
} SceneCamera;

void scene_camera_update(SceneCamera *camera);
Camera3D scene_camera_to_raylib(SceneCamera *camera);

#endif // CAMERA_H
