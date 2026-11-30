#pragma once

#include <SDL3/SDL.h>
#include <stdio.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "softwarerenderer.h"
#include "drawsamples.h"

#define INITIAL_WINDOW_WIDTH 1920
#define INITIAL_WINDOW_HEIGHT 1080

void DisplayTimeAndOptions(const float deltaTime, SDL_Renderer** rendererPtr, SDL_Surface* frameBuffer)
{
    SDL_SetRenderDrawColor(*rendererPtr, 60, 60, 60, 255);
    SDL_SetRenderScale(*rendererPtr, 2.0f, 2.0f);
    SDL_RenderDebugTextFormat(*rendererPtr, 20, 10, "Frame time: %.0fms (%d FPS)", deltaTime, (int)(1000.0f / deltaTime));
    SDL_RenderDebugTextFormat(*rendererPtr, 20, 20, "Resolution: %d x %d", frameBuffer->w, frameBuffer->h);
    SDL_SetRenderScale(*rendererPtr, 1.5f, 1.5f);
    SDL_RenderDebugTextFormat(*rendererPtr, 28, 45, renderingSettingsMSAAx4 ? "\"M\" to disable MSAAx4" : "\"M\" to enable MSAAx4");
    SDL_RenderDebugTextFormat(*rendererPtr, 28, 60, renderingSettingsMultithreading ? "\"T\" to disable multihreading" : "\"T\" to enable multihreading");
    SDL_RenderDebugTextFormat(*rendererPtr, 28, 75, renderingSettingsTexturing ? "\"X\" to disable textures" : "\"X\" to enable textures");
    SDL_RenderDebugTextFormat(*rendererPtr, 28, 90, renderingSettingsLighting ? "\"L\" to disable lighting" : "\"L\" to enable lighting");
    SDL_RenderDebugTextFormat(*rendererPtr, 28, 105, "1 - 6 to draw a different sample");
}

int SetupSDLWindowAndRenderer(SDL_Window** windowPtr, SDL_Renderer** rendererPtr, InputState* inputState)
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("Software Rasterizer", INITIAL_WINDOW_WIDTH, INITIAL_WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, windowPtr, rendererPtr)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderLogicalPresentation(*rendererPtr, INITIAL_WINDOW_WIDTH, INITIAL_WINDOW_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    SDL_SetRenderDrawColor(*rendererPtr, 10, 10, 10, 255);

    inputState->mouseWheelZoom = 1.0f;
    inputState->mouseWheelZoomStep = 0.05f;
    inputState->mouseDisplacementX = 0.0f;
    inputState->mouseDisplacementY = 0.0f;
    inputState->mouseDisplacementStep = 0.01f;
    inputState->mouseAngularDisplacementX = 0.0f;
    inputState->mouseAngularDisplacementY = 0.0f;
    inputState->mouseAngularDisplacementStep = 0.005f;
    inputState->mouseIsDragging = false;
    inputState->mouseAllowDragging = false;
    inputState->mouseAllowAngularDragging = false;

    return 0;
}

