
#include <raylib.h>
#include <raymath.h>

typedef struct {
	Vector3 target;

	float polar_angle;
	float azimuthal_angle;
	float radial_distance;
} SceneCamera;

void scene_camera_update(SceneCamera *camera);
Camera3D scene_camera_to_raylib(SceneCamera *camera);
