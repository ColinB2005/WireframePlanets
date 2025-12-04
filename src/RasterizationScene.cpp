#include "RasterizationScene.h"
#include "Rasterization.h"
#include "ImageUtils.h"
#include "Window.h"
#include "Camera.h"
#include "Time.h"
#include "Mesh.h"

void Homework4();
void Homework5();
void Example1();
void Example2();
void Example3();

std::vector<Vector3> VerticesFromIndices(std::vector<Vector3> unique_vertices, std::vector<uint16_t> indices);

void RasterizationScene::OnLoad()
{
}

void RasterizationScene::OnUnload()
{
}

void RasterizationScene::OnUpdate(float dt)
{
	ClearColor(&gImageCPU, BLACK);
	//Homework4();
	Homework5();
	//Example1();
	//Example2();
	//Example3();
	//DrawEllipse(&gImageCPU, 255, 255, 25, 10, RED);
}

void Homework4()
{
	const int sz = CPU_IMAGE_SIZE;
	Image* img = &gImageCPU;

	DrawLineX(img, 100, 100, 200, RED);
	DrawLineX(img, 200, 200, 300, RED);
	DrawLineY(img, 100, 100, 200, GREEN);
	DrawLineY(img, 200, 200, 300, GREEN);

	DrawRect(img, 252, 252, 8, 8, BLUE);
	DrawRectLines(img, 251, 251, 9, 9, MAGENTA);
	DrawRectLines(img, 0, 0, sz - 1, sz - 1, CYAN);

	int r = 5;
	Vector2 mouse = GetMousePosition();
	mouse.x = Remap(mouse.x, 0.0f, SCREEN_WIDTH, 0.0f, sz);
	mouse.y = Remap(mouse.y, SCREEN_HEIGHT, 0.0f, 0.0f, sz);

	Vector2 min = { r, r };
	Vector2 max = { (sz - 1) - r, (sz - 1) - r };
	mouse = Clamp(mouse, min, max);
	DrawCircle(img, mouse.x, mouse.y, r, GRAY);
	DrawLine(img, 255, 255, mouse.x, mouse.y, YELLOW);
}

void Homework5()
{
	float tt = TotalTime();
	Mesh mesh = gMeshSphere;
	size_t fc = mesh.indices.size() / 3;

	// Sun
	Matrix sunScale = Scale(0.15f, 0.15f, 0.15f);
	Matrix sunRotation = RotateY(30.0f * DEG2RAD * tt);
	Matrix sunTransform = sunScale * sunRotation;

	std::vector<Vector3> sun;
	sun.resize(mesh.indices.size());
	for (size_t i = 0; i < mesh.indices.size(); i++)
	{
		sun[i] = sunTransform * mesh.positions[mesh.indices[i]];
	}
	for (size_t face = 0; face < fc; face++)
	{
		DrawFaceWireframes(&gImageCPU, sun.data(), face, YELLOW);
	}

	// Planet Struct
	struct Planet {
		float distance;
		float orbitalSpeed;
		float rotationSpeed;
		float scale;
		Color color;
	};

	// Planets
	Planet planets[9] = {
		{0.20f,  50.0f,  50.0f,  0.030f, GRAY}, // Mercury
		{0.25f,  40.0f,  40.0f,  0.0375f, MAGENTA}, // Venus
		{0.30f,  30.0f,  80.0f,  0.0375f, BLUE}, // Earth
		{0.35f,  25.0f,  75.0f,  0.033f, RED}, // Mars
		{0.45f,  20.0f,  120.0f, 0.12f, GREEN}, // Jupiter
		{0.50f,  15.0f,  100.0f, 0.0975f, YELLOW}, // Saturn
		{0.55f,  12.0f,  90.0f,  0.0525f, CYAN}, // Uranus
		{0.65f,  10.0f,  85.0f,  0.0495f, BLUE}, // Neptune
		{0.75f,  8.0f,   60.0f,  0.0225f, WHITE} // Pluto
	};
	for (int p = 0; p < 9; p++)
	{
		Matrix sP = Scale(planets[p].scale, planets[p].scale, planets[p].scale);
		Matrix sR = RotateY(planets[p].rotationSpeed * DEG2RAD * tt);
		Matrix t = Translate(planets[p].distance, 0.0f, 0.0f);
		Matrix o = RotateZ(planets[p].orbitalSpeed * DEG2RAD * tt);
		Matrix planetMatrix = sP * sR * t * o;

		std::vector<Vector3> planet;
		planet.resize(mesh.indices.size());
		for (size_t i = 0; i < mesh.indices.size(); i++)
		{
			planet[i] = planetMatrix * mesh.positions[mesh.indices[i]];
		}
		for (size_t face = 0; face < fc; face++)
		{
			DrawFaceWireframes(&gImageCPU, planet.data(), face, planets[p].color);
		}
	}
}



