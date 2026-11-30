#include "../include/DashboardController.h"



DashboardUI::DashboardUI(VehicleDataWrapper &Wrapper) : Wrapper_(Wrapper) {}

void DashboardUI::run() {
    
    dashboard_ = new Fl_Double_Window(0,0, Constants::screen_res_w, Constants::screen_res_h);
    rpm_ = new Fl_Output(0,0, Constants::screen_res_w / 7, Constants::screen_res_h * .9);
    
    rpm_->value("0");
    
    dashboard_->show();


    running_ = true;
    
    Fl::add_timeout(1 / Constants::hertz, timer, this);

    Fl::run();

    running_ = false;

    Fl::remove_timeout(timer, this);
}

void DashboardUI::timer(void* userdata) {
    auto* self = static_cast<DashboardUI*>(userdata);
    self->update();
}

void DashboardUI::update() {
    int RPM_data = Wrapper_.get_data().rpm;

    char i_to_s_buffer[32];
    snprintf(i_to_s_buffer, sizeof(i_to_s_buffer), "%d", RPM_data);
    rpm_->value(i_to_s_buffer);

    Fl::repeat_timeout(1/ Constants::hertz, timer, this);
}

void DashboardUI::stop() {
    if(running_){
        running_ = false;
        Fl::awake([](void* userdata) {
            auto* win = static_cast<Fl_Double_Window*>(userdata);
            if (win) win->hide();
        }, dashboard_);
    }
}
