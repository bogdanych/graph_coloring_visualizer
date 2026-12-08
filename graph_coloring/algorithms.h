#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <vector>

std::vector<int> GreedySequental(std::vector<std::vector<int>>& graph);
std::vector<int> dsatur(std::vector<std::vector<int>>& graph);
std::vector<int> rlf_graph_coloring(std::vector<std::vector<int>>& graph);
std::vector<int> SimpleBacktrack(const std::vector<std::vector<int>>& edges);
std::vector<int> DsaturBacktrack(const std::vector<std::vector<int>>& edges);
std::vector<int> Mask_dp(std::vector<std::vector<bool>>& edges);

#endif
