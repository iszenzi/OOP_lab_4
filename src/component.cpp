#include "lab04/component.hpp"

#include <cmath>
#include <istream>
#include <ostream>

namespace lab04 {

constexpr double kEpsilon = 1e-6;

Component::operator double() const {
    return metric();
}

bool Component::operator==(const Component& other) const {
    return std::abs(metric() - other.metric()) <= kEpsilon;
}

std::ostream& operator<<(std::ostream& out, const Component& component) {
    component.Print(out);
    return out; }

std::istream& operator>>(std::istream& in, Component& component) {
    component.Read(in);
    return in;
}

} 
