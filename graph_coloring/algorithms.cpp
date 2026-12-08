#include <vector>
#include <set>
#include <climits>


std::vector<int> GreedySequental(std::vector<std::vector<int>>& graph) {
    int n = graph.size(); // число вершин
    std::vector<int> colors(n, -1); // массив цветов

    for (int vertex = 0; vertex < n; vertex++) {

        std::vector<bool> available(n, 0); // массив допустимых значений цветов
        for (int j : graph[vertex]) { //рассматриваем смежные вершины
            if (colors[j] != -1) // если покрашена
                available[colors[j]] = 1; // отмечаем цвет как занятый
        }

        int min_color = 0;
        while (available[min_color] == 1) //находим минимальный не занятый цвет
            min_color++;

        colors[vertex] = min_color; // присваиваем его текущей вершине

    }
    return colors;
}


std::vector<int> dsatur(std::vector<std::vector<int>>& graph) {
    int n = graph.size();
    std::vector<int> colors(n, -1);

    int vert = 0, mx = graph[0].size();
    for (int i = 0; i < n; i++)
        if (mx < graph[i].size()) {
            mx = graph[i].size();
            vert = i;
        }

    std::vector<int> pointers(n), cnt(n);
    std::vector<std::vector<bool>> saturation(n, std::vector<bool>(n));
    int colored = 0;
    while (colored < n) {

        std::vector<bool> available(n, 0);
        for (int i : graph[vert]) {
            if (colors[i] != -1)
                available[colors[i]] = 1;
        }

        int min_color = 0;
        while (available[min_color] == 1)
            min_color++;

        colors[vert] = min_color;
        colored++;

        for (int i : graph[vert]) {
            if (saturation[i][min_color] == 0)
                cnt[i]++;
            saturation[i][min_color] = 1;
        }

        int mx = -1, next_vertex = -1, deg = -1;
        for (int i = 0; i < n; i++) {
            if (colors[i] == -1 && (mx < cnt[i] ||
                                    mx == cnt[i] && (int)graph[i].size() > deg)) {
                mx = cnt[i];
                next_vertex = i;
                deg = graph[i].size();
            }
        }

        vert = next_vertex;

    }
    return colors;
}

std::vector<int> rlf_graph_coloring(std::vector<std::vector<int>>& graph) {
    int n = graph.size();
    std::vector<std::vector<bool>> adj(n, std::vector<bool>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < graph[i].size(); j++) {   // ← здесь graph[i].size(), а не graph.size()
            int neighbor = graph[i][j];
            adj[i][neighbor] = 1;
            adj[neighbor][i] = 1;
        }
    }

    int color = 0;
    std::vector<bool> U(n, true);
    std::vector<int> colors(n, 0);


    while (true) {
        bool U_empty = true;
        for (int i = 0; i < n; i++) {
            if (U[i]) { U_empty = false; break; }
        }
        if (U_empty) break;

        int v = -1;
        int max_deg = -1;
        for (int i = 0; i < n; i++) {
            if (U[i]) {
                int deg = 0;
                for (int j = 0; j < n; j++) {
                    if (U[j] && adj[i][j]) deg++;
                }
                if (deg > max_deg) {
                    max_deg = deg;
                    v = i;
                }
            }
        }

        std::vector<int> S;
        S.push_back(v);

        std::vector<int> A;
        for (int i = 0; i < n; i++) {
            if (U[i] && adj[v][i]) {
                A.push_back(i);
            }
        }


        std::vector<int> W;
        for (int i = 0; i < n; i++) {
            if (!U[i]) continue;
            bool in_S = (i == v);
            bool in_A = false;
            for (int a : A) {
                if (a == i) { in_A = true; break; }
            }
            if (!in_S && !in_A) {
                W.push_back(i);
            }
        }


        while (!W.empty()) {
            std::vector<int> d_A(W.size(), 0);
            int max_dA = -1;
            for (int idx = 0; idx < (int)W.size(); idx++) {
                int w = W[idx];
                int count = 0;
                for (int a : A) {
                    if (adj[w][a]) count++;
                }
                d_A[idx] = count;
                if (count > max_dA) max_dA = count;
            }


            int w_star = -1;
            int w_star_idx = -1;
            std::vector<int> candidates;
            for (int idx = 0; idx < (int)W.size(); idx++) {
                if (d_A[idx] == max_dA) {
                    candidates.push_back(idx);
                }
            }

            if (candidates.size() > 1) {
                int best_idx = -1;
                int best_deg = -1;
                for (int idx : candidates) {
                    int w = W[idx];
                    int deg = 0;
                    for (int j = 0; j < n; j++) {
                        if (U[j] && adj[w][j]) deg++;
                    }
                    if (deg > best_deg) {
                        best_deg = deg;
                        best_idx = idx;
                    }
                }
                w_star_idx = best_idx;
                w_star = W[best_idx];
            }
            else {
                w_star_idx = candidates[0];
                w_star = W[candidates[0]];
            }

            S.push_back(w_star);

            for (int x : W) {
                if (adj[w_star][x]) {
                    bool already_in_A = false;
                    for (int a : A) {
                        if (a == x) { already_in_A = true; break; }
                    }
                    if (!already_in_A) {
                        A.push_back(x);
                    }
                }
            }

            std::vector<int> new_W;
            for (int x : W) {
                if (x == w_star) continue;
                if (adj[w_star][x]) continue;
                new_W.push_back(x);
            }
            W = new_W;
        }

        for (int s : S) {
            colors[s] = color;
        }

        for (int s : S) {
            U[s] = false;
        }

        color++;
    }

    return colors;
}

