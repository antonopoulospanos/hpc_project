#ifndef ADDHOIST_OPT_FLATVECTOR_METHOD_H
#define ADDHOIST_OPT_FLATVECTOR_METHOD_H

#include "heat_diffusion_base.h"
#include <iostream>

/**
 * @class AddHoistOptFlatVectorHeatDiffusion
 * @brief Simulates heat diffusion using a flattened vector data structure together with using pointers and hoisting.
 */
class AddHoistOptFlatVectorHeatDiffusion : public HeatDiffusionBase {
private:
    std::vector<double> temperature; // flattened vector temperature grid
    std::vector<double> nextTemperature; 
public:
    AddHoistOptFlatVectorHeatDiffusion(int w, int h, double rate);

    void initializeGrid() override;
    void update() override;
    void saveFrame(int frameNumber) override;
};

#endif