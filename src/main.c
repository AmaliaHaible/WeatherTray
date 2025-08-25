/*
 * This example code creates an SDL window and renderer, and then clears the
 * window to a different color every frame, so you'll effectively get a window
 * that's smoothly fading between colors.
 *
 * This code is public domain. Feel free to use it for any purpose!
 */

#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_surface.h"
#include "SDL3/SDL_tray.h"
#include "SDL3/SDL_video.h"
#include <stdio.h>
#include <stdlib.h>
#define SDL_MAIN_USE_CALLBACKS 1 /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <SDL3_ttf/SDL_ttf.h>

#include "weather.h"

/* We will use this renderer to draw into this window every frame. */
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static TTF_Font *font = NULL;

weatherdata *currentweather;

SDL_Color BLACK = {0, 0, 0, SDL_ALPHA_OPAQUE};
SDL_Color RED = {255, 0, 0, SDL_ALPHA_OPAQUE};
SDL_Color GREEN = {0, 255, 0, SDL_ALPHA_OPAQUE};
SDL_Color BLUE = {0, 0, 255, SDL_ALPHA_OPAQUE};

SDL_Tray *tray;

void callback_quit(void *userdata, SDL_TrayEntry *invoker) {
    SDL_Event e;
    e.type = SDL_EVENT_QUIT;
    SDL_PushEvent(&e);
}

void callback_show(void *userdata, SDL_TrayEntry *invoker) {
    SDL_ShowWindow(window);
    curl_example(currentweather, 48.15, 11.73);
}

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
    SDL_SetAppMetadata("Example Renderer Clear", "1.0", "com.example.renderer-clear");

    currentweather = malloc(sizeof(weatherdata));
    curl_example(currentweather, 48.15, 11.73);
    print_data(currentweather);

    tray = SDL_CreateTray(NULL, "Tray");
    SDL_TrayMenu *menu = SDL_CreateTrayMenu(tray);
    SDL_TrayEntry *showbutton = SDL_InsertTrayEntryAt(menu, -1, "Show", SDL_TRAYENTRY_BUTTON);
    SDL_SetTrayEntryCallback(showbutton, callback_show, NULL);
    SDL_TrayEntry *quitbutton = SDL_InsertTrayEntryAt(menu, -1, "Quit", SDL_TRAYENTRY_BUTTON);

    SDL_SetTrayEntryCallback(quitbutton, callback_quit, NULL);
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("examples/renderer/clear", 640, 480, 0, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!TTF_Init()) {
        SDL_Log("Couldn't initialise SDL_ttf: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    font = TTF_OpenFont("C:/Windows/fonts/arial.ttf", 16);

    return SDL_APP_CONTINUE; /* carry on with the program! */
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    // printf("Event %x ", event->type);
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    } else if (event->type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
        // printf("Hiding Window %d, WindowState %llx\n", SDL_HideWindow(window), SDL_GetWindowFlags(window));
        // SDL_HideWindow(window);
        // return SDL_APP_CONTINUE;
        return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE; /* carry on with the program! */
}

bool drawTextAt(char *text, SDL_Color color, int cell) {
    // TODO: Allow different number of cells?
    SDL_Surface *text_surface = TTF_RenderText_Blended(font, text, strlen(text), color);
    if (text_surface) {
        SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, text_surface);
        SDL_DestroySurface(text_surface);
        int w = 0, h = 0;
        SDL_FRect dst;
        // const float scale = 1.0f;
        // int strw, strh;
        // TTF_GetStringSize(font, text, strlen(text), &strw, &strh);

        /* Center the text and scale it up */
        SDL_GetRenderOutputSize(renderer, &w, &h);
        // SDL_SetRenderScale(renderer, scale, scale);
        SDL_GetTextureSize(texture, &dst.w, &dst.h);
        int cellw = w / 2, cellh = h / 2;
        int basex = (cell % 2) * cellw;
        int basey = (cell / 2) * cellh;
        dst.x = basex + (cellw - dst.w) / 2;
        dst.y = basey + cellh - dst.h * 2;
        // dst.x = ((w / scale) - dst.w) / 4;
        // dst.y = ((h / scale) - dst.h) / 2;

        /* Draw the text */
        SDL_RenderTexture(renderer, texture, NULL, &dst);
        return true;
    }
    return false;
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate) {
    SDL_SetRenderDrawColorFloat(renderer, 1.0, 0.0, 1.0, SDL_ALPHA_OPAQUE_FLOAT); /* new color, full alpha. */

    /* clear the window to the draw color. */
    SDL_RenderClear(renderer);
    int maxw, maxy;
    SDL_GetRenderOutputSize(renderer, &maxw, &maxy);
    int xoffset = 10;

    char buf[100];
    snprintf(buf, 100, "Current Temp: %.2f°C", currentweather->current.temp);
    drawTextAt(buf, BLACK, 0);
    snprintf(buf, 100, "Temp in 1 hour: %.2f°C", currentweather->in1hour.temp);
    drawTextAt(buf, BLACK, 1);
    snprintf(buf, 100, "Temp in 2 hour: %.2f°C", currentweather->in2hour.temp);
    drawTextAt(buf, BLACK, 2);
    snprintf(buf, 100, "Temp in 3 hour: %.2f°C", currentweather->in3hour.temp);
    drawTextAt(buf, BLACK, 3);

    /* put the newly-cleared rendering on the screen. */
    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE; /* carry on with the program! */
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result) { /* SDL will clean up the window/renderer for us. */
    SDL_DestroyTray(tray);
    if (font)
        TTF_CloseFont(font);
    TTF_Quit();
}
