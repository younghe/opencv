#include "woodcutter.h"

#include <algorithm>
#include <limits>

namespace {
struct DPState {
    // total score up to position i (exclusive)
    long long score = std::numeric_limits<long long>::lowest();
    int prev_cut = -1;
};
}

int WoodCuttor::gradeScore(TimberGrad g) {
    // Higher grade should have larger score; map enum to score weights.
    // You can tune these weights. Distinguish long vs short if needed.
    switch (g) {
        case TimberGrad::GRAD_AAL: return 1000;
        case TimberGrad::GRAD_ABL: return 800;
        case TimberGrad::GRAD_BBL: return 600;
        case TimberGrad::GRAD_A: return 500;
        case TimberGrad::GRAD_ACS: return 450;
        case TimberGrad::GRAD_BPLUS: return 300;
        case TimberGrad::GRAD_B: return 200;
        case TimberGrad::GRAD_CPLUS: return 120;
        case TimberGrad::GRAD_C: return 80;
        case TimberGrad::GRAD_DPLUS: return 50;
        case TimberGrad::GRAD_D: return 30;
        case TimberGrad::SCRAP: return 0;
        default: return 0;
    }
}

int WoodCuttor::genCuttingPlan4SingleFace(const WoodGradMask& wood_gradmask,
                                          const WoodCuttingParam& cutting_param,
                                          WoodCuttingPlan& cutting_plan) {
    const int N = static_cast<int>(wood_gradmask.size());
    const int MINL = std::max(0, cutting_param.min_piece_length);

    if (N == 0) {
        cutting_plan.cutting_pos.clear();
        cutting_plan.timbers.clear();
        return 0;
    }

    // Precompute prefix scores for O(1) segment scoring
    // For each grade, or simply one weight per position
    std::vector<int> posWeight(N, 0);
    for (int i = 0; i < N; ++i) posWeight[i] = gradeScore(wood_gradmask[i]);

    std::vector<long long> prefix(N + 1, 0);
    for (int i = 0; i < N; ++i) prefix[i + 1] = prefix[i] + posWeight[i];

    auto segmentScore = [&](int l, int r) -> long long { // [l, r)
        if (l < 0) l = 0; if (r > N) r = N; if (l >= r) return 0;
        return prefix[r] - prefix[l];
    };

    // DP: dp[i] = best score covering [0, i), cuts only at integer positions
    std::vector<DPState> dp(N + 1);
    dp[0].score = 0; dp[0].prev_cut = -1;
    for (int i = 1; i <= N; ++i) {
        dp[i].score = std::numeric_limits<long long>::lowest();
        dp[i].prev_cut = -1;
        // force min length: last cut j must satisfy i - j >= MINL, unless j == 0 and i < MINL we disallow
        int jmin = std::max(0, i - 1000000000); // effectively 0
        int jmax = i - MINL;
        for (int j = jmin; j <= jmax; ++j) {
            if (dp[j].score == std::numeric_limits<long long>::lowest()) continue;
            long long cand = dp[j].score + segmentScore(j, i);
            if (cand > dp[i].score) {
                dp[i].score = cand;
                dp[i].prev_cut = j;
            }
        }
    }

    // Also allow the last tail to be discarded if it's < MINL and mostly scrap.
    // Choose best end position endPos in [0..N] where tail N-endPos is either 0 or < MINL (discarded)
    long long bestTotal = std::numeric_limits<long long>::lowest();
    int bestEnd = N;
    for (int endPos = std::max(0, N - MINL); endPos <= N; ++endPos) {
        if (dp[endPos].score > bestTotal) {
            bestTotal = dp[endPos].score;
            bestEnd = endPos;
        }
    }

    // Reconstruct cuts
    cutting_plan.cutting_pos.clear();
    cutting_plan.timbers.clear();

    int cur = bestEnd;
    std::vector<std::pair<int,int>> segments; // [l,r)
    while (cur > 0) {
        int prev = dp[cur].prev_cut;
        if (prev < 0) break;
        segments.emplace_back(prev, cur);
        cutting_plan.cutting_pos.insert(prev);
        cur = prev;
    }
    std::reverse(segments.begin(), segments.end());

    // Build timbers list with majority grade per segment (mode by weight)
    for (auto [l, r] : segments) {
        // compute average/major grade by score weight
        // count total weight per grade within [l,r)
        // to keep simple: use last grade within the segment that maximizes contiguous score
        TimberGrad maj = TimberGrad::SCRAP;
        long long best = std::numeric_limits<long long>::lowest();
        // A simple heuristic: average weight across the segment
        long long total = segmentScore(l, r);
        // pick grade at middle as representative if we don't want extra O(K) loops
        int mid = (l + r - 1) / 2;
        maj = wood_gradmask[mid];
        if (total > best) best = total;

        cutting_plan.timbers.emplace_back(maj, l, r - l);
    }

    return 0;
}