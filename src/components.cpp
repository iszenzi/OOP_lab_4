#include "lab04/components.hpp"

#include <cmath>
#include <istream>
#include <limits>
#include <memory>
#include <numbers>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace lab04 {

static double AngularFrequency(double frequency) {
    return 2.0 * std::numbers::pi * frequency;
}

static double CapacitiveMetric(double capacitance, double frequency) {
    return 1.0 / (AngularFrequency(frequency) * capacitance);
}

static double InductiveMetric(double inductance, double frequency) {
    return AngularFrequency(frequency) * inductance;
}

static bool IsValidResistor(double resistance, double tolerance) {
    return std::isfinite(resistance) && resistance >= 0.0 && std::isfinite(tolerance) && tolerance >= 0.0;
}

static bool IsValidFrequency(double frequency) {
    return frequency > 0.0 && std::isfinite(AngularFrequency(frequency));
}

static bool IsValidCapacitor(double capacitance, double frequency) {
    if (!std::isfinite(capacitance) || capacitance <= 0.0 || !IsValidFrequency(frequency)) {
        return false;
    }

    const double metric = CapacitiveMetric(capacitance, frequency);
    return std::isfinite(metric) && metric > 0.0;
}

static bool IsValidInductor(double inductance, double frequency) {
    if (!std::isfinite(inductance) || inductance < 0.0 || !IsValidFrequency(frequency)) {
        return false;
    }

    const double metric = InductiveMetric(inductance, frequency);
    return std::isfinite(metric) && (inductance == 0.0 || metric > 0.0);
}

static bool ReadLabel(std::istream& in, std::string_view label) {
    in >> std::ws;
    for (const char expected : label) {
        if (in.get() != expected) {
            in.setstate(std::ios::failbit);
            return false;
        }
    }
    return true;
}

static bool ReadFlag(std::istream& in, bool& value) {
    std::string token;
    if (!(in >> token) || (token != "0" && token != "1")) {
        in.setstate(std::ios::failbit);
        return false;
    }
    value = token == "1";
    return true;
}

static bool ReadMetric(std::istream& in) {
    double metric{};
    return ReadLabel(in, "metric=") && (in >> metric) && ReadLabel(in, "Ohm");
}

static std::ostringstream MakeOutput(const std::ostream& out) {
    std::ostringstream text;
    text.imbue(out.getloc());
    text.precision(std::numeric_limits<double>::max_digits10);
    return text;
}

Resistor::Resistor(double resistance, double tolerance) : resistance_(resistance), tolerance_(tolerance) {
    if (!IsValidResistor(resistance, tolerance)) {
        throw std::invalid_argument("Invalid resistance or tolerance");
    }
}

double Resistor::metric() const {
    return resistance_;
}

std::unique_ptr<Component> Resistor::clone() const {
    return std::make_unique<Resistor>(*this);
}

double Resistor::tolerance() const {
    return tolerance_;
}

void Resistor::Print(std::ostream& out) const {
    auto text = MakeOutput(out);
    text << "Resistor: R=" << resistance_ << " tol=" << tolerance_ << "% metric=" << metric() << " Ohm";
    out << text.str();
}

void Resistor::Read(std::istream& in) {
    double resistance{};
    double tolerance{};
    in >> std::ws;
    const bool labeled = in.peek() == 'R';
    const bool read =
        labeled ? ReadLabel(in, "Resistor: R=") && (in >> resistance) && ReadLabel(in, "tol=") && (in >> tolerance) &&
                      ReadLabel(in, "%") && ReadMetric(in)
                : static_cast<bool>(in >> resistance >> tolerance);

    if (!read || !IsValidResistor(resistance, tolerance)) {
        in.setstate(std::ios::failbit);
        return;
    }
    resistance_ = resistance;
    tolerance_ = tolerance;
}

Capacitor::Capacitor(double capacitance, bool polar, double frequency)
    : capacitance_(capacitance), polar_(polar), frequency_(frequency) {
    if (!IsValidCapacitor(capacitance, frequency)) {
        throw std::invalid_argument("Invalid capacitance or frequency");
    }
}

double Capacitor::metric() const {
    return CapacitiveMetric(capacitance_, frequency_);
}

std::unique_ptr<Component> Capacitor::clone() const {
    return std::make_unique<Capacitor>(*this);
}

bool Capacitor::isElectrolytic() const {
    return polar_;
}

void Capacitor::Print(std::ostream& out) const {
    auto text = MakeOutput(out);
    text << "Capacitor: C=" << capacitance_ << " F polar=" << static_cast<int>(polar_) << " metric=" << metric()
         << " Ohm";
    out << text.str();
}

void Capacitor::Read(std::istream& in) {
    double capacitance{};
    bool polar{};
    in >> std::ws;
    const bool labeled = in.peek() == 'C';
    const bool read =
        labeled ? ReadLabel(in, "Capacitor: C=") && (in >> capacitance) && ReadLabel(in, "F") &&
                      ReadLabel(in, "polar=") && ReadFlag(in, polar) && ReadMetric(in)
                : (in >> capacitance) && ReadFlag(in, polar);

    if (!read || !IsValidCapacitor(capacitance, frequency_)) {
        in.setstate(std::ios::failbit);
        return;
    }
    capacitance_ = capacitance;
    polar_ = polar;
}

Inductor::Inductor(double inductance, bool air_core, double frequency)
    : inductance_(inductance), air_core_(air_core), frequency_(frequency) {
    if (!IsValidInductor(inductance, frequency)) {
        throw std::invalid_argument("Invalid inductance or frequency");
    }
}

double Inductor::metric() const {
    return InductiveMetric(inductance_, frequency_);
}

std::unique_ptr<Component> Inductor::clone() const {
    return std::make_unique<Inductor>(*this);
}

bool Inductor::isAirCore() const {
    return air_core_;
}

void Inductor::Print(std::ostream& out) const {
    auto text = MakeOutput(out);
    text << "Inductor: L=" << inductance_ << " H air_core=" << static_cast<int>(air_core_) << " metric=" << metric()
         << " Ohm";
    out << text.str();
}

void Inductor::Read(std::istream& in) {
    double inductance{};
    bool air_core{};
    in >> std::ws;
    const bool labeled = in.peek() == 'I';
    const bool read =
        labeled ? ReadLabel(in, "Inductor: L=") && (in >> inductance) && ReadLabel(in, "H") &&
                      ReadLabel(in, "air_core=") && ReadFlag(in, air_core) && ReadMetric(in)
                : (in >> inductance) && ReadFlag(in, air_core);

    if (!read || !IsValidInductor(inductance, frequency_)) {
        in.setstate(std::ios::failbit);
        return;
    }
    inductance_ = inductance;
    air_core_ = air_core;
}

}  // namespace lab04
