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
char welcomeText[] = "What's your name?\n";
size_t shown;

// Whether or not the player pressed the button
bool pressed = false;

// Window size constants
const int WIDTH = 1280;
const int HEIGHT = 960;

// Text Input 
bool text_input_complete = false;
char text_input[1024] = { 0 };
const SDL_FRect textfield = { HEIGHT / 2, WIDTH / 2, HEIGHT / 4, WIDTH / 4 };
SDL_Rect area = { textfield.x, textfield.y, textfield.w, textfield.h };
int cursor = 0;

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    SDL_SetTextInputArea(window, &area, cursor);
    SDL_StartTextInput(window);
    /* Create the window and the logical presentation 8 */
    if (!SDL_CreateWindowAndRenderer("The Bookmaker's Apprentice", WIDTH, HEIGHT, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_SetRenderLogicalPresentation(renderer, WIDTH, HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);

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
    font = TTF_OpenFont("../fonts/PressStart2P-Regular.ttf", 12.0);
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

    /*
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS; 
    }
    */

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate)
{
    int i = 0;
    while (!text_input_complete) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            // User has pressed a key?
            if (e.type == SDL_EVENT_KEY_DOWN) {
                SDL_Log("Presed a key\n");
                // The key pressed was Escape or Return?
                if (e.key.key == SDLK_ESCAPE || e.key.key == SDLK_RETURN) {
                    SDL_StopTextInput(window);
                    text_input_complete = true;
                }
                /*
                text_input[i] = SDL_GetKeyFromScancode(e.key.scancode, e.key.mod, false);
                ++i;
                SDL_Log("text_input %s", text_input);
                */
                // Handle arrow keys, etc.
            } else if (e.type == SDL_EVENT_TEXT_INPUT) {
                SDL_strlcat(text_input, e.text.text, sizeof(text_input));
            }
            // Render the text, adjusting cursor to the offset in pixels from the left edge of the textfield
            // TTF_SetTextString(text, text_input, 0);

            // Update the text input area, adjusting the cusor so IME UI shows up at the correct location.
        }
        SDL_SetTextInputArea(window, &area, cursor);
    }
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
    
    /*
    if (pressed == false) {
        TTF_SetTextString(text, introText, shown);
    }
    else {
        TTF_SetTextString(text, welcomeText, 0);
    }
    */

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
