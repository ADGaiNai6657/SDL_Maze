#ifndef MAZESOLVER_H
#define MAZESOLVER_H

#include <functional>

namespace maze {

// canEnter 判断相邻格是否合法。onStep 通知前进或回退，返回 false 时取消搜索。
bool findExit(int row, int column, int exitRow, int exitColumn,
              const std::function<bool(int, int)> &canEnter,
              const std::function<bool(int, int)> &onStep);

}

#endif
