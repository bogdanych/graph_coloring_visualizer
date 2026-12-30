#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <vector>

std::vector<int> GreedySequental(const std::vector<std::vector<int>>& graph);
std::vector<int> dsatur(const std::vector<std::vector<int>>& graph);
std::vector<int> rlf_graph_coloring(const std::vector<std::vector<int>>& graph);
std::vector<int> SimpleBacktrack(const std::vector<std::vector<int>>& edges);
std::vector<int> DsaturBacktrack(const std::vector<std::vector<int>>& edges);
std::vector<int> Tabucol(const std::vector<std::vector<int>>& adj);
std::vector<int> Tabucol(const std::vector<std::vector<int>>& adj,
                         int nbmax,
                         int tabuTenure = 7);
std::vector<int> ilp_coloring(const std::vector<std::vector<int>>& adj);
// Одно ядро TABUCOL: поиск правильной k-раскраски при фиксированном k.
// Возвращает вектор цветов (значения 0..k-1) при успехе за nbmax итераций,
// иначе пустой вектор.


#endif
