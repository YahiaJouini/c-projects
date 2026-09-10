#include <SDL2/SDL.h>
#include <SDL2/SDL_error.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_video.h>

struct Program {
    // a pointer just because our program doesn't need to know the actual struct definition
    // it's a way for libraries to hide their internal implementation
    SDL_Window* window;
    /*
     surface is different than renderer, surface is basically a block of pixels stored in RAM. you manually manipulate it pixel by pixel (like if you have an image and want to show it on the surface, you load the image from the disk into ram, then you copy it to the window surface). NOTE SDL_Surface works for simple software rendering.

     while renreder(SDL_Renderer) is introduced in SDL2, has hardware acceleration rendering (GPU), it works by having a texture (block of pixed data stored in SDL_Texture type). and is stored on GPU memory and handled by gpu unlike SDL_Surface. you don't manipulate pixel by pixel directly. used in modern games, fast animations, rendering large amount of graphics. much faster than surfaces for real time rendering because it is handled by gpu
 */
    SDL_Surface* surface;
};

int sdl_initialize(struct Program* program);
void load(struct Program* program, SDL_Surface** image);
void prog_cleanup(struct Program* program);

int main() {
    struct Program program = {.window = NULL, .surface = NULL};

    if (sdl_initialize(&program) == 1) {
        printf("Failed to load image from disk : %s", SDL_GetError());
        prog_cleanup(&program);
    }

    int width = program.surface->w;
    int height = program.surface->h;
    // pitch is number of bytes per row
    // we use it to know how many rows to be able to skip from row y to row y+1
    int pitch = program.surface->pitch;

    // pointer to the first pixel of the surface
    Uint8* pixels = (Uint8*)program.surface->pixels;

    int bpp = program.surface->format->BytesPerPixel;

    Uint32 black = SDL_MapRGB(program.surface->format, 0, 0, 0);

    /* 
     so all images have width, height, pixel format (like rgb, rgba etc) and pixel data (actual pixels in memory). SDL_Surface holds all this info together
     once you load an image from disk using SDL_LoadBMP to memory, wraps all that into SDL_Surface type (disk->ram->SDL_Surface)
     since it's in RAM you can manipulate each pixed individually and have total controll on the outcome of the surface 
     */

    // IMPORTANT: a surface can represent a loaded bitmap or even the window. IMPORTANT: a surface data is stored in the heap so it MUST be freed when we're done with it (SDL_FreeSurface( image );
    // opposite of load bitmap is save bitmap SDL_SaveBMP(surface, "screenshot.bmp"), you would use this in a feature like capture the screen or something
    SDL_Surface* loaded_image = SDL_LoadBMP("mikey.bmp");
    if (!loaded_image) {
        prog_cleanup(&program);
    }

    /* 
     WRITING INTO A SURFACE (blitting):
     need a source surface, destination surface (where you are blitting), and rect. the rect is the coordinates to an area of a surface

     basically blitting is looping over the loaded bitmap image pixels and each pixel we copy it into the destination surface pixel
     */

    /* NOTE : 
     Every SDL_Surface has a pixel format: tells SDL how the pixels are stored (e.g., 24-bit RGB, 32-bit RGBA, order of channels, byte alignment).

     if the window surface format matches the loaded image format sdl can blit just by copying memory, else it needs to convert each pixel on the fly  wich is what BlitSurface Does and it is much slower
     that's what we need SDL_ConvertSurface for. it creates a new surface with the same pixel data as loaded image surface,
     */

    // convert the pixel format of loaded image to match the program.surface pixel format (instead of doing each pixel on the fly)
    SDL_Surface* image_surface = SDL_ConvertSurface(loaded_image, program.surface->format, 0);

    SDL_Rect area;
    // note : height and width are by default the source sizes (can be overwritten)
    area.x = 0;
    area.y = 0;

    int show_bars = 0;

    while (1) {
        int res = SDL_BlitSurface(image_surface, NULL, program.surface, &area);
        if (res < 0) {
            printf("Failed to load surface : %s", SDL_GetError());
            prog_cleanup(&program);
        }

        // free the loaded image from the heap since we no longer need it (we already printed it)
        SDL_FreeSurface(loaded_image);

        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    prog_cleanup(&program);
                    break;
                case SDL_KEYDOWN:
                    switch (event.key.keysym.sym) {
                        case SDLK_ESCAPE:
                            prog_cleanup(&program);
                            break;
                        case SDLK_a:
                            show_bars = 1;
                            break;
                        default:
                            break;
                    }
                    break;
                case SDL_KEYUP:
                    if (event.key.keysym.sym == SDLK_a) {
                        show_bars = 0;
                    }
                    break;
                default:
                    break;
            };
        }

        if (show_bars) {
            // lock the memory of surface so we prevent race conditions incase sdl access it
            SDL_LockSurface(program.surface);
            // change the top and bottom two row pixels to black (add cinematic to the image)

            // loop rows
            // top bar
            for (int y = 0; y < 60; y++) {
                // points to the first pixel of each row
                Uint8* row = pixels + y * pitch;
                for (int x = 0; x < width; x++) {
                    // modify the pixel itself in memory directly
                    //write black to the number of bytes in Uint32 in the address of row+x * bpp ?
                    *(Uint32*)(row + x * bpp) = black;
                }
            }

            // bottom bar
            for (int y = height - 60; y < height; y++) {
                // points to the first pixel of each row
                Uint8* row = pixels + y * pitch;
                for (int x = 0; x < width; x++) {
                    // modify the pixel itself in memory directly
                    //write black to the number of bytes in Uint32 in the address of row+x * bpp ?
                    *(Uint32*)(row + x * bpp) = black;
                }
            }

            SDL_UnlockSurface(program.surface);
        }

        // after drawing into a surface you need to update the window surface to reflect the changes
        SDL_UpdateWindowSurface(program.window);

        SDL_Delay(16);
    }

    prog_cleanup(&program);
    return 0;
}

int sdl_initialize(struct Program* program) {
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        return 1;
    }

    // window position is ignored on some window managers but it is still good to set it
    program->window =
        SDL_CreateWindow("My Window", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, 0);
    if (!program->window) {
        return 1;
    }

    program->surface = SDL_GetWindowSurface(program->window);
    if (!program->surface) {
        return 1;
    }

    return 0;
}

void prog_cleanup(struct Program* program) {
    SDL_DestroyWindowSurface(program->window);
    SDL_DestroyWindow(program->window);
    SDL_Quit();
    exit(0);
}
