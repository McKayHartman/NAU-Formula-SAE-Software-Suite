#include "./VehicleData.h"

#include <mutex>

class VehicleDataWrapper {
public:
    VehicleData get_data() const;
    void publish_data(VehicleData new_data);
private:
    std::mutex mutex;

    ////////////// MUTEX PROTECTED DATA //////////////
    VehicleData current_data;
    std::condition_variable ready_to_read;
    //////////////////////////////////////////////////
};