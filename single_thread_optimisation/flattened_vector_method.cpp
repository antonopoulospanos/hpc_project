#include "flattened_vector_method.h"
#include <iostream>
#include <cstdlib>  // For system("mkdir -p output")

FlatVectorHeatDiffusion::FlatVectorHeatDiffusion(int w, int h, double rate)
    : HeatDiffusionBase(w, h, rate), temperature(w * h, 20.0), nextTemperature(w * h, 20.0) {  // call base class constructor
    
    initializeGrid();  
}

/** 
 * @brief Initialise the temperature grid for heat diffusion simulation. The central 5x5 elements of the temperature grid will be of temperature 100 while the rest are 20
*/
void FlatVectorHeatDiffusion::initializeGrid() {
    int centerX = width / 2, centerY = height / 2;
    for (int y = centerY - 3; y <= centerY + 3; y++) {
        for (int x = centerX - 3; x <= centerX + 3; x++) {
            if (y >= 0 && y < height && x >= 0 && x < width) {
                temperature[y * width + x] = 100.0;
            }
        }
    }
}

/** 
 * @brief Update the temperature grid according to the heat diffusion update rule. This update function utilises the following optimisation methods: 1) using a flattened vector for contiguous memory access. 
*/
void FlatVectorHeatDiffusion::update() {
    for (int y = 1; y < height - 1; ++y) {
        for (int x = 1; x < width - 1; ++x) {
            double laplacian =
                temperature[(y+1) * width + x] + temperature[(y-1) * width + x] +
                temperature[y * width + (x+1)] + temperature[y * width + (x-1)] -
                4 * temperature[y * width + x]; // note the indexing since it is a flattened vector, we move in multiples of the grid width when going between 'rows'

            nextTemperature[y * width + x] = temperature[y * width + x] + diffusionRate * laplacian;
        }
    }
    temperature.swap(nextTemperature);
}

/** 
 * @brief Save the temperature grid to a .txt file. Makes the output directory if it does not already exist and outputs the temperature grid for each \frameNumber as a .txt file 
* @param frameNumber The current frame number in the simulation
*/
void FlatVectorHeatDiffusion::saveFrame(int frameNumber) {
    system("mkdir -p ./sim_outputs/output_flat_vec");
    std::string filename = "./sim_outputs/output_flat_vec/frame_" + std::to_string(frameNumber) + ".txt";
    std::ofstream outFile(filename);

    if (outFile.is_open()) {
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                outFile << temperature[y * width + x] << " ";
            }
            outFile << "\n";
        }
        outFile.close();
    }
}