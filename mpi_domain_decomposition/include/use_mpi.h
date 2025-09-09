#ifndef USE_MPI_H
#define USE_MPI_H

#include "mpi_heat_diffusion_base.h"
#include <iostream>

/**
 * @class UseMPIHeatDiffusion
 * @brief Class for simulating heat diffusion using MPI.
 */
class UseMPIHeatDiffusion : public HeatDiffusionBase {
private:
    std::vector<double> temperature; // flattened vector temperature grid
    std::vector<double> nextTemperature; 
public:
    UseMPIHeatDiffusion(int w, int h, double rate);

    void initializeGrid() override;
    void update(int rank, int nranks) override;
    void saveFrame(int frameNumber) override;
};

#endif