#include "array_structure_method.h"
#include <iostream>
#include <cstdlib>  // For system("mkdir -p output")

ArrayHeatDiffusion::ArrayHeatDiffusion(int w, int h, double rate)
    : HeatDiffusionBase(w, h, rate) {  // call base class constructor
        
    for (auto& row : temperature) { // slightly different way to initialise with 20s as it is an array
        row.fill(20.0);
    }
    nextTemperature = temperature; 
    initializeGrid();  
}

/** 
 * @brief Initialise the temperature grid for heat diffusion simulation. The central 5x5 elements of the temperature grid will be of temperature 100 while the rest are 20
*/
void ArrayHeatDiffusion::initializeGrid() {
    int centerX = width / 2, centerY = height / 2;
    for (int y = centerY - 3; y <= centerY + 3; y++) {
        for (int x = centerX - 3; x <= centerX + 3; x++) {
            if (y >= 0 && y < height && x >= 0 && x < width) {
                temperature[y][x] = 100.0;
            }
        }
    }
}

/** 
 * @brief Update the temperature grid according to the heat diffusion update rule. This update function utilises the following optimisation methods: 1) using an array of arrays for contiguous memory access
*/
void ArrayHeatDiffusion::update() {
    for (int y = 1; y < height - 1; y++) {
        for (int x = 1; x < width - 1; x++) {
            double laplacian =
                temperature[y+1][x] + temperature[y-1][x] +
                temperature[y][x+1] + temperature[y][x-1] -
                4 * temperature[y][x];

            nextTemperature[y][x] = temperature[y][x] + diffusionRate * laplacian;
        }
    }
    temperature.swap(nextTemperature);

}

/** 
 * @brief Save the temperature grid to a .txt file. Makes the output directory if it does not already exist and outputs the temperature grid for each \frameNumber as a .txt file 
* @param frameNumber The current frame number in the simulation
*/
void ArrayHeatDiffusion::saveFrame(int frameNumber) {
    system("mkdir -p ./sim_outputs/output_array");
    std::string filename = "./sim_outputs/output_array/frame_" + std::to_string(frameNumber) + ".txt";
    std::ofstream outFile(filename);

    if (outFile.is_open()) {
        for (const auto& row : temperature) {
            for (const auto& temp : row) {
                outFile << temp << " ";
            }
            outFile << "\n";
        }
        outFile.close();
    }
}