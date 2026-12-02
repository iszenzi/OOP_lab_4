#pragma once

#include <cstddef>
#include <memory>

#include "lab04/component.hpp"

namespace lab04 {

class ComponentCollection {
public:
    ComponentCollection() = default;
    ComponentCollection(const ComponentCollection& other);
    ComponentCollection(ComponentCollection&& other) noexcept;
    ~ComponentCollection();

    ComponentCollection& operator=(const ComponentCollection& other);
    ComponentCollection& operator=(ComponentCollection&& other) noexcept;

    bool Add(std::unique_ptr<Component> component);
    bool Remove(std::size_t index) noexcept;

    std::size_t size() const noexcept;
    const Component& at(std::size_t index) const;
    double TotalMetric() const;

private:
    void Grow();

    using Entry = std::unique_ptr<Component>;
    std::unique_ptr<Entry[]> data_;
    std::size_t size_{};
    std::size_t capacity_{};
};

}  // namespace lab04
