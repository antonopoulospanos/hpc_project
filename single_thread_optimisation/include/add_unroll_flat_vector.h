#ifndef ADDUNROLL_OPT_FLATVECTOR_METHOD_H
#define ADDUNROLL_OPT_FLATVECTOR_METHOD_H

#include "heat_diffusion_base.h"
#include <iostream>

/**
 * @class AddUnrollOptFlatVectorHeatDiffusion
 * @brief Simulates heat diffusion using a flattened vector data structure together with using pointers, hoisting, and loop unrolling.
 */
class AddUnrollOptFlatVectorHeatDiffusion : public HeatDiffusionBase {
private:
    std::vector<double> temperature; // flattened vector temperature grid
    std::vector<double> nextTemperature; 
public:
    AddUnrollOptFlatVectorHeatDiffusion(int w, int h, double rate);

    void initializeGrid() override;
    void update() override;
    void saveFrame(int frameNumber) override;
};

#endif