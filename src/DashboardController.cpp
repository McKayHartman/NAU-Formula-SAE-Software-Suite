#include "../include/DashboardController.h"

void ui(VehicleDataWrapper& vehicle_data) {
    auto dashboard = dashboard_Basic::create();

    int sim_RPM = 0;

    slint::Timer update_timer;

    update_timer.start(
        slint::TimerMode::Repeated,
        std::chrono::milliseconds(50),
        [&]() {
            sim_RPM = vehicle_data.get_data().rpm;
            dashboard->set_RPM(sim_RPM);
        }
    );

    dashboard->run();
}