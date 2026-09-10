#include <SDL2/SDL.h>
#include <stdbool.h>

bool init();
void kill();
bool load();
bool loop(bool* renderImage);

// Pointers to our window and surfaces
SDL_Window* window;
SDL_Surface* winSurface;
SDL_Surface* image;

int main(int argc, char** args) {
    if (!init()) return 1;
    if (!load()) return 1;

    bool renderImage = false;
    while (loop(&renderImage)) {
        // wait before processing the next frame
        SDL_Delay(1000 / 60);
    }

    kill();
    return 0;
}

bool loop(bool* renderImage) {
    SDL_Event e;

    while (SDL_PollEvent(&e) != 0) {
        switch (e.type) {
            case SDL_QUIT:
                return false;
            case SDL_KEYDOWN:
                *renderImage = true;
                break;
            case SDL_KEYUP:
                *renderImage = false;
                break;
            case SDL_MOUSEMOTION:
                // etc.
                break;
        }
    }

    if (*renderImage) {
        // Blit image to entire window
        SDL_BlitSurface(image, NULL, winSurface, NULL);
    } else {
        Uint32 red = SDL_MapRGB(winSurface->format, 255, 0, 0);
        SDL_FillRect(winSurface, NULL, red);
    }
    // Update window
    SDL_UpdateWindowSurface(window);

    return true;
}

bool load() {
    // Temporary surfaces to load images into
    // This should use only 1 temp surface, but for conciseness we use two
    SDL_Surface* temp;

    // Load images
    temp = SDL_LoadBMP("mikey.bmp");

    // Make sure loads succeeded
    if (!temp) {
        system("pause");
        return false;
    }

    // Format surfaces
    image = SDL_ConvertSurface(temp, winSurface->format, 0);

    // Free temporary surfaces
    SDL_FreeSurface(temp);

    // Make sure format succeeded
    if (!image) {
        system("pause");
        return false;
    }
    return true;
}

bool init() {
    // See last example for comments
    if (SDL_Init(SDL_INIT_EVERYTHING) < 0) {
        system("pause");
        return false;
    }

    window = SDL_CreateWindow("Example", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 640, 480,
                              SDL_WINDOW_SHOWN);
    if (!window) {
        system("pause");
        return false;
    }

    winSurface = SDL_GetWindowSurface(window);
    if (!winSurface) {
        system("pause");
        return false;
    }
    return true;
}

void kill() {
    // Free images
    SDL_FreeSurface(image);

    // Quit
    SDL_DestroyWindow(window);
    SDL_Quit();
}
