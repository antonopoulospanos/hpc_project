#ifndef MPI_HEAT_DIFFUSION_BASE_H
#define MPI_HEAT_DIFFUSION_BASE_H

#include <vector>
#include <array>
#include <fstream>
#include <string>
#include <sstream>
#include <mpi.h>

/**
 * @class HeatDiffusionBase
 * @brief Base class for simulating heat diffusion which the MPI class inherits from.
 */
class HeatDiffusionBase {
protected:
    int width, height;
    double diffusionRate;
    
public:
    HeatDiffusionBase(int w, int h, double rate)
        : width(w), height(h), diffusionRate(rate) {}

    virtual ~HeatDiffusionBase() = default;

    virtual void initializeGrid() = 0; // each implementation does its own initialisation
    virtual void update(int rank, int nranks) = 0; // each implementation has its own update function
    virtual void saveFrame(int frameNumber) = 0; // each method has its own saveframe function 
};

#endif