int best_colors;
std::vector<int> best_solution;


void backtrack(int v, const std::vector<std::vector<int>>& edges,
               std::vector<int>& solution, int used) {
    int n = edges.size();

    // Отсечение: если уже использовано не меньше текущего рекорда — дальше бесполезно
    if (used >= best_colors) return;

    // Если все вершины раскрашены — обновляем рекорд
    if (v == n) {
        if (used < best_colors) {
            best_colors = used;
            best_solution = solution;
        }
        return;
    }

    // 1) Пробуем присвоить вершине v уже существующие цвета (0 .. used-1)
    for (int c = 0; c < used; ++c) {
        bool conflict = false;
        // Проверяем только уже раскрашенных соседей (индекс < v)
        for (int nb : edges[v]) {
            if (nb < v && solution[nb] == c) {
                conflict = true;
                break;
            }
        }
        if (!conflict) {
            solution[v] = c;
            backtrack(v + 1, edges, solution, used); // used не меняется
            solution[v] = -1;
        }
    }

    // 2) Пробуем ввести новый цвет (с номером used), если это может улучшить рекорд
    if (used + 1 < best_colors) {
        int new_color = used;
        // Для нового цвета конфликтов быть не может, так как он нигде не использован
        // (проверка не нужна, но для симметрии можно оставить)
        solution[v] = new_color;
        backtrack(v + 1, edges, solution, used + 1); // увеличиваем used
        solution[v] = -1;
    }
}



std::vector<int> SimpleBacktrack(const std::vector<std::vector<int>>& edges) {
    int n = edges.size();
    best_colors = n + 1;          // начальное значение больше возможного
    best_solution.clear();
    std::vector<int> solution(n, -1); // -1 означает "ещё не раскрашена"

    backtrack(0, edges, solution, 0);
    return best_solution;
}



int next_vertex(const std::vector<std::vector<int>>& edges,
                const std::vector<std::set<int>>& sat,
                const std::vector<int>& solution) {
    int mx = -1, chosen = -1, deg = -1;
    int n = edges.size();

    for (int i = 0; i < n; ++i) {
        if (solution[i] == -1) { // вершина ещё не раскрашена
            int sat_size = (int)sat[i].size();
            int edge_deg = (int)edges[i].size();
            if (sat_size > mx || (sat_size == mx && edge_deg > deg)) {
                mx = sat_size;
                chosen = i;
                deg = edge_deg;
            }
        }
    }
    return chosen;
}


