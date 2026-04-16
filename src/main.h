#include "raylib.h"

typedef Vector3 Eye;

typedef struct {
	Vector3 top_left;
	Vector3 top_right;
	Vector3 bottom_left;
	Vector3 bottom_right;
} ImagePlane;

typedef struct {
	float alpha;
	float beta;
} ImagePlanePoint;

typedef struct {
	Vector3 location;
	Vector3 direction;
} EyeRay;

void visualise_rays(ImagePlane* plane);

Eye create_eye(void);
ImagePlane create_image_plane(void);

Vector3 lerp_imageplane_point(ImagePlane* plane, ImagePlanePoint point);
Vector3 lerp_imageplane_horizontal(Vector3 a, Vector3 b, float alpha);
Vector3 lerp_imageplane_vertical(Vector3 a, Vector3 b, float beta);
EyeRay get_eye_ray(Vector3 origin, Vector3 destination);
