#ifndef FLATVECTOR_METHOD_H
#define FLATVECTOR_METHOD_H

#include "heat_diffusion_base.h"
#include <iostream>
/**
 * @class FlatVectorHeatDiffusion
 * @brief Simulates heat diffusion using a flattened vector data structure.
 */
class FlatVectorHeatDiffusion : public HeatDiffusionBase {
private:
    std::vector<double> temperature; // flattened vector temperature grid
    std::vector<double> nextTemperature; 
public:
    FlatVectorHeatDiffusion(int w, int h, double rate);

    void initializeGrid() override;
    void update() override;
    void saveFrame(int frameNumber) override;
};

#endif