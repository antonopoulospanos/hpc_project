#ifndef USE_OMP_H
#define USE_OMP_H

#include "omp_heat_diffusion_base.h"
#include <iostream>

/**
 * @class UseOmpHeatDiffusion
 * @brief Class for simulating heat diffusion using OpenMP.
 */
class UseOmpHeatDiffusion : public HeatDiffusionBase {
private:
    std::vector<double> temperature; // flattened vector temperature grid
    std::vector<double> nextTemperature; 
public:
    UseOmpHeatDiffusion(int w, int h, double rate);

    void initializeGrid() override;
    void update() override;
    void saveFrame(int frameNumber) override;
};

#endif