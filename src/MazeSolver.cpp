#include "MazeSolver.h"

#include <set>
#include <utility>

namespace {

enum class SearchResult {
    Found,
    DeadEnd,
    Cancelled
};

// 每格只搜索一次。子分支无解时，先回到当前格，再尝试下一个方向。
SearchResult search(int row, int column, const int exitRow, const int exitColumn,
                    const std::function<bool(int, int)> &canEnter,
                    const std::function<bool(int, int)> &onStep,
                    std::set<std::pair<int, int>> &visited) {
    visited.emplace(row, column);
    if (!onStep(row, column)) {
        return SearchResult::Cancelled;
    }
    if (row == exitRow && column == exitColumn) {
        return SearchResult::Found;
    }

    constexpr int directions[][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (const auto &direction : directions) {
        const int nextRow = row + direction[0];
        const int nextColumn = column + direction[1];
        if (!canEnter(nextRow, nextColumn) || visited.count({nextRow, nextColumn}) != 0) {
            continue;
        }

        const auto result = search(nextRow, nextColumn, exitRow, exitColumn,
                                   canEnter, onStep, visited);
        if (result != SearchResult::DeadEnd) {
            return result;
        }
        if (!onStep(row, column)) {
            return SearchResult::Cancelled;
        }
    }
    return SearchResult::DeadEnd;
}
}

bool maze::findExit(const int row, const int column, const int exitRow, const int exitColumn,
                    const std::function<bool(int, int)> &canEnter,
                    const std::function<bool(int, int)> &onStep) {
    std::set<std::pair<int, int>> visited;
    return canEnter(row, column)
        && search(row, column, exitRow, exitColumn, canEnter, onStep, visited) == SearchResult::Found;
}