void Example1()
{
	// Homework 5 requires animation so I recommend you try it now for practice!
	// Challenge: rotate the mesh continuously about the Y-axis at 100 degrees per second
	// You can use the TotalTime() function to get the time in seconds since the program started
	// You can use the RotateY() function to generate a matrix that rotates about the Y-axis in radians
	// You can use the DEG2RAD macro to convert from degrees (human-friendly) to radians (computer-friendly)
	// Here is an example of using a matrix to translate instead of rotate:

	//Vector2 mouse = GetMousePosition();
	//mouse.x = Remap(mouse.x, 0.0f, SCREEN_WIDTH, 0.0f, CPU_IMAGE_SIZE);
	//mouse.y = Remap(mouse.y, SCREEN_HEIGHT, 0.0f, 0.0f, CPU_IMAGE_SIZE);
	//mouse.x = Remap(mouse.x, 0.0f, CPU_IMAGE_SIZE, -1.0f, 1.0f);
	//mouse.y = Remap(mouse.y, 0.0f, CPU_IMAGE_SIZE, -1.0f, 1.0f);
	//printf("%f %f\n", mouse.x, mouse.y);

	float tt = TotalTime();
	Matrix s = MatrixIdentity();
	Matrix r = RotateZ(200.0f * DEG2RAD * tt);
	Matrix t = Translate(0.0f, 0.0f, 0.0f);
	Matrix m1 = s * r * t;
	// Generally, transformation order is scale * rotate * translate
	// If you want one object to "orbit" another, you should do translate * rotate

	// "Satelite" --> use similar code to move one planet relative to another for Homework 5
	Matrix m2 = RotateY(250.0f * DEG2RAD * tt) * Translate(0.5f, 0.0f, 0.0f) * RotateZ(-50.0f * DEG2RAD * tt) * m1;

	std::vector<Vector3> triangle;
	triangle.resize(3);
	//triangle[0] = { 0.5f, -0.5f, 0.0f };
	//triangle[1] = { 0.0f,  0.5f, 0.0f };
	//triangle[2] = { -0.5f, -0.5f, 0.0f };
	triangle[0] = { 0.1f, -0.1f, 0.0f };
	triangle[1] = { 0.0f,  0.1f, 0.0f };
	triangle[2] = { -0.1f, -0.1f, 0.0f };
	// Note: Apply any scaling to all vertices prior to applying other matrix transformations because scalings distort space.
	// Leave scale as an identity matrix / don't use it at all unless you have a deep understanding of matrix transformations!

	std::vector<Vector3> copy1_vertices, copy2_vertices;
	copy1_vertices.resize(3);
	copy2_vertices.resize(3);
	for (int i = 0; i < triangle.size(); i++)
	{
		copy1_vertices[i] = m1 * triangle[i];
		copy2_vertices[i] = m2 * triangle[i];
	}

	DrawFaceWireframes(&gImageCPU, copy1_vertices.data(), 0, RED);
	DrawFaceWireframes(&gImageCPU, copy2_vertices.data(), 0, RED);
}

void Example2()
{
	std::vector<Vector3> plane_vertex_positions
	{
		{  0.5f, -0.5f, 0.0f },	// bottom-right
		{  0.5f,  0.5f, 0.0f },	// top-right
		{ -0.5f,  0.5f, 0.0f },	// top-left
		{ -0.5f, -0.5f, 0.0f },	// bottom-left
	};

	std::vector<uint16_t> plane_vertex_indices
	{
		0, 1, 3,
		1, 2, 3
	};

	std::vector<Vector3> positions = VerticesFromIndices(plane_vertex_positions, plane_vertex_indices);
	DrawFaceWireframes(&gImageCPU, positions.data(), 0, MAGENTA);
	DrawFaceWireframes(&gImageCPU, positions.data(), 1, RED);
}

void Example3()
{
	// Next week's homework will require animation so I recommend you try it now for practice!
	// Challenge: rotate the mesh continuously about the Y-axis at 100 degrees per second
	// You can use the TotalTime() function to get the time in seconds since the program started
	// You can use the RotateY() function to generate a matrix that rotates about the Y-axis in radians
	// You can use the DEG2RAD macro to convert from degrees (human-friendly) to radians (computer-friendly)
	// Here is an example of using a matrix to translate instead of rotate:

	// Translation of 5 units along the x-axis
	Matrix t = Translate({ 5.0f, 0.0f, 0.0f });	
	Vector3 v = { 0.0f, 0.0f, 0.0f };
	// v goes from (0, 0, 0) to (5, 0, 0) after the matrix transformation is applied!
	v = t * v;

	Mesh mesh = gMeshSphere;
	std::vector<Vector3> positions = VerticesFromIndices(mesh.positions, mesh.indices);

	for (int i = 0; i < positions.size() / 3; i++)
		DrawFaceWireframes(&gImageCPU, positions.data(), i, GREEN);
}

std::vector<Vector3> VerticesFromIndices(std::vector<Vector3> unique_vertices, std::vector<uint16_t> indices)
{
	std::vector<Vector3> positions;
	positions.resize(indices.size());

	for (int i = 0; i < positions.size(); i++)
		positions[i] = unique_vertices[indices[i]];

	return positions;
}
