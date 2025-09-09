# Define directories
BUILD_DIR = build
OUTPUT_DIR = output

# Define the target executable
TARGET = heat_diffusion

# Default target (all)
all: $(BUILD_DIR)/$(TARGET)

# Build the target using CMake
$(BUILD_DIR)/$(TARGET): $(BUILD_DIR)
	cd $(BUILD_DIR) && cmake .. && make

# Create the build directory if it doesn't exist
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Run the compiled executable
run: $(BUILD_DIR)/$(TARGET)
	mkdir -p $(OUTPUT_DIR)
	./$(BUILD_DIR)/$(TARGET)

# Clean up build and output directories
clean:
	rm -rf $(BUILD_DIR)
	rm -rf $(OUTPUT_DIR)
	rm -rf ./mpi_sim_outputs
	

# Make sure these are not treated as file names
.PHONY: all clean run