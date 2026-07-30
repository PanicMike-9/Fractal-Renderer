#include <iostream>
#include <chrono>
#include <cmath>

#include "frames.hpp"

// multiple images with different zoom values
void generate_frames()
{
    int width; 
    int height; 
    int max_iteration; 
    int total_frames;

    double base_zoom;

    std::cout << "ENTER WIDTH, HEIGHT, MAX_ITERATION, BASE_ZOOM && TOTAL_FRAMES IN ORDER: ";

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
        std::cout  << "** INVALID INPUT! **\n"  
                   << "** VALUES SHOULD BE **\n"
                   << "*  WIDTH/HEIGHT:   1-5120 \n"
                   << "*  MAX_ITERATION:  1-1500 \n"
                   << "*  BASE_ZOOM:      1x-10000x  \n"
                   << "*  TOTAL_FRAMES:   1-150  \n";
        std::cout << "\nENTER WIDTH, HEIGHT, MAX_ITERATION, BASE_ZOOM && TOTAL_FRAMES IN ORDER: ";
    }

    std::cout << "Working... \n";

    long long total_render_ms {0};
    long long total_write_ms {0};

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

        total_render_ms += std::chrono::duration_cast<std::chrono::milliseconds>(end_render - start_render).count();
        total_write_ms += std::chrono::duration_cast<std::chrono::milliseconds>(end_write - start_write).count();

    } 

    auto end_anim = std::chrono::steady_clock::now();

    auto duration_anim = std::chrono::duration_cast<std::chrono::milliseconds>(end_anim - start_anim).count();

    std::cout << "Total Animation Time Elapsed: " << duration_anim << "ms \n"
              << "Total Render Compute Time   : " << total_render_ms << "ms \n"
              << "Total Write Time            : "  << total_write_ms << "ms \n";

    std::cout << "Render Complete! \n";
}

