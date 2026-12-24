#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <string>

#pragma comment(lib, "SDL3.lib")

constexpr int kScreenWidth{ 1280 };
constexpr int kScreenHeight{ 720 };


bool init();
bool loadMedia();
void close();

SDL_Window* gWindow{ nullptr };
SDL_Surface* gScreenSurface{ nullptr };
SDL_Surface* gHelloWorld{ nullptr };

int main(int argc, char* argv[])
{
	//Final exit code
	int exitCode{ 0 };

	//Initialize
	if (init() == false)
	{
		SDL_Log("Unable to initialize program!\n");
		exitCode = 1;
	}

	else
	{
		//Load media
		if (loadMedia() == false)
		{
			SDL_Log("Unable to load media!\n");
			exitCode = 2;
		}

		else
		{
			//The quit flag
			bool quit{ false };

			//The event data
			SDL_Event e;
			SDL_zero(e);

			//The main loop
			while (quit == false)
			{
				//Get event data
				while (SDL_PollEvent(&e) == true)
				{
					//If event is quit type
					if (e.type == SDL_EVENT_QUIT)
					{
						//End the main loop
						quit = true;
					}
				}

				//Fill the surface white
				SDL_FillSurfaceRect(gScreenSurface, nullptr, SDL_MapSurfaceRGB(gScreenSurface, 0xFF, 0xFF, 0xFF));

				//Render image on screen
				SDL_BlitSurface(gHelloWorld, nullptr, gScreenSurface, nullptr);

				//Update the surface
				SDL_UpdateWindowSurface(gWindow);
			}
		}

		//Clean up
		close();
		return exitCode;

	}

	return 0;
}

bool init()
{
	bool success{ true };

	if (SDL_Init(SDL_INIT_VIDEO) == false)
	{
		SDL_Log("SDL 초기화 불가 SDL에러 : %s\n", SDL_GetError());
		success = false;
	}

	gWindow = SDL_CreateWindow(
		"Hello SDL3",
		kScreenWidth,
		kScreenHeight,
		0
	);

	if (!gWindow)
	{
		SDL_Log("Window Error: %s", SDL_GetError());
		return false;
	}

	gScreenSurface = SDL_GetWindowSurface(gWindow);

	if (!gScreenSurface)
	{
		SDL_Log("Surface Error: %s", SDL_GetError());
		return false;
	}

	return true;
}

bool loadMedia()
{
	//File loading flag
	bool success{ true };

	//Load splash image
	if (gHelloWorld = SDL_LoadJPG("..\\Assets\\Hello.jpg"); gHelloWorld == nullptr)
	{
		SDL_Log("Unable to load image! SDL Error: %s\n", SDL_GetError());
		success = false;
	}

	return success;
}

void close()
{
	//Clean up surface
	SDL_DestroySurface(gHelloWorld);
	gHelloWorld = nullptr;

	//Destroy window
	SDL_DestroyWindow(gWindow);
	gWindow = nullptr;
	gScreenSurface = nullptr;

	//Quit SDL subsystems
	SDL_Quit();
}
