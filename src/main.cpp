#include <raylib.h>
#include <raymath.h>
#include <rcamera.h>

int main()
{
	InitWindow(768, 768, "Math");

	Camera camera;
	camera.position = { 4.0f, 6.0f, 8.0f };
	camera.target = Vector3Zeros;
	camera.up = Vector3UnitY;
	camera.fovy = 90.0f;
	camera.projection = CAMERA_PERSPECTIVE;

	// Cubes are easier to see rotations on than spheres, so use cubes when testing
	//Mesh mesh = GenMeshSphere(1.0f, 8, 8);

	Mesh mesh = GenMeshCube(1.0f, 1.0f, 1.0f);
	Material material = LoadMaterialDefault();

	Matrix mat_mercury = MatrixIdentity();
	Matrix mat_venus = MatrixIdentity();

	DisableCursor();
	PollInputEvents();
	while (!WindowShouldClose())
	{
		UpdateCamera(&camera, CAMERA_FREE);

		float tt = GetTime();
		Color& color = material.maps[MATERIAL_MAP_DIFFUSE].color;

		BeginDrawing();
		BeginMode3D(camera);

			ClearBackground(WHITE);
			DrawGrid(10, 10);
			DrawLine3D(Vector3Zeros, Vector3UnitX * 10.0f, RED);
			DrawLine3D(Vector3Zeros, Vector3UnitY * 10.0f, GREEN);
			DrawLine3D(Vector3Zeros, Vector3UnitZ * 10.0f, BLUE);

			mat_mercury = MatrixTranslate(3.0f, 0.0f, 0.0f) * MatrixRotateY(50.0f * DEG2RAD * tt);
			mat_venus = MatrixTranslate(5.0f, 0.0f, 0.0f) * MatrixRotateY(100.0f * DEG2RAD * tt);

			color = RED;
			DrawMesh(mesh, material, mat_mercury);

			color = ORANGE;
			DrawMesh(mesh, material, mat_venus);

		EndMode3D();
		EndDrawing();
	}

	CloseWindow();
	return 0;
}