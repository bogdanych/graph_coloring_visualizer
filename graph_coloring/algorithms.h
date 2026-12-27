#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <vector>

std::vector<int> GreedySequental(std::vector<std::vector<int>>& graph);
std::vector<int> dsatur(std::vector<std::vector<int>>& graph);
std::vector<int> rlf_graph_coloring(std::vector<std::vector<int>>& graph);
std::vector<int> SimpleBacktrack(const std::vector<std::vector<int>>& edges);
std::vector<int> DsaturBacktrack(const std::vector<std::vector<int>>& edges);
std::vector<int> Tabucol(const std::vector<std::vector<int>>& adj,
                         int nbmax = 200000,
                         int tabuTenure = 7);
// Одно ядро TABUCOL: поиск правильной k-раскраски при фиксированном k.
// Возвращает вектор цветов (значения 0..k-1) при успехе за nbmax итераций,
// иначе пустой вектор.


#endif
