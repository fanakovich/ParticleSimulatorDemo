#include <iostream>
#include <Windows.h>
#include <vector>
/*UINT      cbSize;
  UINT      style;
  WNDPROC   lpfnWndProc;
  int       cbClsExtra;
  int       cbWndExtra;
  HINSTANCE hInstance;
  HICON     hIcon;
  HCURSOR   hCursor;
  HBRUSH    hbrBackground;
  LPCWSTR   lpszMenuName;
  LPCWSTR   lpszClassName;
  HICON     hIconSm;*/



struct Particle {
	float x, y;
	float radius;
	float vx, vy = 0.0f;
	float startDelay = 0.0f;
	float elapsedTime = 0.0f;
};

class ParticleSystem{
public:

	std::vector<Particle> particles = {


		{1000, 600, 100},
		{200, 300, 50},
		{400, 500, 75},
		{600, 200, 25},
		{800, 400, 150},
		{50, 50, 10},
		{120, 80, 15},
		{200, 120, 8} };


	void physic()
	{
		for (Particle& particle : particles)
		{
			particle.vy += 0.1f; // Gravity
			particle.y += particle.vy;
		}
		


	};



};



static ParticleSystem particleSystem;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	

	switch (uMsg)
	{


	case WM_CREATE:
	{
		SetTimer(hwnd, 1, 16, nullptr);
		OutputDebugStringW(L"Timer tick\n");
		return 0;
	}

	case WM_TIMER:
	{
		particleSystem.physic();
		InvalidateRect(hwnd, nullptr, false);
		return 0;
	}



	case WM_PAINT:
	{
		PAINTSTRUCT ps;
		HDC hdc = BeginPaint(hwnd, &ps);
		FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_WINDOW + 5));
		HBRUSH hBrush = CreateSolidBrush(RGB(90, 0, 180));
		HBRUSH middleBrush = CreateSolidBrush(RGB(0, 100, 255));
		HBRUSH innerBrush = CreateSolidBrush(RGB(120, 230, 255));

		SelectObject(hdc, hBrush);

		for (const Particle& particle : particleSystem.particles) {

			Ellipse(hdc, particle.x - (particle.radius+25), particle.y - (particle.radius+25), particle.x + (particle.radius+25), particle.y + (particle.radius+25));

			SelectObject(hdc, middleBrush);
			Ellipse(hdc, particle.x - (particle.radius+15), particle.y - (particle.radius+15), particle.x + (particle.radius+15), particle.y + (particle.radius+15));

			SelectObject(hdc, innerBrush);
			Ellipse(hdc, particle.x - (particle.radius+5), particle.y - (particle.radius+5), particle.x + (particle.radius+5), particle.y + (particle.radius+5));
		}

		



		DeleteObject(hBrush);
		EndPaint(hwnd, &ps);
		return 0;
	}

	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	}
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}






int wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nCmdShow)
{

	



	WNDCLASSEXW wc = {};
	wc.cbSize = sizeof(WNDCLASSEXW);
	wc.style = CS_HREDRAW | CS_VREDRAW;
	wc.hInstance = GetModuleHandleW(nullptr);
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 5);
	wc.lpszClassName = L"ParticleSimulatorTest";
	wc.lpszMenuName = L"ParticleSimulatorTestMenu";
	wc.lpfnWndProc = WindowProc;

	MSG msg = {};

	RegisterClassExW(&wc);



	HWND  hwnd = CreateWindowExW(0,wc.lpszClassName,L"ParticleSimulatorTest",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT, CW_USEDEFAULT, 1280, 720,nullptr,nullptr,wc.hInstance,nullptr);

	if (!hwnd)
	{
		std::cerr << "Failed to create window" << std::endl;
		return -1;
	}

	ShowWindow(hwnd, SW_SHOW);
	while (GetMessageW(&msg, nullptr, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}
};
