#include "load_shedding_mode.h"
#include <cmath>
#include <iostream>

using namespace std;

bool LoadSheddingMode::process_edge(long long s, long long d, long long l, long long time, ModeContext& ctx, sg_edge** new_sgt_out) {
    long long window_close = compute_window_boundaries(ctx, time);

    bool shedding_condition = false;
    switch (ctx.mode) {
        case 3:
            shedding_condition = (dist)(gen) < ctx.p_shed;
            break;
        case 4:
            shedding_condition = (dist)(gen) < ctx.max_shed;
            break;
        default:
            std::cerr << "ERROR: Unknown load shedding mode." << std::endl;
            exit(1);
    }

    if (shedding_condition && (ctx.windows)[ctx.windows.size()-1].elements_count > 0) {
        *new_sgt_out = nullptr; // no edge created when load shedding
        return shedding_condition; // continue to next edge
    }
    
    (ctx.edge_number)++;
    sg_edge* new_sgt = ctx.sg->insert_edge(ctx.edge_number, s, d, l, time, window_close);

    if (!new_sgt) {
        std::cerr << "ERROR: new sgt is null, time: " << time << std::endl;
        exit(1);
    }

    *new_sgt_out = new_sgt;

    if (update_window(ctx, new_sgt, time, s)) {
        evict(ctx, time);
        mark_windows_evicted(ctx);

        if (ctx.mode == 3) {
            double cost_diff = compute_load_estimation(ctx, 11);

            ctx.p_shed += cost_diff;

            double max_prob = (ctx.p_shed < ctx.max_shed ? ctx.p_shed : ctx.max_shed);
            ctx.p_shed = max_prob > 0.0 ? max_prob : 0.0;

            //cout << "p_shed: " << ctx.p_shed << ", cost diff: " << cost_diff << endl;
        }
    }

    // *(ctx.csv_tuples)
    //     << ctx.windows.size() << ","
    //     << ctx.beta_id << ","
    //     << time << ","
    //     << ctx.cost << ","
    //     << ctx.cost_norm << ","
    //     << (ctx.windows)[ctx.window_offset >= 1 ? ctx.window_offset - 1 : 0].latency << ","
    //     << ctx.beta_latency_end << ","
    //     << (ctx.windows)[ctx.window_offset >= 1 ? ctx.window_offset - 1 : 0].elements_count << ","
    //     << (ctx.windows)[ctx.window_offset >= 1 ? ctx.window_offset - 1 : 0].t_close - (ctx.windows)[ctx.window_offset >= 1 ? ctx.window_offset - 1 : 0].t_open << ","
    //     << ctx.p_shed << std::endl;

    return shedding_condition;
}