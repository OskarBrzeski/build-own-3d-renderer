#include "main.h"

#include "raylib.h"
#include "raymath.h"

#include <stdio.h>

#define WIDTH  800
#define HEIGHT 600

int
main(void)
{
	InitWindow(WIDTH, HEIGHT, "3D Renderer");

	// Eye eye = create_eye();
	ImagePlane image_plane = create_image_plane();

	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(BLACK);
		visualise_rays(&image_plane);

		DrawFPS(5, 5);
		EndDrawing();
	}

	CloseWindow();

	return 0;
}

void
visualise_rays(ImagePlane* plane)
{
	for (int x = 0; x < WIDTH; x++)
	{
		for (int y = 0; y < HEIGHT; y++)
		{
			ImagePlanePoint point_ratios = {
			    .alpha = (float) x / (float) WIDTH,
			    .beta = (float) y / (float) HEIGHT,
			};

			Vector3 point =
			    lerp_imageplane_point(plane, point_ratios);

			Color color = {
			    .r = (unsigned char) ((-point.x + 1.0) / 2.0 *
			                          255.0),
			    .g = (unsigned char) ((point.y + 0.75) / 1.5 *
			                          255.0),
			    .b = (unsigned char) ((point.x + point.y + 1.75) /
			                          5.0 * 255.0),
			    .a = 255,
			};

			DrawPixel(x, y, color);
		}
	}
}

Eye
create_eye(void)
{
	return (Eye) {.x = 0, .y = 0, .z = -1};
}

ImagePlane
create_image_plane(void)
{
	return (ImagePlane) {
	    .top_left = { .x = 1,  .y = 0.75, .z = 0},
	    .top_right = {.x = -1,  .y = 0.75, .z = 0},
	    .bottom_left = { .x = 1, .y = -0.75, .z = 0},
	    .bottom_right = {.x = -1, .y = -0.75, .z = 0},
	};
}

Vector3
lerp_imageplane_point(ImagePlane* plane, ImagePlanePoint point)
{
	Vector3 top = lerp_imageplane_horizontal(
	    plane->top_left, plane->top_right, point.alpha);
	Vector3 bottom = lerp_imageplane_horizontal(
	    plane->bottom_left, plane->bottom_right, point.alpha);

	Vector3 lhs = Vector3Scale(top, 1 - point.beta);
	Vector3 rhs = Vector3Scale(bottom, point.beta);
	return Vector3Add(lhs, rhs);
}

Vector3
lerp_imageplane_horizontal(Vector3 a, Vector3 b, float alpha)
{
	Vector3 lhs = Vector3Scale(a, 1 - alpha);
	Vector3 rhs = Vector3Scale(b, alpha);
	return Vector3Add(lhs, rhs);
}

Vector3
lerp_imageplane_vertical(Vector3 a, Vector3 b, float beta)
{
	Vector3 lhs = Vector3Scale(a, 1 - beta);
	Vector3 rhs = Vector3Scale(b, beta);
	return Vector3Add(lhs, rhs);
}

EyeRay
get_eye_ray(Vector3 origin, Vector3 destination)
{
	return (EyeRay) {
	    .location = destination,
	    .direction = Vector3Normalize(Vector3Subtract(destination, origin)),
	};
}
