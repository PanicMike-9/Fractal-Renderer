#include <iostream>
#include <print>
#include <chrono>
#include <cmath>

#include "frames.hpp"

// multiple images with different zoom values
void generate_frames()
{
    int width {}; 
    int height {}; 
    int max_iteration {}; 
    int total_frames {};

    double base_zoom {};

    std::println("ENTER WIDTH, HEIGHT, MAX_ITERATION, BASE_ZOOM && TOTAL_FRAMES IN ORDER: ");

    // input validation
    while (true)
    {
        if(std::cin >> width >> height >> max_iteration >> base_zoom >> total_frames &&
                width > 0 && height > 0 && max_iteration > 0 && base_zoom > 0 && total_frames > 0 &&  
                width <= 5120 && height <= 5120 && max_iteration <= 5000 && total_frames <= 150)
        {
            break;
        }

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::println("** INVALID INPUT! **\n");
        std::println("** VALUES SHOULD BE **\n");
        std::println("*  WIDTH/HEIGHT:   1-5120 \n *  MAX_ITERATION:  1-1500 \n *  BASE_ZOOM:      1x-10000x  \n *  TOTAL_FRAMES:   1-150  \n");
        std::println("\nENTER WIDTH, HEIGHT, MAX_ITERATION, BASE_ZOOM && TOTAL_FRAMES IN ORDER: ");
    }

    std::println("RENDERING...");

    std::int64_t total_render_time {0};
    std::int64_t total_write_time  {0};

    auto start_anim = std::chrono::steady_clock::now();
    for (int frame = 0; frame < total_frames; ++frame)
    {
        double zoom = base_zoom * exp(0.05 * frame); // zoom by 5%

        MB fractal(width, height, max_iteration, zoom);

        auto start_render = std::chrono::steady_clock::now();
        fractal.render_fractal();
        auto end_render = std::chrono::steady_clock::now();

        // filename with index
        char filename[100];
        sprintf(filename, "frm_%04d.ppm", frame);

        auto start_write = std::chrono::steady_clock::now();
        fractal.render_color(filename);
        auto end_write = std::chrono::steady_clock::now();

        total_render_time += std::chrono::duration_cast<std::chrono::milliseconds>(end_render - start_render).count();
        total_write_time += std::chrono::duration_cast<std::chrono::milliseconds>(end_write - start_write).count();

    } 

    auto end_anim = std::chrono::steady_clock::now();

    auto duration_anim = std::chrono::duration_cast<std::chrono::milliseconds>(end_anim - start_anim).count();

    std::println("Total Animation Time Elapsed: {}ms \n Total Render Compute Time: {}ms \n Total Write Time: {} \n", duration_anim, total_render_time, total_write_time);
    std::println("RENDER COMPLETE!");
}

