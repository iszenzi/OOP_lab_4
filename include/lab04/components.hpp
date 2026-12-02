#pragma once

#include <iosfwd>
#include <memory>

#include "lab04/component.hpp"

namespace lab04 {

inline constexpr double kDefaultFrequencyHz = 1000.0;

class Resistor final : public Component {
public:
    Resistor() = default;
    Resistor(double resistance, double tolerance);

    double metric() const override;
    std::unique_ptr<Component> clone() const override;
    double tolerance() const;

private:
    void Print(std::ostream& out) const override;
    void Read(std::istream& in) override;

    double resistance_{};
    double tolerance_{};
};

class Capacitor final : public Component {
public:
    Capacitor() = default;
    Capacitor(double capacitance, bool polar, double frequency = kDefaultFrequencyHz);

    double metric() const override;
    std::unique_ptr<Component> clone() const override;
    bool isElectrolytic() const;

private:
    void Print(std::ostream& out) const override;
    void Read(std::istream& in) override;

    double capacitance_{1e-6};
    bool polar_{};
    double frequency_{kDefaultFrequencyHz};
};

class Inductor final : public Component {
public:
    Inductor() = default;
    Inductor(double inductance, bool air_core, double frequency = kDefaultFrequencyHz);

    double metric() const override;
    std::unique_ptr<Component> clone() const override;
    bool isAirCore() const;

private:
    void Print(std::ostream& out) const override;
    void Read(std::istream& in) override;

    double inductance_{};
    bool air_core_{};
    double frequency_{kDefaultFrequencyHz};
};

}  // namespace lab04
