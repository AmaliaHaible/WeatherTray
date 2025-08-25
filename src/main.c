#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>


#include "SDL3/SDL_blendmode.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_surface.h"
#include "SDL3/SDL_tray.h"
#include "SDL3/SDL_video.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#define SDL_MAIN_USE_CALLBACKS 1 /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>

#include "weather.h"

static float LAT = 48.15;
static float LON = 11.73;

/* We will use this renderer to draw into this window every frame. */
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static TTF_Font *font16 = NULL;
static TTF_Font *font24 = NULL;

weatherdata *currentweather;
SDL_Texture *wmo_images[100];

SDL_Color BLACK = {0, 0, 0, SDL_ALPHA_OPAQUE};
SDL_Color FG = {199, 205, 217, 255};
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
    SDL_RestoreWindow(window);
    SDL_ShowWindow(window);
    get_weather_data(currentweather, LAT, LON);
}

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
    SDL_SetAppMetadata("Weather", "1.0", "AmyWeather");

    currentweather = malloc(sizeof(weatherdata));
    get_weather_data(currentweather, LAT, LON);
    // print_data(currentweather);

    SDL_Surface* trayicon = IMG_Load("assets/partly-cloudy.png");
    // SDL_Log("%p", trayicon);
    tray = SDL_CreateTray(trayicon, "Weather");
    SDL_TrayMenu *menu = SDL_CreateTrayMenu(tray);
    SDL_TrayEntry *showbutton = SDL_InsertTrayEntryAt(menu, -1, "Show", SDL_TRAYENTRY_BUTTON);
    SDL_SetTrayEntryCallback(showbutton, callback_show, NULL);
    SDL_TrayEntry *quitbutton = SDL_InsertTrayEntryAt(menu, -1, "Quit", SDL_TRAYENTRY_BUTTON);

    SDL_SetTrayEntryCallback(quitbutton, callback_quit, NULL);
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("Weather", 480, 360, SDL_WINDOW_TRANSPARENT, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderVSync(renderer, 1);
    SDL_SetWindowIcon(window, trayicon);
    // SDL_SetWindowOpacity(window, 0.5);

    wmo_images[0] = IMG_LoadTexture(renderer, "assets/clear.png");
    wmo_images[1] = IMG_LoadTexture(renderer, "assets/mostly-clear.png");
    wmo_images[2] = IMG_LoadTexture(renderer, "assets/partly-cloudy.png");
    wmo_images[3] = IMG_LoadTexture(renderer, "assets/overcast.png");
    wmo_images[45] = IMG_LoadTexture(renderer, "assets/fog.png");
    wmo_images[48] = IMG_LoadTexture(renderer, "assets/rime-fog.png");
    wmo_images[51] = IMG_LoadTexture(renderer, "assets/light-drizzle.png");
    wmo_images[53] = IMG_LoadTexture(renderer, "assets/moderate-drizzle.png");
    wmo_images[55] = IMG_LoadTexture(renderer, "assets/dense-drizzle.png");
    wmo_images[56] = IMG_LoadTexture(renderer, "assets/light-freezing-drizzle.png");
    wmo_images[57] = IMG_LoadTexture(renderer, "assets/dense-freezing-drizzle.png");
    wmo_images[61] = IMG_LoadTexture(renderer, "assets/light-rain.png");
    wmo_images[63] = IMG_LoadTexture(renderer, "assets/moderate-rain.png");
    wmo_images[65] = IMG_LoadTexture(renderer, "assets/heavy-rain.png");
    wmo_images[66] = IMG_LoadTexture(renderer, "assets/light-freezing-rain.png");
    wmo_images[67] = IMG_LoadTexture(renderer, "assets/heavy-freezing-rain.png");
    wmo_images[71] = IMG_LoadTexture(renderer, "assets/light-snowfall.png");
    wmo_images[73] = IMG_LoadTexture(renderer, "assets/moderate-snowfall.png");
    wmo_images[75] = IMG_LoadTexture(renderer, "assets/heavy-snowfall.png");
    wmo_images[77] = IMG_LoadTexture(renderer, "assets/snowflake.png");
    wmo_images[80] = IMG_LoadTexture(renderer, "assets/light-rain.png");
    wmo_images[81] = IMG_LoadTexture(renderer, "assets/moderate-rain.png");
    wmo_images[82] = IMG_LoadTexture(renderer, "assets/heavy-rain.png");
    wmo_images[85] = IMG_LoadTexture(renderer, "assets/slight-snowfall.png");
    wmo_images[86] = IMG_LoadTexture(renderer, "assets/heavy-snowfall.png");
    wmo_images[95] = IMG_LoadTexture(renderer, "assets/thunderstorm.png");
    wmo_images[96] = IMG_LoadTexture(renderer, "assets/thunderstorm-with-hail.png");
    wmo_images[99] = IMG_LoadTexture(renderer, "assets/thunderstorm-with-hail.png");

    if (!TTF_Init()) {
        SDL_Log("Couldn't initialise SDL_ttf: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    font16 = TTF_OpenFont("C:/Windows/fonts/arial.ttf", 16);
    font24 = TTF_OpenFont("C:/Windows/fonts/arial.ttf", 24);

    return SDL_APP_CONTINUE; /* carry on with the program! */
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    // printf("Event %x ", event->type);
    if (event->type == SDL_EVENT_QUIT || event->type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
        // printf("Closing window");
        return SDL_APP_SUCCESS;
    } else if (event->type == SDL_EVENT_WINDOW_FOCUS_LOST) {
        // printf("Hiding Window %d, WindowState %llx\n", SDL_HideWindow(window), SDL_GetWindowFlags(window));
        SDL_HideWindow(window);
        return SDL_APP_CONTINUE;
        // return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE; /* carry on with the program! */
}

bool drawTextCenteredAt(TTF_Font *font, char *text, SDL_Color color, float x, float y) {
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
        // int cellw = w / 2, cellh = h / 2;
        // int basex = (cell % 2) * cellw;
        // int basey = (cell / 2) * cellh;
        dst.x = floorf(x - dst.w / 2);
        dst.y = floorf(y);

        /* Draw the text */
        SDL_RenderTexture(renderer, texture, NULL, &dst);
        SDL_DestroyTexture(texture); //TODO: xd
        return true;
    }
    return false;
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate) {
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    // SDL_SetRenderDrawColorFloat(renderer, 0.2, 0.2, 0.2, 1);
    SDL_SetRenderDrawColor(renderer, 35, 40, 49, 255);

    SDL_RenderClear(renderer);
    int maxw, maxh;
    SDL_GetRenderOutputSize(renderer, &maxw, &maxh);
    int cellw = maxw / 2, cellh = maxh / 2;

    SDL_SetRenderDrawColorFloat(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE_FLOAT); /* new color, full alpha. */
    SDL_SetRenderDrawColor(renderer, 199, 205, 217, 255);
    int barriersize = 3;
    SDL_FRect vbarrier = {cellw - barriersize, 0, barriersize * 2, maxh};
    SDL_RenderFillRect(renderer, &vbarrier);
    SDL_FRect hbarrier = {0, cellh - barriersize, maxw, barriersize * 2};
    SDL_RenderFillRect(renderer, &hbarrier);

    char buf[100];
    snprintf(buf, 100, "Temperature: %.2f°C", currentweather->current.temp);
    drawTextCenteredAt(font16, buf, FG, 0.5 * cellw, 0.75 * cellh);
    snprintf(buf, 100, "Temperature: %.2f°C", currentweather->in1hour.temp);
    drawTextCenteredAt(font16, buf, FG, 1.5 * cellw, 0.75 * cellh);
    snprintf(buf, 100, "Temperature: %.2f°C", currentweather->in2hour.temp);
    drawTextCenteredAt(font16, buf, FG, 0.5 * cellw, 1.75 * cellh);
    snprintf(buf, 100, "Temperature: %.2f°C", currentweather->in3hour.temp);
    drawTextCenteredAt(font16, buf, FG, 1.5 * cellw, 1.75 * cellh);

    snprintf(buf, 100, "Precipitation Probability: %d%%", currentweather->current.precipitation_probability);
    drawTextCenteredAt(font16, buf, FG, 0.5 * cellw, 0.85 * cellh);
    snprintf(buf, 100, "Precipitation Probability: %d%%", currentweather->in1hour.precipitation_probability);
    drawTextCenteredAt(font16, buf, FG, 1.5 * cellw, 0.85 * cellh);
    snprintf(buf, 100, "Precipitation Probability: %d%%", currentweather->in2hour.precipitation_probability);
    drawTextCenteredAt(font16, buf, FG, 0.5 * cellw, 1.85 * cellh);
    snprintf(buf, 100, "Precipitation Probability: %d%%", currentweather->in3hour.precipitation_probability);
    drawTextCenteredAt(font16, buf, FG, 1.5 * cellw, 1.85 * cellh);

    drawTextCenteredAt(font24, currentweather->current.isotime + 11, FG, 0.5 * cellw, 0.05 * cellh);
    drawTextCenteredAt(font24, currentweather->in1hour.isotime + 11, FG, 1.5 * cellw, 0.05 * cellh);
    drawTextCenteredAt(font24, currentweather->in2hour.isotime + 11, FG, 0.5 * cellw, 1.05 * cellh);
    drawTextCenteredAt(font24, currentweather->in3hour.isotime + 11, FG, 1.5 * cellw, 1.05 * cellh);

    float scale = 0.4;
    float img_size = cellw * scale;
    float xoffset = (cellw - img_size) / 2.0, yoffset = (cellh - img_size) / 2.1; // intentional since my text on top is different from bottom

    SDL_FRect img1 = {xoffset, yoffset, img_size, img_size};
    SDL_FRect img2 = {xoffset + cellw, yoffset, img_size, img_size};
    SDL_FRect img3 = {xoffset, yoffset + cellh, img_size, img_size};
    SDL_FRect img4 = {xoffset + cellw, yoffset + cellh, img_size, img_size};
    // SDL_SetTextureBlendMode(wmo_images[currentweather->current.weather_code], SDL_BLENDMODE_BLEND_PREMULTIPLIED);
    // SDL_SetTextureBlendMode(wmo_images[currentweather->in1hour.weather_code], SDL_BLENDMODE_BLEND_PREMULTIPLIED);
    // SDL_SetTextureBlendMode(wmo_images[currentweather->in2hour.weather_code], SDL_BLENDMODE_BLEND_PREMULTIPLIED);
    // SDL_SetTextureBlendMode(wmo_images[currentweather->in3hour.weather_code], SDL_BLENDMODE_BLEND_PREMULTIPLIED);
    SDL_RenderTexture(renderer, wmo_images[currentweather->current.weather_code], NULL, &img1);
    SDL_RenderTexture(renderer, wmo_images[currentweather->in1hour.weather_code], NULL, &img2);
    SDL_RenderTexture(renderer, wmo_images[currentweather->in2hour.weather_code], NULL, &img3);
    SDL_RenderTexture(renderer, wmo_images[currentweather->in3hour.weather_code], NULL, &img4);

    /* put the newly-cleared rendering on the screen. */
    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE; /* carry on with the program! */
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result) { /* SDL will clean up the window/renderer for us. */
    SDL_DestroyTray(tray);
    if (font16)
        TTF_CloseFont(font16);
    if (font24)
        TTF_CloseFont(font24);
    TTF_Quit();
    _CrtSetReportMode( _CRT_WARN, _CRTDBG_MODE_FILE );
    _CrtDumpMemoryLeaks();
}
