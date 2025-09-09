#ifndef VAR_OPT_FLATVECTOR_METHOD_H
#define VAR_OPT_FLATVECTOR_METHOD_H

#include "heat_diffusion_base.h"
#include <iostream>

/**
 * @class VarOptFlatVectorHeatDiffusion
 * @brief Simulates heat diffusion using a flattened vector data structure and pointers.
 */
class VarOptFlatVectorHeatDiffusion : public HeatDiffusionBase {
private:
    std::vector<double> temperature; // flattened vector temperature grid
    std::vector<double> nextTemperature; 
public:
    VarOptFlatVectorHeatDiffusion(int w, int h, double rate);

    void initializeGrid() override;
    void update() override;
    void saveFrame(int frameNumber) override;
};

#endif