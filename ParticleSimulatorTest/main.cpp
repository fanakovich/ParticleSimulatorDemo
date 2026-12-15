#include <iostream>
#include <Windows.h>
#include <vector>
#include <random>
#include <chrono>
#include <cmath>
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
	float x, y; // координаты положения 
	float radius; // радиус
	float vy = 0.0f; // скорость
	float vx = 0.0f;
	float m = 0.2f; // масса
	float delayTOfall = 2.0f; // кд падения
	bool isReady = false; // готов уже падать или нет
	float delayTOgeneration = 0.0f; // кд появления новых 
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


	float elapsedTime = 0.0f;

	void Physic()
	{
		
		
		

		for (Particle& particle : particles)
		{
			
			if (!particle.isReady)
			{
				elapsedTime += deltaTime();
			}

			if (elapsedTime >= particle.delayTOfall)
			{
				particle.isReady = true;
			}
		
			if (particle.isReady)
			{
				particle.vy += 0.1f; // Gravity
				particle.y += particle.vy;
				UpdateCollision();	
			}

			


		}
		
	};


	void UpdateCollision( )
	{

		for (size_t i = 0; i < particles.size(); i++)
		{
			for (size_t j = 0; j < particles.size(); j++)
			{

				Particle& p1 = particles[i];
				Particle& p2 = particles[j];

				float dx = p1.x - p2.x;
				float dy = p1.y - p2.y;

				float distance = std::sqrt(dx * dx + dy * dy);

				if (distance == 0.0f || distance >= p1.radius + p2.radius) continue; // защита 

				float nx = dx / distance;
				float ny = dy / distance; // расчёт в какую сторону лететь 



				if (distance <= p1.radius + p2.radius)
				{
					float overlap = (p1.radius + p2.radius) - distance; // выталкивание
					float hoverlap = overlap / 2.0f; // выталкивание по полам

					p1.x += nx * hoverlap; // например право +=
					p1.y += ny * hoverlap;

					p2.x -= nx * hoverlap; // например лево -=
					p2.y -= ny * hoverlap;

					// доделать дальше 
					
				}
			}
		}

	};



	std::chrono::steady_clock::time_point lastTime = std::chrono::steady_clock::now();

	float deltaTime()
	{
		auto currentTime = std::chrono::steady_clock::now();

		float deltaTime = std::chrono::duration<float>(currentTime - lastTime).count();  

		lastTime = currentTime;

		return deltaTime;

	};

	void RandomParticleGenerator()
	{

		std::random_device rd;
		std::mt19937 gen(rd());
		std::uniform_int_distribution<> pcount(80, 90);

		int particleCount = pcount(gen);
		
		for (int i = 0; i < particleCount; i++)
		{

			std::uniform_int_distribution<> xPos(0, 1280);
			std::uniform_int_distribution <> yPos(0, 720);
			std::uniform_int_distribution<> radius(5, 20);
			std::uniform_real_distribution<> m(0.1,0.5);
			std::uniform_real_distribution<> delayTOfall(0.0, 3.0);

			Particle newParticle;

			newParticle.x = xPos(gen);
			newParticle.y = yPos(gen);
			newParticle.radius = radius(gen);
			newParticle.m = m(gen); // добавленна масса
			newParticle.delayTOfall = delayTOfall(gen); // добавленно кд падения 

			ParticleSystem::particles.push_back(newParticle);

		};


	}



};



static ParticleSystem particleSystem;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	

	switch (uMsg)
	{


	case WM_CREATE:
	{
		SetTimer(hwnd, 1, 16, nullptr);
		particleSystem.RandomParticleGenerator(); // тут по таймеру сделать
		OutputDebugStringW(L"Timer tick\n");
		return 0;
	}

	case WM_TIMER:
	{
		particleSystem.Physic();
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

		

		for (const Particle& particle : particleSystem.particles) {

			SelectObject(hdc, middleBrush);
			Ellipse(hdc, particle.x - (particle.radius + 10), particle.y - (particle.radius + 10), particle.x + (particle.radius + 10), particle.y + (particle.radius + 10));
			
			SelectObject(hdc, innerBrush);
			Ellipse(hdc, particle.x - (particle.radius + 15), particle.y - (particle.radius + 15), particle.x + (particle.radius + 15), particle.y + (particle.radius + 15));
			
			SelectObject(hdc, hBrush);
			Ellipse(hdc, particle.x - (particle.radius + 5), particle.y - (particle.radius + 5), particle.x + (particle.radius + 5), particle.y + (particle.radius + 5));
		}

		



		DeleteObject(hBrush);
		DeleteObject(middleBrush);
		DeleteObject(innerBrush);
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
