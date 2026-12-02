#include "../include/DashboardController.h"



DashboardUI::DashboardUI(VehicleDataWrapper &Wrapper) : Wrapper_(Wrapper) {}

void DashboardUI::run() {
    
    dashboard_ = new Fl_Double_Window(0,0, Constants::screen_res_w, Constants::screen_res_h);
    rpm_ = new Fl_Box(0, Constants::screen_res_h/40, Constants::screen_res_w, Constants::screen_res_h / 5);
    gearpos_ = new Fl_Box(0, Constants::screen_res_h / 5, Constants::screen_res_w, Constants::screen_res_h / 2);
    speed_ =new Fl_Box(0, Constants::screen_res_h - Constants::screen_res_h / 5, Constants::screen_res_w, Constants::screen_res_h / 6);

    rpm_->box(FL_FLAT_BOX);
    rpm_->label("0");
    rpm_->labelsize(Constants::screen_res_w / 15);
    rpm_->labelfont(FL_HELVETICA_BOLD);
    rpm_->align(FL_ALIGN_CENTER | FL_ALIGN_INSIDE);

    gearpos_->box(FL_FLAT_BOX);
    gearpos_->label("N");
    gearpos_->labelsize(Constants::screen_res_w / 10);
    gearpos_->labelfont(FL_HELVETICA_BOLD);
    gearpos_->align(FL_ALIGN_CENTER | FL_ALIGN_INSIDE);

    speed_->box(FL_FLAT_BOX);
    speed_->label("0");
    speed_->labelsize(Constants::screen_res_w / 15);
    speed_->labelfont(FL_HELVETICA_BOLD);
    speed_->align(FL_ALIGN_CENTER | FL_ALIGN_INSIDE);

    dashboard_->show();


    running_ = true;
    
    Fl::add_timeout(1.0 / Constants::hertz, timer, this);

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
    rpm_->copy_label(i_to_s_buffer);

    int gear_data = 1;
    snprintf(i_to_s_buffer, sizeof(i_to_s_buffer), "%d", gear_data);
    gearpos_->copy_label(i_to_s_buffer);

    int speed_data = 0;
    snprintf(i_to_s_buffer, sizeof(i_to_s_buffer), "%d", speed_data);
    speed_->copy_label(i_to_s_buffer);
    
    

    Fl::repeat_timeout(1.0 / Constants::hertz, timer, this);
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
