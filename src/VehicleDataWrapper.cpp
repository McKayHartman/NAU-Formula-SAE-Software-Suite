#include "../include/VehicleDataWrapper.h"

VehicleData VehicleDataWrapper::get_data() const {
    std::lock_guard lk(this->mutex);
    return this->current_data;
}

void VehicleDataWrapper::publish_data(VehicleData new_data) {
    {
        std::lock_guard lk(this->mutex);
        this->current_data = new_data;
        version++;
    }
    this->ready_to_read.notify_all();
}