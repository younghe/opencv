#pragma once

#include "wood_types.h"
#include <optional>

struct WoodCuttingParam {
    int min_piece_length = 150; // 最小有效长度
};

class WoodCuttor {
public:
    // Compute best single-face plan maximizing "quality score" subject to min length
    // wood_gradmask: per-position grade along the log (single face best already resolved)
    // Returns 0 on success
    int genCuttingPlan4SingleFace(const WoodGradMask& wood_gradmask,
                                  const WoodCuttingParam& cutting_param,
                                  WoodCuttingPlan& cutting_plan);

private:
    static int gradeScore(TimberGrad g);
};