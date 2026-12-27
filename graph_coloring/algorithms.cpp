#include <vector>
#include <set>
#include <climits>
#include <random>
#include <algorithm>
#include <cstdint>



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
        for (int j = 0; j < graph[i].size(); j++) {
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
    best_colors = n + 1;
    best_solution.clear();
    std::vector<int> solution(n, -1);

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



// Ядро TABUCOL: одна попытка найти правильную k-раскраску (k фиксировано).
// colors — текущая раскраска (инициализируется случайно),
// bestF/bestColors — лучшая частичная раскраска, найденная за nbmax итераций.
// Возвращает true, если получена правильная k-раскраска (currentF == 0).
static bool tabucolRunK(const std::vector<std::vector<int>>& adj,
                        int k,
                        int nbmax,
                        int tabuTenure,
                        std::mt19937& rng,
                        std::vector<int>& colors,
                        int& bestF,
                        std::vector<int>& bestColors)
{
    int n = (int)adj.size();

    // Случайная начальная k-раскраска
    colors.assign(n, 0);
    for (int v = 0; v < n; ++v) {
        colors[v] = (int)(rng() % (std::int32_t)k);
    }

    // conflictCount[v] = число соседей v того же цвета
    std::vector<int> conflictCount(n, 0);
    int currentF = 0; // число конфликтных рёбер

    for (int v = 0; v < n; ++v) {
        for (int u : adj[v]) {
            if (u > v && colors[u] == colors[v]) {
                ++currentF;
                ++conflictCount[v];
                ++conflictCount[u];
            }
        }
    }

    // tabu[v][c] = итерация, до которой (включительно)
    // запрещено красить вершину v в цвет c
    std::vector<std::vector<int>> tabu(n, std::vector<int>(k, -1));

    bestF = currentF;
    bestColors = colors;

    // Список конфликтующих вершин поддерживается инкрементально
    // (эквивалент полного сканирования на каждой итерации, но O(1) на обновление)
    std::vector<int> candidates;
    candidates.reserve(n);
    std::vector<int> confPos(n, -1); // позиция вершины в candidates или -1

    for (int v = 0; v < n; ++v) {
        if (conflictCount[v] > 0) {
            confPos[v] = (int)candidates.size();
            candidates.push_back(v);
        }
    }

    auto syncCandidate = [&](int x) {
        if (conflictCount[x] > 0 && confPos[x] == -1) {
            confPos[x] = (int)candidates.size();
            candidates.push_back(x);
        }
        else if (conflictCount[x] == 0 && confPos[x] != -1) {
            int p = confPos[x];
            int last = candidates.back();
            candidates[p] = last;
            confPos[last] = p;
            candidates.pop_back();
            confPos[x] = -1;
        }
    };

    std::vector<int> cnt(k, 0);

    for (int iter = 0; iter < nbmax && currentF > 0; ++iter) {
        if (candidates.empty()) break;

        int v = candidates[rng() % candidates.size()];

        // Считаем, сколько соседей v имеют каждый цвет
        std::fill(cnt.begin(), cnt.end(), 0);
        for (int u : adj[v]) {
            ++cnt[colors[u]];
        }

        int old = colors[v];
        int base = cnt[old]; // текущее число конфликтов у v

        int bestAllowedC = -1;
        int bestAllowedF = INT_MAX;

        int bestAnyC = -1;
        int bestAnyF = INT_MAX;

        // Перебираем все возможные новые цвета для v
        for (int c = 0; c < k; ++c) {
            if (c == old) continue;

            int candF = currentF + cnt[c] - base;

            bool isTabu = (tabu[v][c] >= iter);

            // Aspiration level:
            // запрещённый ход можно сделать, если он улучшает bestF
            bool aspiration = (candF < bestF);

            if (!isTabu || aspiration) {
                if (candF < bestAllowedF ||
                    (candF == bestAllowedF && (rng() & 1u))) {
                    bestAllowedF = candF;
                    bestAllowedC = c;
                }
            }

            // Запасной лучший ход на случай, если все ходы tabu
            if (candF < bestAnyF || (candF == bestAnyF && (rng() & 1u))) {
                bestAnyF = candF;
                bestAnyC = c;
            }
        }

        // Если все ходы запрещены, берём лучший запрещённый
        if (bestAllowedC == -1) {
            bestAllowedC = bestAnyC;
            bestAllowedF = bestAnyF;
        }

        if (bestAllowedC == -1) break; // например, k == 1

        int newC = bestAllowedC;

        // Обновляем число конфликтов и conflictCount
        for (int u : adj[v]) {
            bool before = (colors[u] == old);
            bool after = (colors[u] == newC);

            if (before && !after) {
                --currentF;
                --conflictCount[v];
                --conflictCount[u];
            }
            else if (!before && after) {
                ++currentF;
                ++conflictCount[v];
                ++conflictCount[u];
            }
        }

        // Синхронизируем список кандидатов
        syncCandidate(v);
        for (int u : adj[v]) syncCandidate(u);

        colors[v] = newC;

        // Запрещаем на несколько итераций вернуть v в старый цвет
        tabu[v][old] = iter + tabuTenure;

        if (currentF < bestF) {
            bestF = currentF;
            bestColors = colors;
        }
    }

    return currentF == 0;
}

std::vector<int> Tabucol(const std::vector<std::vector<int>>& adj,
                         int nbmax = 200000,
                         int tabuTenure = 7)
{
    int n = (int)adj.size();

    if (n == 0) return {};

    // Случайное зерно — каждый запуск недетерминирован
    std::mt19937 rng(std::random_device{}());

    // Лучшая из неудачных попыток (на случай, если раскраска не найдётся)
    int bestConflicts = INT_MAX;
    std::vector<int> bestOverallColors;

    // Перебор k от меньшего к большему
    for (int k = 1; k <= n; ++k) {
        std::vector<int> colors;
        int bestF = 0;
        std::vector<int> bestColors;

        // Для этого k корректная раскраска нашлась — это и есть ответ,
        // дальше k перебирать не нужно
        if (tabucolRunK(adj, k, nbmax, tabuTenure, rng, colors, bestF, bestColors)) {
            return colors;
        }

        // Не нашли — запомним лучшую попытку для этого k
        if (bestF < bestConflicts) {
            bestConflicts = bestF;
            bestOverallColors = bestColors;
        }
    }

    // Корректная раскраска не найдена ни для какого k —
    // возвращаем лучшую из найденных
    return bestOverallColors;
}

// Поиск правильной k-раскраски с фиксированным числом цветов k
// (одно ядро TABUCOL; используется в экспериментах по подбору параметров).
std::vector<int> TabucolFixedK(const std::vector<std::vector<int>>& adj,
                               int k,
                               int nbmax = 200000,
                               int tabuTenure = 7)
{
    if (adj.empty() || k <= 0) return {};

    std::mt19937 rng(std::random_device{}());

    std::vector<int> colors;
    int bestF = 0;
    std::vector<int> bestColors;

    if (tabucolRunK(adj, k, nbmax, tabuTenure, rng, colors, bestF, bestColors)) {
        return colors;
    }
    return {};
}