int MainLoop(SDL_Window* window, SDL_Renderer* renderer, InputState* inputState)
{
    SDL_Surface* frameBuffer = NULL;
    SDL_Texture* frameBufferUpload = NULL;
    uint32_t* depthBuffer = NULL;
    float3* msaaColorBuffer = NULL;
    uint32_t* msaaDepthBuffer = NULL;
    int frameBufferWidth = INITIAL_WINDOW_WIDTH;
    int frameBufferHeight = INITIAL_WINDOW_HEIGHT;
    uint32_t sampleIndex = 0;

    float4 clearColor = { 0.7f, 0.7f, 0.7f, 1.0f };

    float lastFrame = 0.0f;
    float currentFrame = (float)SDL_GetTicks();
    bool running = true;
    while (running)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_EVENT_QUIT:
            case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            case SDL_EVENT_WINDOW_DESTROYED:
                running = false;
                break;
            case SDL_EVENT_WINDOW_RESIZED:
                if (frameBuffer)
                {
                    SDL_DestroySurface(frameBuffer);
                    SDL_DestroyTexture(frameBufferUpload);
                    free(depthBuffer);
                    free(msaaColorBuffer);
                    free(msaaDepthBuffer);
                    frameBuffer = NULL;
                    frameBufferUpload = NULL;
                    depthBuffer = NULL;
                    msaaColorBuffer = NULL;
                    msaaDepthBuffer = NULL;
                    frameBufferWidth = event.window.data1;
                    frameBufferHeight = event.window.data2;
                }
                break;
            case SDL_EVENT_KEY_DOWN:
                if (event.key.scancode == SDL_SCANCODE_T)
                {
                    renderingSettingsMultithreading = !renderingSettingsMultithreading;
                }
                if (event.key.scancode == SDL_SCANCODE_M)
                {
                    renderingSettingsMSAAx4 = !renderingSettingsMSAAx4;
                }
                if (event.key.scancode == SDL_SCANCODE_X)
                {
                    renderingSettingsTexturing = !renderingSettingsTexturing;
                }
                if (event.key.scancode == SDL_SCANCODE_L)
                {
                    renderingSettingsLighting = !renderingSettingsLighting;
                }
                if (event.key.scancode >= SDL_SCANCODE_1 && event.key.scancode <= SDL_SCANCODE_0)
                {
                    sampleIndex = (event.key.scancode - SDL_SCANCODE_1);
                }
                if (event.key.scancode == SDL_SCANCODE_LCTRL)
                {
                    inputState->mouseAllowDragging = true;
                }
                if (event.key.scancode == SDL_SCANCODE_LALT)
                {
                    inputState->mouseAllowAngularDragging = true;
                }
                break;
            case SDL_EVENT_KEY_UP:
                if (event.key.scancode == SDL_SCANCODE_LCTRL)
                {
                    inputState->mouseAllowDragging = false;
                }
                if (event.key.scancode == SDL_SCANCODE_LALT)
                {
                    inputState->mouseAllowAngularDragging = false;
                }
                break;
            case SDL_EVENT_MOUSE_BUTTON_DOWN:
                inputState->mouseIsDragging = true;
                break;
            case SDL_EVENT_MOUSE_BUTTON_UP:
                inputState->mouseIsDragging = false;
                break;
            case SDL_EVENT_MOUSE_MOTION:
                if (inputState->mouseAllowDragging)
                {
                    inputState->mouseDisplacementX += (event.motion.xrel * inputState->mouseDisplacementStep);
                    inputState->mouseDisplacementY += -(event.motion.yrel * inputState->mouseDisplacementStep);
                }
                if (inputState->mouseAllowAngularDragging)
                {
                    inputState->mouseAngularDisplacementX += (event.motion.xrel * inputState->mouseAngularDisplacementStep);
                    inputState->mouseAngularDisplacementY += (event.motion.yrel * inputState->mouseAngularDisplacementStep);
                }
                break;
            case SDL_EVENT_MOUSE_WHEEL:
                float wheelDirectionFlipped = 1.0f;
                if (event.wheel.direction == SDL_MOUSEWHEEL_FLIPPED)
                {
                    wheelDirectionFlipped = -1.0f;
                }
                float newWheelZoom = inputState->mouseWheelZoom + (float)event.wheel.integer_y * inputState->mouseWheelZoomStep * wheelDirectionFlipped;
                inputState->mouseWheelZoom = maxF(newWheelZoom, 0.1f);
                break;
            }

        }

        if (frameBuffer == NULL)
        {
            frameBuffer = SDL_CreateSurface(frameBufferWidth, frameBufferHeight, SDL_PIXELFORMAT_RGBA32);
            SDL_SetSurfaceBlendMode(frameBuffer, SDL_BLENDMODE_NONE);
        }

        if (frameBufferUpload == NULL)
        {
            frameBufferUpload = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING, frameBufferWidth, frameBufferHeight);
        }

        if (depthBuffer == NULL)
        {
            depthBuffer = (uint32_t*)malloc(sizeof(uint32_t) * frameBufferWidth * frameBufferHeight);
        }

        if (renderingSettingsMSAAx4 && (msaaColorBuffer == NULL))
        {
            msaaColorBuffer = (float3*)malloc(sizeof(float3) * MSAA4_SAMPLE_COUNT * frameBufferWidth * frameBufferHeight);
        }

        if (renderingSettingsMSAAx4 && (msaaDepthBuffer == NULL))
        {
            msaaDepthBuffer = (uint32_t*)malloc(sizeof(uint32_t) * MSAA4_SAMPLE_COUNT * frameBufferWidth * frameBufferHeight);
        }

        if (frameBuffer == NULL || frameBufferUpload == NULL || depthBuffer == NULL || (renderingSettingsMSAAx4 && (msaaColorBuffer == NULL || msaaDepthBuffer == NULL)))
        {
            SDL_Log("Frame buffer could not be setup properly, closing app \n");
            running = false;
            return SDL_APP_FAILURE;
        }

        FrameBuffer softwareRendererFrameBuffer;
        softwareRendererFrameBuffer.colorBuffer = (uintColor*)frameBuffer->pixels;
        softwareRendererFrameBuffer.imageWidth = frameBufferWidth;
        softwareRendererFrameBuffer.imageHeight = frameBufferHeight;
        softwareRendererFrameBuffer.depthBuffer = depthBuffer;
        softwareRendererFrameBuffer.msaaSampleColors = msaaColorBuffer;
        softwareRendererFrameBuffer.msaaSampleDepths = msaaDepthBuffer;

        Viewport viewport;
        viewport.viewMinX = 0;
        viewport.viewMaxX = frameBufferWidth;
        viewport.viewMinY = 0;
        viewport.viewMaxY = frameBufferHeight;
        viewport.width = viewport.viewMaxX - viewport.viewMinX;
        viewport.height = viewport.viewMaxY - viewport.viewMinY;

        FastWhiteColorClear(&softwareRendererFrameBuffer);
        DepthClear(&softwareRendererFrameBuffer);
        if (renderingSettingsMSAAx4)
        {
            MSAASampleClear(&softwareRendererFrameBuffer);
        }

        float mouseX, mouseY;
        SDL_GetMouseState(&mouseX, &mouseY);

        lastFrame = currentFrame;
        currentFrame = (float)SDL_GetTicks();
        float deltaTime = (currentFrame - lastFrame);

        // Clear before rendering
        SDL_RenderClear(renderer);

        // Draw functions can be found in drawsamples.h
        DrawSample(&softwareRendererFrameBuffer, &viewport, inputState, mouseX, mouseY, currentFrame * 0.001f, sampleIndex);

        if (renderingSettingsMSAAx4)
        {
            if (renderingSettingsMultithreading)
            {
                uint32_t threadMask = NUM_THREADS_X - 1;
                uint32_t threadShift = (uint32_t)log2f(NUM_THREADS_X);
                #pragma omp parallel num_threads(NUM_THREADS)
                {
                    int threadIndex = omp_get_thread_num();

                    Viewport threadViewportRect = GetThreadViewportRect(&viewport, threadIndex, threadMask, threadShift);
                    ResolveMSAASamplesMultiThreaded(&softwareRendererFrameBuffer, &threadViewportRect);
                }

            }
            else
            {
                ResolveMSAASamples(&softwareRendererFrameBuffer);
            }
        }

        SDL_UpdateTexture(frameBufferUpload, NULL, frameBuffer->pixels, frameBuffer->pitch);

        SDL_RenderTexture(renderer, frameBufferUpload, NULL, NULL);
        DisplayTimeAndOptions(deltaTime, &renderer, frameBuffer);

        SDL_RenderPresent(renderer);
    }

    return 0;
}

int RunSoftwareRasterizer()
{
    SDL_Window* window = NULL;
    SDL_Renderer* renderer = NULL;
    InputState inputState;

    if (SetupSDLWindowAndRenderer(&window, &renderer, &inputState) > 0)
    {
        return SDL_APP_FAILURE;
    }
    
    int status = MainLoop(window, renderer, &inputState);

    if (status == SDL_APP_FAILURE)
    {
        printf("Error during main loop \n");
    }

    // Wrap up and quit
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    // Releasing allocated memory for meshes loaded from files
    ReleaseLoadedMeshes();

    return status;
}

int main(int argc, char* argv[])
{
    RunSoftwareRasterizer();
    return 0;
}