#pragma once
#include <SDL2/SDL.h>
#include <vector>
#include <iostream>

#include "../cpu.hpp"
#include "../memory.hpp"
#include "../command_set.hpp"
#include "../samples/basic_cpu_factory.hpp"
#include "../Memory_Loader.hpp"
#include <thread>

class GUIEmulator {
    const int WIDTH = 1920;
    const int HEIGHT = 1080;
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    uint32_t *framebuffer;
    uint32_t framebuffer_address = 0;
    CPU *cpu;
    Memory &memory;
    void cleanup() {
        if (texture) SDL_DestroyTexture(texture);
        if (renderer) SDL_DestroyRenderer(renderer);
        if (window) SDL_DestroyWindow(window);
        SDL_Quit();
    }
public:
    bool init() {
        if (SDL_Init(SDL_INIT_VIDEO) < 0) {
            std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
            return false;
        }

        window = SDL_CreateWindow("Emulator", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
        if (!window) {
            std::cerr << "Window could not be created! SDL_Error: " << SDL_GetError() << std::endl;
            return false;
        }

        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
        if (!renderer) {
            std::cerr << "Renderer could not be created! SDL_Error: " << SDL_GetError() << std::endl;
            return false;
        }

        texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
        if (!texture) {
            std::cerr << "Texture could not be created! SDL_Error: " << SDL_GetError() << std::endl;
            return false;
        }

        return true;
    }
    GUIEmulator(CPU *cpu, Memory &memory) : window(nullptr), renderer(nullptr), texture(nullptr), memory(memory) {
        framebuffer = new uint32_t[WIDTH * HEIGHT];
        this->cpu = cpu;
        if (cpu == nullptr) throw std::runtime_error("Cannot make emulator");
        framebuffer_address = memory.attach_buf(WIDTH * HEIGHT, &framebuffer);
        std::cout << "Framebuffer initialized. It's address: " << framebuffer_address << std::endl;
    }
    void run() {
        std::thread emulator_thread([&] () {
            cpu->start(0x0);
        });
        SDL_Event e;
        bool running = true;
        while (running) {
            while (SDL_PollEvent(&e)) {
                if (e.type == SDL_QUIT) {
                    running = false;
                }
            }
            updateScreen();
        }
    }
    void updateScreen() {
        SDL_UpdateTexture(texture, nullptr, framebuffer, WIDTH * sizeof(uint32_t));
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, nullptr, nullptr);
        SDL_RenderPresent(renderer);
    }
    ~GUIEmulator() {
        delete framebuffer;
        cleanup();
    }
};
