#pragma once
#include "lvgl_.h"
#include <string>
#include <vector>

class gui_frontend
{
private:
	lv_style_t style_btn;
	lv_obj_t *button[10];
	lv_obj_t *attenuator_slider{nullptr}, *attenuator_slider_label;
	lv_group_t *m_button_group{nullptr};
	int att_steps, att_max, att_min;
	
	int ibuttons{0};
	const int number_of_buttons{4};
	std::vector<std::string> antennas;
	
	static constexpr int pre_amp_button = 0;
	static constexpr int ant1_button = 1;
	static constexpr int ant2_button = 2;
	static constexpr int split_button = 3;
	
	void button_handler_class(lv_event_t *e);
	void attenuator_slider_event_class(lv_event_t *e);
	
public:
	void init(lv_obj_t *o_tab, lv_obj_t *tabbuttons, lv_coord_t w);
	void check_preamp();
	void check_attenuator();
	void add_antenna(std::string ant);
	void reset_antenna();
	void set_attenuator_slider(int value);
	
	static constexpr auto button_handler = EventHandler<gui_frontend, &gui_frontend::button_handler_class>::staticHandler;
	static constexpr auto attenuator_slider_event_cb = EventHandler<gui_frontend, &gui_frontend::attenuator_slider_event_class>::staticHandler;
	
	
};

extern gui_frontend guifrontend;