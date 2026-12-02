#ifndef LOAD_SHEDDING_MODE_H
#define LOAD_SHEDDING_MODE_H

#include "mode_handler_base.h"
#include <random>

class LoadSheddingMode : public ModeHandlerBase {
    std::mt19937 gen = std::mt19937(std::random_device{}());
    std::uniform_real_distribution<> dist = std::uniform_real_distribution<>(0.0, 1.0);

public:
    bool process_edge(
        long long s,
        long long d,
        long long l,
        long long time,
        ModeContext& ctx,
        sg_edge** new_sgt_out
    ) override;
};

#endif // LOAD_SHEDDING_MODE_H
