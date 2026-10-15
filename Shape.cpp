#include "Shape.h"

#include <iomanip>
#include <iostream>
#include <sstream>

std::string formatNumber(double value)
{
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << value;
    return oss.str();
}

// 操作符重载：输出“名称（参数）”，如“正方形（边长 = 5.00）”
std::ostream& operator<<(std::ostream& os, const Shape& shape)
{
    os << shape.name() << "（" << shape.params() << "）";
    return os;
}