void dsatur_backtrack(int v,
                      const std::vector<std::vector<int>>& edges,
                      std::vector<int>& solution,
                      std::vector<std::set<int>>& sat,
                      int used,
                      int colored) {
    // Отсечение: если использовано не меньше текущего рекорда – дальше нет смысла
    if (used >= best_colors) return;
    int n = edges.size();
    // Все вершины раскрашены – обновляем рекорд и сохраняем решение
    if (colored == n) {
        if (used < best_colors) {
            best_colors = used;
            best_solution = solution;
        }
        return;
    }

    // 1) Пробуем присвоить вершине v уже существующие цвета (0 .. used-1)
    for (int c = 0; c < used; ++c) {
        bool conflict = false;
        for (int nb : edges[v]) {
            if (solution[nb] == c) { // сосед уже имеет этот цвет – конфликт
                conflict = true;
                break;
            }
        }
        if (conflict) continue;

        // Применяем цвет
        solution[v] = c;
        // Обновляем sat для соседей (добавляем цвет c в их множества)
        for (int nb : edges[v]) {
            sat[nb].insert(c);
        }

        // Выбираем следующую вершину по DSATUR
        int next = next_vertex(edges, sat, solution);
        dsatur_backtrack(next, edges, solution, sat, used, colored + 1);

        // Откат (backtrack)
        for (int nb : edges[v]) {
            sat[nb].erase(c);
        }
        solution[v] = -1;
    }

    // 2) Пробуем ввести новый цвет (с номером used), если это может улучшить рекорд
    if (used + 1 < best_colors) {
        int new_color = used;
        bool conflict = false;
        for (int nb : edges[v]) {
            if (solution[nb] == new_color) {
                conflict = true;
                break;
            }
        }
        if (!conflict) {
            solution[v] = new_color;
            for (int nb : edges[v]) {
                sat[nb].insert(new_color);
            }

            int next = next_vertex(edges, sat, solution);
            dsatur_backtrack(next, edges, solution, sat, used + 1, colored + 1);

            for (int nb : edges[v]) {
                sat[nb].erase(new_color);
            }
            solution[v] = -1;
        }
    }
}



std::vector<int> DsaturBacktrack(const std::vector<std::vector<int>>& edges) {
    int n = (int)edges.size();
    best_colors = n + 1;
    best_solution.clear();

    std::vector<int> solution(n, -1);
    std::vector<std::set<int>> sat(n);


    int start = 0;
    int max_deg = -1;
    for (int i = 0; i < n; i++) {
        if ((int)edges[i].size() > max_deg) {
            max_deg = edges[i].size();
            start = i;
        }
    }

    solution[start] = 0;
    for (int nb : edges[start]) {
        sat[nb].insert(0);
    }

    int next = next_vertex(edges, sat, solution);
    dsatur_backtrack(next, edges, solution, sat, 1, 1);

    return best_solution;
}


std::vector<int> Mask_dp(std::vector<std::vector<bool>>& adj) {
    int n = (int)adj.size();
    int N = 1 << n;

    std::vector<int> X(N, INT_MAX);
    std::vector<int> take(N, -1);
    X[0] = 0;

    std::vector<bool> isIndependent(N, true);
    for (int mask = 0; mask < N; ++mask) {
        for (int i = 0; i < n && isIndependent[mask]; ++i) {
            if (!(mask & (1 << i))) continue;

            for (int j = i + 1; j < n; ++j) {
                if ((mask & (1 << j)) && adj[i][j]) {
                    isIndependent[mask] = false;
                    break;
                }
            }
        }
    }

    for (int mask = 1; mask < N; ++mask) {
        for (int sub = mask; sub; sub = (sub - 1) & mask) {
            if (!isIndependent[sub]) continue;

            int rest = mask ^ sub;
            if (X[rest] != INT_MAX && X[rest] + 1 < X[mask]) {
                X[mask] = X[rest] + 1;
                take[mask] = sub;
            }
        }
    }

    std::vector<int> color(n, -1);

    int mask = N - 1;
    int currentColor = 0;

    while (mask) {
        int sub = take[mask];

        for (int i = 0; i < n; ++i) {
            if (sub & (1 << i)) {
                color[i] = currentColor;
            }
        }

        mask ^= sub;
        ++currentColor;
    }

    return color;
}
