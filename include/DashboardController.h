#pragma once
#include "VehicleDataWrapper.h"
#include <atomic>
#include <chrono>
#include <Fl/Fl.H>
#include <Fl/Fl_Double_Window.H>
#include <Fl/Fl_Box.H>
#include <Fl/Fl_Progress.H>

namespace Constants {
    inline constexpr int hertz {20};
    inline constexpr int screen_res_w {1200};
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
        Fl_Box *rpm_{nullptr};
        Fl_Box *gearpos_{nullptr};
        Fl_Box *speed_{nullptr};
        Fl_Progress *rpmbar_{nullptr};
        static void timer(void* userdata);

        void update();
};