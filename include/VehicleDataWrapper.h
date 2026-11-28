#include "./VehicleData.h"

#pragma once

#include <mutex>
#include <condition_variable>

class VehicleDataWrapper {
public:
    VehicleData get_data();
    void publish_data(VehicleData new_data);
private:
    std::mutex mutex;

    ////////////// MUTEX PROTECTED DATA //////////////
    VehicleData current_data;
    std::condition_variable ready_to_read;
    //////////////////////////////////////////////////
};