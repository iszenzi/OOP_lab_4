#include "lab04/component_collection.hpp"

#include <cstddef>
#include <memory>

#include <gtest/gtest.h>

#include "lab04/components.hpp"

namespace lab04 {

TEST(ComponentCollectionTest, EmptyCollectionHasZeroMetric) {
    const ComponentCollection collection;

    EXPECT_EQ(collection.size(), 0U);
    EXPECT_DOUBLE_EQ(collection.TotalMetric(), 0.0);
}

TEST(ComponentCollectionTest, SumsMetricsAndRemovesAnElement) {
    ComponentCollection collection;
    ASSERT_TRUE(collection.Add(std::make_unique<Resistor>(100.0, 5.0)));
    ASSERT_TRUE(collection.Add(std::make_unique<Capacitor>(1e-6, true)));
    ASSERT_TRUE(collection.Add(std::make_unique<Inductor>(0.01, false)));

    EXPECT_EQ(collection.size(), 3U);
    EXPECT_NEAR(collection.TotalMetric(), 321.986796, 1e-6);

    ASSERT_TRUE(collection.Remove(1));
    EXPECT_EQ(collection.size(), 2U);
    EXPECT_NEAR(collection.TotalMetric(), 162.831853, 1e-6);
}

TEST(ComponentCollectionTest, CopyClonesComponentsWithTheirOriginalTypes) {
    ComponentCollection original;
    ASSERT_TRUE(original.Add(std::make_unique<Resistor>(100.0, 5.0)));
    ASSERT_TRUE(original.Add(std::make_unique<Capacitor>(1e-6, true)));
    ASSERT_TRUE(original.Add(std::make_unique<Inductor>(0.01, false)));

    ComponentCollection copy;
    copy = original;

    ASSERT_EQ(copy.size(), original.size());
    EXPECT_NE(dynamic_cast<const Resistor*>(&copy.at(0)), nullptr);
    EXPECT_NE(dynamic_cast<const Capacitor*>(&copy.at(1)), nullptr);
    EXPECT_NE(dynamic_cast<const Inductor*>(&copy.at(2)), nullptr);
    for (std::size_t i = 0; i < original.size(); ++i) {
        const auto& source = original.at(i);
        const auto& cloned = copy.at(i);
        EXPECT_NE(&source, &cloned);
        EXPECT_DOUBLE_EQ(cloned.metric(), source.metric());
    }
}

TEST(ComponentCollectionTest_Fail, WrongDowncastReturnsNull) {
    ComponentCollection collection;
    ASSERT_TRUE(collection.Add(std::make_unique<Resistor>(100.0, 5.0)));

    EXPECT_EQ(dynamic_cast<const Capacitor*>(&collection.at(0)), nullptr);
}

}  // namespace lab04
