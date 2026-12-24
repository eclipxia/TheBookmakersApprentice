/*
 * Copyright (C) 2026 Justin Chou <justinjchou@gmail.com>
 *
 * This is where our core game play logic resides.
*/
#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_ttf/SDL_ttf.h>

/* We will use this renderer to draw into this window every frame. */
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static TTF_Font *font = NULL;
static TTF_TextEngine *engine = NULL;
static TTF_Text *text = NULL;

extern unsigned char tiny_ttf[];
extern unsigned int tiny_ttf_len;

char introText[] = "Wake up...\nWake up...\n";
size_t shown;
Uint64 lastTick = 0;
const Uint64 msPerChar = 100;

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    /* Create the window and the logical presentation 8 */
    if (!SDL_CreateWindowAndRenderer("The Bookmaker's Apprentice", 640, 480, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_SetRenderLogicalPresentation(renderer, 640, 480, SDL_LOGICAL_PRESENTATION_LETTERBOX);

    SDL_SetAppMetadata("The Bookmaker's Apprentice", "0.1", "com.thebookmakersapprentice");

    // Initialize SDL
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    // Initialize SDL TTF
    if (!TTF_Init()) {
        SDL_Log("Couldn't initialize SDL_ttf: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    /* Open the font */
    font = TTF_OpenFont("../fonts/PressStart2P-Regular.ttf", 14.0);
    if (!font) {
        SDL_Log("Couldn't open font: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    /* Create the text engine */
    engine = TTF_CreateRendererTextEngine(renderer);
    if (!engine) {
        SDL_Log("Couldn't create text engine: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    /* Create the text */
    text = TTF_CreateText(engine, font, introText, 0);
    if (!text) {
        SDL_Log("Couldn't create text: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    TTF_SetTextColor(text, 255, 255, 255, SDL_ALPHA_OPAQUE);

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
    }

    // Checks for any keyboard input (digital)
    if(event->type == SDL_EVENT_KEY_DOWN) {
        SDL_Log("%d was pressed", event->key.key);
    }

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate)
{
    Uint64 now = SDL_GetTicks();
    int w = 0, h = 0;
    int text_w = 0, text_h = 0;
    float x, y;
    const float scale = 4.0f;
    
    // Fill the background
    SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0xFF);
    /* clear the window to the draw color. */
    SDL_RenderClear(renderer);

    /* Center the text and scale it up */
    SDL_GetRenderOutputSize(renderer, &w, &h);
    SDL_SetRenderScale(renderer, scale, scale);
    TTF_GetTextSize(text, &text_w, &text_h);

    x = ((w / scale) - text_w) / 2;
    y = ((h / scale) - text_h) / 2;

    /* Draw the text */
    SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 255);
    if (shown < strlen(introText) && now - lastTick >= msPerChar) { 
        ++shown;
        lastTick = now;
        TTF_SetTextString(text, introText, shown);
    }
    TTF_DrawRendererText(text, x, y);
    SDL_RenderPresent(renderer);
    
    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    //Destroy window
    SDL_DestroyRenderer( renderer );
    renderer = nullptr;
    SDL_DestroyWindow( window );
    window = nullptr;

    //Quit SDL subsystems
    TTF_Quit();
    SDL_Quit();
}
