#include "use_mpi.h"
#include <iostream>
#include <cstdlib>  // For system("mkdir -p output")

UseMPIHeatDiffusion::UseMPIHeatDiffusion(int w, int h, double rate)
    : HeatDiffusionBase(w, h, rate), temperature(w * h, 20.0), nextTemperature(w * h, 20.0) {  // call base class constructor
    
    initializeGrid();  
}

/** 
 * @brief Initialise the temperature grid for heat diffusion simulation. The central 5x5 elements of the temperature grid will be of temperature 100 while the rest are 20
*/
void UseMPIHeatDiffusion::initializeGrid() {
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
 * @brief Update the temperature grid according to the heat diffusion update rule using MPI. This update function utilises the fully optimised method from the single_thread_optimisations folder and runs the implementation using MPI and correspondingly performing domain decomposition
* @param rank The rank of the process
* @param nranks The number of ranks in total
*/
void UseMPIHeatDiffusion::update(int rank, int nranks) {
    double* temp = temperature.data(); // pointers
    double* nextTemp = nextTemperature.data();

    int vertical_extent = height / nranks;
    int start_row = rank * vertical_extent; // compute start row for each rank
    int end_row = start_row + vertical_extent; // compute end row for each rank

    // Exchange boundary rows with neighbor ranks
    if (rank > 0) {
        MPI_Sendrecv(&temp[start_row * width], width, MPI_DOUBLE, rank - 1, 0,
                     &temp[(start_row - 1) * width], width, MPI_DOUBLE, rank - 1, 0,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }
    if (rank < nranks - 1) {
        MPI_Sendrecv(&temp[(end_row - 1) * width], width, MPI_DOUBLE, rank + 1, 0,
                     &temp[end_row * width], width, MPI_DOUBLE, rank + 1, 0,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    // following two lines and if-else statements to adjust the start and end rows of each rank for the for loops
    int start_y = start_row + 1;  
    int end_y = end_row - 1;

    if (rank != 0){
        start_y = start_row;
    }

    if (rank == nranks - 1){
        end_y = end_row - 1;
    }
    else{
        end_y = end_row + 1;
    }

    for (int y = start_y; y < end_y; ++y) { 
        int row = y * width; // hoisting
        int rowAbove = (y - 1) * width;
        int rowBelow = (y + 1) * width;

        for (int x = 1; x < width - 1; x += 2) { // loop unrolling by 2
            double laplacian1 = temp[rowBelow + x] + temp[rowAbove + x] +
                                temp[row + (x + 1)] + temp[row + (x - 1)] -
                                4 * temp[row + x];

            double laplacian2 = temp[rowBelow + (x + 1)] + temp[rowAbove + (x + 1)] +
                                temp[row + (x + 2)] + temp[row + x] -
                                4 * temp[row + (x + 1)];

            nextTemp[row + x] = temp[row + x] + diffusionRate * laplacian1;
            nextTemp[row + (x + 1)] = temp[row + (x + 1)] + diffusionRate * laplacian2;
        }
    }

    // Gather updated temperature at rank 0
    MPI_Gather(&(nextTemp[start_row * width]), width * vertical_extent, MPI_DOUBLE,
               &(temperature[0]), width * vertical_extent, MPI_DOUBLE,
               0, MPI_COMM_WORLD);


    // Broadcast new temperature data to all ranks for next iteration
    MPI_Bcast(temperature.data(), width * height, MPI_DOUBLE, 0, MPI_COMM_WORLD);
}

/** 
 * @brief Save the temperature grid to a .txt file. Makes the output directory if it does not already exist and outputs the temperature grid for each \frameNumber as a .txt file 
* @param frameNumber The current frame number in the simulation
*/
void UseMPIHeatDiffusion::saveFrame(int frameNumber) {
    system("mkdir -p ./mpi_sim_outputs");
    std::string filename = "./mpi_sim_outputs/frame_" + std::to_string(frameNumber) + ".txt";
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