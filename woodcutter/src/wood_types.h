#pragma once

#include <vector>
#include <list>
#include <set>
#include <string>
#include <cstdint>

// Timber grade where smaller enum value means higher grade
// Explicit values chosen to reflect user's example ordering
// Undefined and scrap provided for completeness

enum class TimberGrad : int {
    UNDEFINED = 0,

    // 长料 (long pieces)
    GRAD_AAL = 1,
    GRAD_ABL = 3,
    GRAD_BBL = 5,

    // 短料 (short pieces)
    GRAD_A = 7,
    GRAD_ACS = 8,
    GRAD_BPLUS = 9,
    GRAD_B = 10,
    GRAD_CPLUS = 11,
    GRAD_C = 12,
    GRAD_DPLUS = 13,
    GRAD_D = 14,

    // 废料
    SCRAP = 100,
};

struct SawnTimber {
    TimberGrad grad;
    int start;
    int length;

    SawnTimber() : grad(TimberGrad::UNDEFINED), start(0), length(0) {}
    explicit SawnTimber(TimberGrad g, int s, int l) : grad(g), start(s), length(l) {}
};

struct WoodCuttingPlan {
    std::set<int> cutting_pos;
    std::list<SawnTimber> timbers;  // in order
};

// A mask for a single face: for each position along the wood, the grade achievable at that position
using WoodGradMask = std::vector<TimberGrad>;