#include <gtest/gtest.h>
#include <thread>
#include "VehicleDataWrapper.h"


TEST(VehicleDataWrapper, ReturnsLastPublished) {
    VehicleDataWrapper w;
    VehicleData d{};
    d.rpm = 1;
    d.tps = 2;
    d.map = 3;
    w.publish_data(d);
    VehicleData out = w.get_data();
    EXPECT_EQ(out.rpm, d.rpm);
    EXPECT_EQ(out.tps, d.tps);
    EXPECT_EQ(out.map, d.map);
}

TEST(VehicleDataWrapper, ConcurrentPublishAndRead) {
    VehicleDataWrapper w;
    std::atomic<bool> stop{false};

    std::thread producer([&]{
        VehicleData d{};
        while (!stop) w.publish_data(d);
    });
    for (int i = 0; i < 100000; ++i) (void)w.get_data();

    stop = true;
    producer.join();
    SUCCEED();
}


TEST(VehicleDataWrapper, NoTornReads) {
    VehicleDataWrapper w;
    std::atomic<bool> stop{false};

    std::thread producer([&] {
        for (int i = 1; !stop; ++i) {
            VehicleData d{};
            d.rpm = i;
            d.tps = i;
            d.map = i;   
            w.publish_data(d);
        }
    });

    int torn = 0;
    for (int i = 0; i < 100000; ++i) {
        VehicleData out = w.get_data();
        if (out.rpm != out.tps || out.tps != out.map) ++torn;
    }

    stop = true;
    producer.join();
    EXPECT_EQ(torn, 0);
}