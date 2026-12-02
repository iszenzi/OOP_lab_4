#include <cstddef>
#include <exception>
#include <iostream>
#include <memory>

#include "lab04/component.hpp"
#include "lab04/component_collection.hpp"
#include "lab04/components.hpp"

namespace lab04 {

static void PrintCharacteristic(const Component& component) {
    if (const auto* resistor = dynamic_cast<const Resistor*>(&component)) {
        std::cout << "Допуск: " << resistor->tolerance() << "%\n";
    } else if (const auto* capacitor = dynamic_cast<const Capacitor*>(&component)) {
        std::cout << "Электролитический: " << capacitor->isElectrolytic() << '\n';
    } else if (const auto* inductor = dynamic_cast<const Inductor*>(&component)) {
        std::cout << "Воздушный сердечник: " << inductor->isAirCore() << '\n';
    }
}

}  // namespace lab04

int main() {
    try {
        lab04::ComponentCollection components;
        components.Add(std::make_unique<lab04::Resistor>(100.0, 5.0));
        components.Add(std::make_unique<lab04::Capacitor>(1e-6, true));
        components.Add(std::make_unique<lab04::Inductor>(0.01, true));

        std::cout << "Лабораторная работа 4. Вариант 20\n";
        std::cout << "Частота: " << lab04::kDefaultFrequencyHz << " Гц\n\n" << std::boolalpha;
        for (std::size_t i = 0; i < components.size(); ++i) {
            const lab04::Component& component = components.at(i);
            std::cout << component << '\n';
            lab04::PrintCharacteristic(component);
        }

        std::cout << "\nСумма модулей импеданса: " << components.TotalMetric() << " Ом\n";
        const auto copy = components.at(1).clone();
        std::cout << "Копия конденсатора: " << *copy << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
