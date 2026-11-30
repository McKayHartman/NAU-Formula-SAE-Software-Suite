#pragma once
#include "VehicleDataWrapper.h"
#include <atomic>
#include <chrono>
#include <Fl/Fl.H>
#include <Fl/Fl_Double_Window.H>
#include <Fl/Fl_Output.H>

namespace Constants {
    inline constexpr int hertz {20};
    inline constexpr int screen_res_w {400};
    inline constexpr int screen_res_h {400};
}

class DashboardUI {
    public:
        explicit DashboardUI(VehicleDataWrapper& Wrapper);

        void run();
        void stop();
    private:
        VehicleDataWrapper& Wrapper_;

        std::atomic<bool> running_{false};

        Fl_Double_Window *dashboard_{nullptr};
        Fl_Output *rpm_{nullptr};

        static void timer(void* userdata);

        void update();
};