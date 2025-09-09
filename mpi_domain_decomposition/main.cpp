#include <iostream>
#include <chrono>
#include <mpi.h>
#include "use_mpi.h"

struct Profiling {
    double update_time;
    double save_time;
};

/** 
* @brief Run the heat diffusion simulation using MPI and calculate the execution times for benchmarking with varying number of ranks. The frames are only saved every 10 timesteps to reduce the quantity of data generated
* @param solver The implementation to use to run the simulation
* @param steps How many time steps to run the simulation for 
* @param rank The rank of the process
* @param nranks The total number of ranks
* @return the time taken for the updating of the temperature grid and saving the output to a file
*/
Profiling benchmark(HeatDiffusionBase& solver, int steps, int rank, int nranks) {
    
    double update_time = 0;
    double save_time = 0;

    for (int i = 0; i < steps; i++) {

        auto start_update = std::chrono::high_resolution_clock::now();
        solver.update(rank, nranks);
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
* @brief Run the implementation. Run the simulation and calculate the cumulative update function execution time for each rank and in total for the total number of ranks used. These values are printed to the terminal and the latter is saved to a file for visualisation and comparisons.
* @param argc MPI parameter representing the number of command-line arguments
* @param argv the command-line arguments passed
*/
int main(int argc, char** argv) {

    const int GRID_SIZE = 100;
    const double DIFFUSION_RATE = 0.1;
    const int TIME_STEPS = 100;
    const int NUM_REPEATS = 100;

    UseMPIHeatDiffusion using_mpi(GRID_SIZE, GRID_SIZE, DIFFUSION_RATE);

    int rank, nranks;
    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &nranks);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    double mpi_cum_update_time = 0;

    Profiling result_mpi = benchmark(using_mpi, TIME_STEPS, rank, nranks);

    mpi_cum_update_time = result_mpi.update_time;

    double sum=0;

    std::cout << "cum update time on Rank [" << rank << "]" << mpi_cum_update_time <<" \n"; 

    MPI_Reduce(&mpi_cum_update_time, &sum, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    std::cout << "Sum on Rank [" << rank << "]" << sum <<" \n"; 

    if (rank==0) {

        // Create the "timings" directory if it does not exist
        std::string directory = "mpi_timings/";
        std::string filename = directory + "mpi_4_ranks.csv";
        
        // Open the output file stream in append mode
        std::ofstream outputFile(filename, std::ios::app);
        
        // Check if file is open
        if (!outputFile.is_open()) {
            std::cerr << "Failed to open the file for writing!" << std::endl;
            return 1;
        }
    
        // Set precision for floating point values
        outputFile << std::fixed << std::setprecision(6);
    
        // If the file is empty, write the header first
        if (outputFile.tellp() == 0) {
            outputFile << "Number of ranks,update time\n";
        }
        
        // Write the results to the file in CSV format
        outputFile << "4" << "," << sum << "\n";
    
        // Close the file
        outputFile.close();
    
        std::cout << "Results saved to " << filename << std::endl;
    }
    MPI_Finalize();
    return 0;
}