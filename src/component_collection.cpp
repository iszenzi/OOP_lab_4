#include "lab04/component_collection.hpp"

#include <cstddef>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>

namespace lab04 {

ComponentCollection::ComponentCollection(const ComponentCollection& other)
    : data_(other.capacity_ == 0 ? nullptr : std::make_unique<Entry[]>(other.capacity_)),
      size_(other.size_),
      capacity_(other.capacity_) {
    for (std::size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i]->clone();
    }
}

ComponentCollection::ComponentCollection(ComponentCollection&& other) noexcept
    : data_(std::move(other.data_)),
      size_(std::exchange(other.size_, 0)),
      capacity_(std::exchange(other.capacity_, 0)) {}

ComponentCollection::~ComponentCollection() = default;

ComponentCollection& ComponentCollection::operator=(const ComponentCollection& other) {
    if (this != &other) {
        *this = ComponentCollection(other);
    }
    return *this;
}

ComponentCollection& ComponentCollection::operator=(ComponentCollection&& other) noexcept {
    if (this != &other) {
        data_ = std::move(other.data_);
        size_ = std::exchange(other.size_, 0);
        capacity_ = std::exchange(other.capacity_, 0);
    }
    return *this;
}

bool ComponentCollection::Add(std::unique_ptr<Component> component) {
    if (!component) {
        return false;
    }
    if (size_ == capacity_) {
        Grow();
    }
    data_[size_] = std::move(component);
    ++size_;
    return true;
}

bool ComponentCollection::Remove(std::size_t index) noexcept {
    if (index >= size_) {
        return false;
    }
    for (std::size_t i = index; i + 1 < size_; ++i) {
        data_[i] = std::move(data_[i + 1]);
    }
    --size_;
    data_[size_].reset();
    return true;
}

std::size_t ComponentCollection::size() const noexcept {
    return size_;
}

const Component& ComponentCollection::at(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Component index out of range");
    }
    return *data_[index];
}

double ComponentCollection::TotalMetric() const {
    double total{};
    for (std::size_t i = 0; i < size_; ++i) {
        total += data_[i]->metric();
    }
    return total;
}

void ComponentCollection::Grow() {
    if (capacity_ > std::numeric_limits<std::size_t>::max() / 2) {
        throw std::length_error("Component collection is too large");
    }
    const std::size_t capacity = capacity_ == 0 ? 1 : capacity_ * 2;
    auto data = std::make_unique<Entry[]>(capacity);
    for (std::size_t i = 0; i < size_; ++i) {
        data[i] = std::move(data_[i]);
    }
    data_ = std::move(data);
    capacity_ = capacity;
}

}  // namespace lab04
