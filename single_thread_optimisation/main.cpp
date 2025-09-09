#include <iostream>
#include <chrono>
#include "original_method.h"
#include "array_structure_method.h"
#include "flattened_vector_method.h"
#include "var_opt_flat_vector.h"
#include "add_hoist_flat_vector.h"
#include "add_unroll_flat_vector.h"

struct Profiling {
    double update_time;
    double save_time;
};

/** 
 * @brief Run the heat diffusion simulation and calculate the execution times for benchmarking with other implementations. The frames are only saved every 10 timesteps to reduce the quantity of data generated
* @param solver The implementation to use to run the simulation
* @param steps How many time steps to run the simulation for 
* @return The time taken for the updating of the temperature grid and saving the output to a file
*/
Profiling benchmark(HeatDiffusionBase& solver, int steps) {
    
    double update_time = 0; // for profiling
    double save_time = 0;

    for (int i = 0; i < steps; i++) {

        auto start_update = std::chrono::high_resolution_clock::now();
        solver.update();
        auto end_update = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed_update_time = end_update - start_update; 
        update_time += elapsed_update_time.count();

        if (i % 10 == 0) {
            auto start_save = std::chrono::high_resolution_clock::now();
            solver.saveFrame(i / 10);  // save every 10 steps
            auto end_save = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> elapsed_save_time = end_save - start_save; 
            save_time += elapsed_save_time.count();
        }
    }
    return {update_time, save_time};
}

