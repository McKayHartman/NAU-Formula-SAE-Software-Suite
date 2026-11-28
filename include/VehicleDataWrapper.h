#include "./VehicleData.h"

#include <mutex>

class VehicleDataWrapper {
public:
    VehicleDataWrapper();
    ~VehicleDataWrapper();

    VehicleData get_data();
    void publish_data(VehicleData new_data);
private:
    VehicleData current_data;
    std::mutex mutex;
};