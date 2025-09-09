#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <filesystem>  // Using standard C++17 filesystem for accessing the directory

/** 
 * @brief Function to read a file into a flattened vector
* @param file_path The filepath
* @param grid The flattened vector
*/
bool read_file(const std::string& file_path, std::vector<std::vector<int>>& grid) {
    std::ifstream file(file_path);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << file_path << std::endl;
        return false;
    }

    std::string line;
    grid.clear();
    while (std::getline(file, line)) {
        std::vector<int> row;
        std::stringstream ss(line);
        int value;
        while (ss >> value) {
            row.push_back(value);
        }
        grid.push_back(row);
    }

    file.close();
    return true;
}

/** 
 * @brief Function to compare two flattened vectors
* @param grid1 The first flattened vector
* @param grid2 The second flattened vector
*/
bool compare_grids(const std::vector<std::vector<int>>& grid1, const std::vector<std::vector<int>>& grid2) {
    if (grid1.size() != grid2.size()) { // first check if their sizes are equal
        return false;
    }

    for (size_t i = 0; i < grid1.size(); ++i) { // then check element-wise if needed
        if (grid1[i] != grid2[i]) {
            return false;
        }
    }

    return true;
}

int main() {
    // Define file paths for the original frame and output folder paths
    std::string original_file = "../sim_outputs/original_output/original_frame_9.txt";
    std::vector<std::string> output_folders = {
        "../sim_outputs/output_array",
        "../sim_outputs/output_flat_vec",
        "../sim_outputs/output_hoist_opt_flat_vec",
        "../sim_outputs/output_unroll_opt_flat_vec",
        "../sim_outputs/output_var_opt_flat_vec"
    };

    // Read the original final frame into a flattened vector grid
    std::vector<std::vector<int>> original_grid;
    if (!read_file(original_file, original_grid)) {
        return -1;  // If reading the original file fails, exit
    }

    // Compare each output folder's frame_9.txt with the original file
    for (const auto& folder : output_folders) {
        std::string frame_file = folder + "/frame_9.txt";
        std::vector<std::vector<int>> output_grid;

        if (!read_file(frame_file, output_grid)) {
            std::cerr << "Error reading " << frame_file << std::endl;
            continue;  // Skip this folder if the file can't be read
        }

        // Compare the grids (flattened vectors)
        if (compare_grids(original_grid, output_grid)) {
            std::cout << "Success: " << frame_file << " matches original_frame_9.txt" << std::endl;
        } else {
            std::cout << "Failure: " << frame_file << " does NOT match original_frame_9.txt" << std::endl;
        }
    }

    return 0;
}