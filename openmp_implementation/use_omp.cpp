#include "use_omp.h"
#include <iostream>
#include <cstdlib>  // For system("mkdir -p output")

UseOmpHeatDiffusion::UseOmpHeatDiffusion(int w, int h, double rate)
    : HeatDiffusionBase(w, h, rate), temperature(w * h, 20.0), nextTemperature(w * h, 20.0) {  // call base class constructor
    
    initializeGrid();  
}

/** 
 * @brief Initialise the temperature grid for heat diffusion simulation. The central 5x5 elements of the temperature grid will be of temperature 100 while the rest are 20
*/
void UseOmpHeatDiffusion::initializeGrid() {
    int centerX = width / 2, centerY = height / 2;
    for (int y = centerY - 3; y <= centerY + 3; ++y) {
        int rowOffset = y * width;
        for (int x = centerX - 3; x <= centerX + 3; ++x) {
            if (y >= 0 && y < height && x >= 0 && x < width) {
                temperature[rowOffset + x] = 100.0;
            }
        }
    }
}

/** 
 * @brief Update the temperature grid according to the heat diffusion update rule using OpenMP. This update function utilises the fully optimised method from the single_thread_optimisations folder and runs the implementation using OpenMP by setting the number of threads to use
*/
void UseOmpHeatDiffusion::update() {
    double*  temp = temperature.data(); // pointers
    double*  nextTemp = nextTemperature.data();
    omp_set_num_threads(8); // set number of threads
    #pragma omp parallel for collapse(2) // directive to define a parallel for loop region using the collapse clause

    for (int y = 1; y < height - 1; ++y) {
        int row = y * width; // hoisting
        int rowAbove = (y - 1) * width;
        int rowBelow = (y + 1) * width;

        for (int x = 1; x < width - 1; x += 2) {  // loop unroll by 2
            double laplacian1 =
                temp[rowBelow + x] + temp[rowAbove + x] +
                temp[row + (x + 1)] + temp[row + (x - 1)] -
                4 * temp[row + x];

            double laplacian2 =
                temp[rowBelow + (x + 1)] + temp[rowAbove + (x + 1)] +
                temp[row + (x + 2)] + temp[row + x] -
                4 * temp[row + (x + 1)];

            nextTemp[row + x] = temp[row + x] + diffusionRate * laplacian1;
            nextTemp[row + (x + 1)] = temp[row + (x + 1)] + diffusionRate * laplacian2;
        }
    }
    std::swap(temperature, nextTemperature);
}

/** 
 * @brief Save the temperature grid to a .txt file. Makes the output directory if it does not already exist and outputs the temperature grid for each \frameNumber as a .txt file 
* @param frameNumber The current frame number in the simulation
*/
void UseOmpHeatDiffusion::saveFrame(int frameNumber) {
    system("mkdir -p ./omp_sim_outputs/");
    std::string filename = "./omp_sim_outputs/frame_" + std::to_string(frameNumber) + ".txt";
    std::ofstream outFile(filename);

    if (outFile.is_open()) {
        for (int y = 0; y < height; ++y) {
            int rowOffset = y * width;
            for (int x = 0; x < width; ++x) {
                outFile << temperature[rowOffset + x] << " ";
            }
            outFile << "\n";
        }
        outFile.close();
    }
}
