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
                        std::set<std::pair<int, int> > &visited) {
        visited.emplace(row, column);
        if (!onStep(row, column)) { //用户选择退出?
            return SearchResult::Cancelled;
        }

        if (row == exitRow && column == exitColumn) {
            return SearchResult::Found;
        }

        constexpr int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}}; //上下左右的方向
        for (const auto &direction: directions) {   //遍历上下左右,分别进行尝试
            const int nextRow = row + direction[0]; //下一个尝试的位置
            const int nextColumn = column + direction[1];
            if (!canEnter(nextRow, nextColumn) || visited.count({nextRow, nextColumn}) != 0) {  //不可达/已走过?跳过这次尝试
                continue;
            }

            const auto result = search(nextRow, nextColumn, exitRow, exitColumn,
                                       canEnter, onStep, visited);  //递归尝试,直至明确死路、不可达、已达,并return结果给result
            if (result != SearchResult::DeadEnd) {  //如果不为死路?要么找到了要么被关掉了,直接return
                return result;
            }
            if (!onStep(row, column)) { //被取消了?
                return SearchResult::Cancelled;
            }
        }
        return SearchResult::DeadEnd;   //完成了所有的递归尝试,没找到出口
    }
}

bool maze::findExit(const int row, const int column, const int exitRow, const int exitColumn,
                    const std::function<bool(int, int)> &canEnter,
                    const std::function<bool(int, int)> &onStep) {
    std::set<std::pair<int, int> > visited;
    return canEnter(row, column)
           && search(row, column, exitRow, exitColumn, canEnter, onStep, visited) == SearchResult::Found;
}
