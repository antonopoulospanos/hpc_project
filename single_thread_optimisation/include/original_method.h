#ifndef ORIGINAL_METHOD_H
#define ORIGINAL_METHOD_H

#include "heat_diffusion_base.h"
#include <iostream>

/**
 * @class OriginalHeatDiffusion
 * @brief Simulates heat diffusion using the original method from the coursework.
 */
class OriginalHeatDiffusion : public HeatDiffusionBase {
private:
    std::vector<std::vector<double>> temperature; // original vector of vectors
    std::vector<std::vector<double>> nextTemperature;

public:
    OriginalHeatDiffusion(int w, int h, double rate);

    void initializeGrid() override;
    void update() override;
    void saveFrame(int frameNumber) override;
};

#endif