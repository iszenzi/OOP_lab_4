#pragma once

#include <iosfwd>
#include <memory>

namespace lab04 {

class Component {
public:
    virtual ~Component() = default;

    virtual double metric() const = 0;
    virtual std::unique_ptr<Component> clone() const = 0;
    explicit operator double() const;
    bool operator==(const Component& other) const;

protected:
    Component() = default;
    Component(const Component&) = default;
    Component& operator=(const Component&) = default;

private:
    virtual void Print(std::ostream& out) const = 0;
    virtual void Read(std::istream& in) = 0;

    friend std::ostream& operator<<(std::ostream& out, const Component& component);
    friend std::istream& operator>>(std::istream& in, Component& component);
};

std::ostream& operator<<(std::ostream& out, const Component& component);
std::istream& operator>>(std::istream& in, Component& component);

}  // namespace lab04
