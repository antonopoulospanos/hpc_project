#include <iostream>
#include <chrono>
#include "use_omp.h"

struct Profiling {
    double update_time;
    double save_time;
};

/** 
* @brief Run the heat diffusion simulation using OpenMP and calculate the execution times for benchmarking with varying number of threads. The frames are only saved every 10 timesteps to reduce the quantity of data generated
* @param solver The implementation to use to run the simulation
* @param steps How many time steps to run the simulation for 
* @return the time taken for the updating of the temperature grid and saving the output to a file
*/
Profiling benchmark(HeatDiffusionBase& solver, int steps) {
    
    double update_time = 0;
    double save_time = 0;

    for (int i = 0; i < steps; i++) {

        auto start_update = std::chrono::high_resolution_clock::now();
        solver.update();
        auto end_update = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed_update_time = end_update - start_update; 
        update_time += elapsed_update_time.count();

        if (i % 10 == 0) {
            auto start_save = std::chrono::high_resolution_clock::now();
            solver.saveFrame(i/10);  // Save every 10 steps
            auto end_save = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> elapsed_save_time = end_save - start_save; 
            save_time += elapsed_save_time.count();
        }
    }
    return {update_time, save_time};
}

/** 
 * @brief Run the implementation. Run the simulation and calculate the cumulative update function execution time for the number of threads used. This value is saved to a file for visualisation and comparison.
*/
int main() {

    const int GRID_SIZE = 100;
    const double DIFFUSION_RATE = 0.1;
    const int TIME_STEPS = 100;
    const int NUM_REPEATS = 100;

    UseOmpHeatDiffusion using_omp(GRID_SIZE, GRID_SIZE, DIFFUSION_RATE);

    double omp_cum_update_time = 0;

    Profiling result_omp = benchmark(using_omp, TIME_STEPS);

    omp_cum_update_time = result_omp.update_time;
    
    // Create the "timings" directory if it does not exist
    std::string directory = "omp_timings/";
    std::string filename = directory + "omp_8_threads.csv";
    
    // Open the output file stream in append mode
    std::ofstream outputFile(filename, std::ios::app);
    
    // Check if file is open
    if (!outputFile.is_open()) {
        std::cerr << "Failed to open the file for writing!" << std::endl;
        return 1;
    }

    // Set precision for floating point values
    //outputFile << std::fixed << std::setprecision(6);

    // If the file is empty, write the header first
    if (outputFile.tellp() == 0) {
        outputFile << "Number of threads,update time\n";
    }
    
    // Write the results to the file in CSV format
    outputFile << "8" << "," << omp_cum_update_time << "\n";

    // Close the file
    outputFile.close();

    std::cout << "Results saved to " << filename << std::endl;

    return 0;
}