/** 
 * @brief Compare the implementations. For each implementation, run the simulation 100 times and calculate the average execution time and profile the code by finding the fraction of time spent in the 
 save and update functions. The improvement of each optimised implementation is calculated by comparing the average time spent in the update function to the corresponding
 time in the original code. These values are printed to the terminal and saved to a file for visualisation.
*/
int main() {
    const int GRID_SIZE = 100;
    const double DIFFUSION_RATE = 0.1;
    const int TIME_STEPS = 100;
    
    double cum_time = 0;
    double avg_time;
    double improvement = 1;
    double cum_update_time = 0;
    double cum_save_time = 0;
    double update_frac;
    double save_frac;

    double cum_time_array = 0;
    double avg_time_array;
    double array_improvement;
    double cum_array_update_time = 0;
    double cum_array_save_time = 0;
    double array_update_frac;
    double array_save_frac;

    double cum_time_flat_vector = 0;
    double avg_time_flat_vector;
    double flat_vector_improvement;
    double cum_flat_vector_update_time = 0;
    double cum_flat_vector_save_time = 0;
    double flat_vector_update_frac;
    double flat_vector_save_frac;

    double cum_time_var_opt_flat_vector = 0;
    double avg_time_var_opt_flat_vector;
    double var_opt_flat_vector_improvement;
    double cum_var_opt_flat_vector_update_time = 0;
    double cum_var_opt_flat_vector_save_time = 0;
    double var_opt_flat_vector_update_frac;
    double var_opt_flat_vector_save_frac;

    double cum_time_hoist_opt_flat_vector = 0;
    double avg_time_hoist_opt_flat_vector;
    double hoist_opt_flat_vector_improvement;
    double cum_hoist_opt_flat_vector_update_time = 0;
    double cum_hoist_opt_flat_vector_save_time = 0;
    double hoist_opt_flat_vector_update_frac;
    double hoist_opt_flat_vector_save_frac;

    double cum_time_unroll_opt_flat_vector = 0;
    double avg_time_unroll_opt_flat_vector;
    double unroll_opt_flat_vector_improvement;
    double cum_unroll_opt_flat_vector_update_time = 0;
    double cum_unroll_opt_flat_vector_save_time = 0;
    double unroll_opt_flat_vector_update_frac;
    double unroll_opt_flat_vector_save_frac;


    const int NUM_REPEATS = 100;

    for (int i = 0; i < NUM_REPEATS; i++) {
 
        auto start = std::chrono::high_resolution_clock::now(); 

        OriginalHeatDiffusion original(GRID_SIZE, GRID_SIZE, DIFFUSION_RATE);
        Profiling result = benchmark(original, TIME_STEPS);

        auto end = std::chrono::high_resolution_clock::now(); 

        std::chrono::duration<double> elapsed = end - start; 
    
        cum_time += elapsed.count();
        cum_update_time += result.update_time;
        cum_save_time += result.save_time;
    }

    for (int i = 0; i < NUM_REPEATS; i++) {

        auto start_array = std::chrono::high_resolution_clock::now(); 

        ArrayHeatDiffusion usingarray(GRID_SIZE, GRID_SIZE, DIFFUSION_RATE);
        Profiling result_array = benchmark(usingarray, TIME_STEPS);

        auto end_array = std::chrono::high_resolution_clock::now(); 

        std::chrono::duration<double> elapsed_array = end_array - start_array; 

        cum_time_array += elapsed_array.count();
        cum_array_update_time += result_array.update_time;
        cum_array_save_time += result_array.save_time;
    }

    for (int i = 0; i < NUM_REPEATS; i++) {

        auto start_flat_vector = std::chrono::high_resolution_clock::now(); 

        FlatVectorHeatDiffusion flat_vector(GRID_SIZE, GRID_SIZE, DIFFUSION_RATE);
        Profiling result_flat_vector = benchmark(flat_vector, TIME_STEPS);

        auto end_flat_vector = std::chrono::high_resolution_clock::now(); 

        std::chrono::duration<double> elapsed_flat_vector= end_flat_vector - start_flat_vector; 

        cum_time_flat_vector += elapsed_flat_vector.count();
        cum_flat_vector_update_time += result_flat_vector.update_time;
        cum_flat_vector_save_time += result_flat_vector.save_time;
    }

    for (int i = 0; i < NUM_REPEATS; i++) {

        auto start_var_opt_flat_vector = std::chrono::high_resolution_clock::now(); 

        VarOptFlatVectorHeatDiffusion var_opt_flat_vector(GRID_SIZE, GRID_SIZE, DIFFUSION_RATE);
        Profiling result_var_opt_flat_vector = benchmark(var_opt_flat_vector, TIME_STEPS);

        auto end_var_opt_flat_vector = std::chrono::high_resolution_clock::now(); 

        std::chrono::duration<double> elapsed_var_opt_flat_vector= end_var_opt_flat_vector - start_var_opt_flat_vector; 

        cum_time_var_opt_flat_vector += elapsed_var_opt_flat_vector.count();
        cum_var_opt_flat_vector_update_time += result_var_opt_flat_vector.update_time;
        cum_var_opt_flat_vector_save_time += result_var_opt_flat_vector.save_time;
    }

    for (int i = 0; i < NUM_REPEATS; i++) {

        auto start_hoist_opt_flat_vector = std::chrono::high_resolution_clock::now(); 

        AddHoistOptFlatVectorHeatDiffusion hoist_opt_flat_vector(GRID_SIZE, GRID_SIZE, DIFFUSION_RATE);
        Profiling result_hoist_opt_flat_vector = benchmark(hoist_opt_flat_vector, TIME_STEPS);

        auto end_hoist_opt_flat_vector = std::chrono::high_resolution_clock::now(); 

        std::chrono::duration<double> elapsed_hoist_opt_flat_vector= end_hoist_opt_flat_vector - start_hoist_opt_flat_vector; 

        cum_time_hoist_opt_flat_vector += elapsed_hoist_opt_flat_vector.count();
        cum_hoist_opt_flat_vector_update_time += result_hoist_opt_flat_vector.update_time;
        cum_hoist_opt_flat_vector_save_time += result_hoist_opt_flat_vector.save_time;
    }

    for (int i = 0; i < NUM_REPEATS; i++) {

        auto start_unroll_opt_flat_vector = std::chrono::high_resolution_clock::now(); 

        AddUnrollOptFlatVectorHeatDiffusion unroll_opt_flat_vector(GRID_SIZE, GRID_SIZE, DIFFUSION_RATE);
        Profiling result_unroll_opt_flat_vector = benchmark(unroll_opt_flat_vector, TIME_STEPS);

        auto end_unroll_opt_flat_vector = std::chrono::high_resolution_clock::now(); 

        std::chrono::duration<double> elapsed_unroll_opt_flat_vector= end_unroll_opt_flat_vector - start_unroll_opt_flat_vector; 

        cum_time_unroll_opt_flat_vector += elapsed_unroll_opt_flat_vector.count();
        cum_unroll_opt_flat_vector_update_time += result_unroll_opt_flat_vector.update_time;
        cum_unroll_opt_flat_vector_save_time += result_unroll_opt_flat_vector.save_time;
    }

    avg_time = cum_time / NUM_REPEATS;
    update_frac = cum_update_time / cum_time;
    save_frac = cum_save_time / cum_time;
    std::cout << "Original Method avg execution time: " << avg_time << " seconds\n"; 

    std::cout << "\n";
    std::cout << "Fraction of time spent in update: " << update_frac << " (" << cum_update_time / NUM_REPEATS << " seconds)" <<" \n"; 
    std::cout << "Fraction of time spend in save: " << save_frac << " (" << cum_save_time / NUM_REPEATS << " seconds)" <<" \n"; 
    std::cout << "----------------------------------------------------------------- " << "\n"; 

    std::cout << "\n";

    avg_time_array = cum_time_array / NUM_REPEATS;
    array_update_frac = cum_array_update_time / cum_time_array;
    array_save_frac = cum_array_save_time / cum_time_array;
    std::cout << "Array Method avg execution time: " << avg_time_array << " seconds\n"; 
    
    array_improvement = cum_update_time / cum_array_update_time;

    std::cout << "Array Method improvement: " << array_improvement<< "\n"; 
    std::cout << "\n";
    std::cout << "Fraction of time spent in update: " << array_update_frac << " (" << cum_array_update_time / NUM_REPEATS << " seconds)" <<" \n"; 
    std::cout << "Fraction of time spend in save: " << array_save_frac << " (" << cum_array_save_time / NUM_REPEATS << " seconds)" <<" \n"; 
    std::cout << "----------------------------------------------------------------- " << "\n"; 

    std::cout << "\n";

    avg_time_flat_vector = cum_time_flat_vector / NUM_REPEATS;
    flat_vector_update_frac = cum_flat_vector_update_time / cum_time_flat_vector;
    flat_vector_save_frac = cum_flat_vector_save_time / cum_time_flat_vector;
    std::cout << "Flattened Vector Method avg execution time: " << avg_time_flat_vector << " seconds\n"; 
    
    flat_vector_improvement =  cum_update_time / cum_flat_vector_update_time;

    std::cout << "Flattened Vector Method improvement: " << flat_vector_improvement<< "\n"; 
    std::cout << "\n";
    std::cout << "Fraction of time spent in update: " << flat_vector_update_frac << " (" << cum_flat_vector_update_time / NUM_REPEATS << " seconds)" <<" \n"; 
    std::cout << "Fraction of time spend in save: " << flat_vector_save_frac << " (" << cum_flat_vector_save_time / NUM_REPEATS << " seconds)" <<" \n"; 
    std::cout << "----------------------------------------------------------------- " << "\n"; 

    std::cout << "\n";

    avg_time_var_opt_flat_vector = cum_time_var_opt_flat_vector / NUM_REPEATS;
    var_opt_flat_vector_update_frac = cum_var_opt_flat_vector_update_time / cum_time_var_opt_flat_vector;
    var_opt_flat_vector_save_frac = cum_var_opt_flat_vector_save_time / cum_time_var_opt_flat_vector;
    std::cout << "Optimised (using pointers) Flattened Vector Method avg execution time: " << avg_time_var_opt_flat_vector << " seconds\n"; 
    
    var_opt_flat_vector_improvement = cum_update_time / cum_var_opt_flat_vector_update_time;

    std::cout << "Optimised (using pointers) Flattened Vector Method improvement: " << var_opt_flat_vector_improvement<< "\n"; 
    std::cout << "\n";
    std::cout << "Fraction of time spent in update: " << var_opt_flat_vector_update_frac << " (" << cum_var_opt_flat_vector_update_time / NUM_REPEATS << " seconds)" <<" \n"; 
    std::cout << "Fraction of time spend in save: " << var_opt_flat_vector_save_frac << " (" << cum_var_opt_flat_vector_save_time / NUM_REPEATS << " seconds)" <<" \n"; 
    std::cout << "----------------------------------------------------------------- " << "\n"; 

    std::cout << "\n";

    avg_time_hoist_opt_flat_vector = cum_time_hoist_opt_flat_vector / NUM_REPEATS;
    hoist_opt_flat_vector_update_frac = cum_hoist_opt_flat_vector_update_time / cum_time_hoist_opt_flat_vector;
    hoist_opt_flat_vector_save_frac = cum_hoist_opt_flat_vector_save_time / cum_time_hoist_opt_flat_vector;
    std::cout << "Optimised (using pointers + hoisting) Flattened Vector Method avg execution time: " << avg_time_hoist_opt_flat_vector << " seconds\n"; 
    
    hoist_opt_flat_vector_improvement = cum_update_time / cum_hoist_opt_flat_vector_update_time;

    std::cout << "Optimised (using pointers + hoisting) Flattened Vector Method improvement: " << hoist_opt_flat_vector_improvement<< "\n"; 
    std::cout << "\n";
    std::cout << "Fraction of time spent in update: " << hoist_opt_flat_vector_update_frac << " (" << cum_hoist_opt_flat_vector_update_time / NUM_REPEATS << " seconds)" <<" \n"; 
    std::cout << "Fraction of time spend in save: " << hoist_opt_flat_vector_save_frac << " (" << cum_hoist_opt_flat_vector_save_time / NUM_REPEATS << " seconds)" <<" \n"; 
    std::cout << "----------------------------------------------------------------- " << "\n"; 

    std::cout << "\n";

    avg_time_unroll_opt_flat_vector = cum_time_unroll_opt_flat_vector / NUM_REPEATS;
    unroll_opt_flat_vector_update_frac = cum_unroll_opt_flat_vector_update_time / cum_time_unroll_opt_flat_vector;
    unroll_opt_flat_vector_save_frac = cum_unroll_opt_flat_vector_save_time / cum_time_unroll_opt_flat_vector;
    std::cout << "Optimised (using pointers + hoisting + loop unrolling) Flattened Vector Method avg execution time: " << avg_time_unroll_opt_flat_vector << " seconds\n"; 
    
    unroll_opt_flat_vector_improvement = cum_update_time / cum_unroll_opt_flat_vector_update_time;

    std::cout << "Optimised (using pointers + hoisting + loop unrolling) Flattened Vector Method improvement: " << unroll_opt_flat_vector_improvement<< "\n"; 
    std::cout << "\n";
    std::cout << "Fraction of time spent in update: " << unroll_opt_flat_vector_update_frac << " (" << cum_unroll_opt_flat_vector_update_time / NUM_REPEATS << " seconds)" <<" \n"; 
    std::cout << "Fraction of time spend in save: " << unroll_opt_flat_vector_save_frac << " (" << cum_unroll_opt_flat_vector_save_time / NUM_REPEATS << " seconds)" <<" \n"; 
    std::cout << "----------------------------------------------------------------- " << "\n"; 

    std::cout << "\n";


    // Create the "timings" directory if it does not exist
    std::string directory = "timings/";
    std::string filename = directory + "execution_times_100.csv";
    
    // Create the output file stream
    std::ofstream outputFile(filename);
    
    // Check if file is open
    if (!outputFile.is_open()) {
        std::cerr << "Failed to open the file for writing!" << std::endl;
        return 1;
    }

    // Set precision for floating point values
    outputFile << std::fixed << std::setprecision(6);

    // Write CSV header
    outputFile << "Method,Improvement\n";
    
    // Write the results to the file in CSV format (so the Jupyter notebook can open it using pandas)
    outputFile << "Original Method" << "," << improvement << "\n";
    outputFile << "Array Method" << "," << array_improvement << "\n";
    outputFile << "Flattened Vector Method" << "," << flat_vector_improvement << "\n";
    outputFile << "Optimised (pointers) Flattened Vector Method" << "," << var_opt_flat_vector_improvement << "\n";
    outputFile << "Optimised (pointers + hoisting) Flattened Vector Method" << "," << hoist_opt_flat_vector_improvement << "\n";
    outputFile << "Optimised (pointers + hoisting + unroll) Flattened Vector Method" << "," << unroll_opt_flat_vector_improvement << "\n";
    
    // Close the file
    outputFile.close();

    std::cout << "Results saved to " << filename << std::endl;

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////// THE BELOW IS TO STORE THE SERIAL CODE UPDATE TIME FOR COMPARISON WITH THE CODE USING MPI //////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    // Create the "timings" directory if it does not exist
    std::string mpi_directory = "../mpi_domain_decomposition/mpi_timings/";
    std::string mpi_filename = mpi_directory + "serial_code.csv";
    
    // Create the output file stream
    std::ofstream mpi_outputFile(mpi_filename);
    
    // Check if file is open
    if (!mpi_outputFile.is_open()) {
        std::cerr << "Failed to open the file for writing!" << std::endl;
        return 1;
    }

    // Set precision for floating point values
    mpi_outputFile << std::fixed << std::setprecision(6);

    // Write CSV header
    mpi_outputFile << "Number of ranks,update time\n";

    // Write the results to the file in CSV format
    mpi_outputFile << "1" << "," << cum_unroll_opt_flat_vector_update_time/NUM_REPEATS << "\n";

    return 0;
}