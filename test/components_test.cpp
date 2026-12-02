#include "lab04/components.hpp"

#include <sstream>
#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

#include "lab04/component.hpp"

namespace lab04 {

TEST(ComponentsTest, ResistorMetricAndTolerance) {
    const Resistor resistor(220.0, 5.0);

    EXPECT_DOUBLE_EQ(resistor.metric(), 220.0);
    EXPECT_DOUBLE_EQ(resistor.tolerance(), 5.0);
    EXPECT_DOUBLE_EQ(Resistor{}.metric(), 0.0);
}

TEST(ComponentsTest, CapacitorMetricAndPolarity) {
    const Capacitor capacitor(1e-6, true, 1000.0);

    EXPECT_NEAR(capacitor.metric(), 159.154943, 1e-6);
    EXPECT_TRUE(capacitor.isElectrolytic());
}

TEST(ComponentsTest, InductorMetricAndCore) {
    const Inductor inductor(0.01, true, 1000.0);

    EXPECT_NEAR(inductor.metric(), 62.831853, 1e-6);
    EXPECT_TRUE(inductor.isAirCore());
    EXPECT_DOUBLE_EQ(Inductor{}.metric(), 0.0);
}

TEST(ComponentsTest, ComparesAndConvertsByMetric) {
    const Resistor resistor(100.0, 5.0);
    const Component& component = resistor;

    EXPECT_EQ(component, Resistor(100.0000005, 1.0));
    EXPECT_NE(component, Resistor(101.0, 5.0));
    EXPECT_DOUBLE_EQ(static_cast<double>(component), 100.0);
}

TEST(ComponentsTest, ReadsFieldsAndRoundTripsPrintOutput) {
    Resistor resistor;
    Capacitor capacitor;
    Inductor inductor;
    std::istringstream input("220 5\n0.25 1\n0.125 1");

    ASSERT_TRUE(input >> resistor >> capacitor >> inductor);
    EXPECT_DOUBLE_EQ(resistor.metric(), 220.0);
    EXPECT_NEAR(capacitor.metric(), 0.00063662, 1e-9);
    EXPECT_NEAR(inductor.metric(), 785.398163, 1e-6);

    std::stringstream output;
    output << resistor << '\n' << capacitor << '\n' << inductor;
    const std::string text = output.str();
    EXPECT_NE(text.find("Resistor: R=220 tol=5%"), std::string::npos);
    EXPECT_NE(text.find("Capacitor: C=0.25 F polar=1"), std::string::npos);
    EXPECT_NE(text.find("Inductor: L=0.125 H air_core=1"), std::string::npos);

    Resistor restored_resistor;
    Capacitor restored_capacitor;
    Inductor restored_inductor;
    ASSERT_TRUE(output >> restored_resistor >> restored_capacitor >> restored_inductor);
    EXPECT_DOUBLE_EQ(restored_resistor.metric(), resistor.metric());
    EXPECT_DOUBLE_EQ(restored_capacitor.metric(), capacitor.metric());
    EXPECT_DOUBLE_EQ(restored_inductor.metric(), inductor.metric());
}

TEST(ComponentsTest_Throw, RejectsInvalidDimensions) {
    EXPECT_THROW(Resistor(-1.0, 5.0), std::invalid_argument);
    EXPECT_THROW(Capacitor(0.0, false), std::invalid_argument);
    EXPECT_THROW(Capacitor(-1e-6, false), std::invalid_argument);
    EXPECT_THROW(Inductor(-0.01, true), std::invalid_argument);
}

}  // namespace lab04
