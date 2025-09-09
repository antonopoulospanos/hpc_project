#ifndef ARRAY_STRUCTURE_METHOD_H
#define ARRAY_STRUCTURE_METHOD_H

#include "heat_diffusion_base.h"
#include <iostream>
#include <array>

/**
 * @class ArrayHeatDiffusion
 * @brief Simulates heat diffusion using an array data structure.
 */
class ArrayHeatDiffusion : public HeatDiffusionBase {
private:
    std::array<std::array<double, 100>, 100> temperature; // array of arrays
    std::array<std::array<double, 100>, 100> nextTemperature;

public:
    ArrayHeatDiffusion(int w, int h, double rate);

    void initializeGrid() override;
    void update() override;
    void saveFrame(int frameNumber) override;
};

#endif