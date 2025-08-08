#include "woodcutter.h"
#include <iostream>

int main() {
    // Example: build a synthetic wood gradient of length 1200 with alternating grades
    const int N = 1200;
    WoodGradMask mask(N, TimberGrad::SCRAP);
    for (int i = 0; i < N; ++i) {
        if (i < 200) mask[i] = TimberGrad::GRAD_D;
        else if (i < 400) mask[i] = TimberGrad::GRAD_C;
        else if (i < 650) mask[i] = TimberGrad::GRAD_BPLUS;
        else if (i < 900) mask[i] = TimberGrad::GRAD_A;
        else mask[i] = TimberGrad::GRAD_CPLUS;
    }

    WoodCuttingParam param; // min 150
    WoodCuttingPlan plan;
    WoodCuttor cuttor;
    int ret = cuttor.genCuttingPlan4SingleFace(mask, param, plan);
    if (ret != 0) {
        std::cerr << "Failed to compute plan\n";
        return 1;
    }

    std::cout << "Cuts at positions:";
    for (int p : plan.cutting_pos) std::cout << " " << p;
    std::cout << "\nSegments (start,length,grade):\n";
    for (const auto& t : plan.timbers) {
        std::cout << t.start << "," << t.length << "," << static_cast<int>(t.grad) << "\n";
    }
    return 0;
}