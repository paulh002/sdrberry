#pragma once
#include "AudioInput.h"
#include "lvgl_.h"
#include "Settings.h"
#include "sdrberry.h"
#include "vfo.h"
#include "gui_vfo.h"

class gui_display
{
private:
	lv_group_t* button_group{ nullptr };
	lv_style_t style_btn;
	const int number_of_buttons{ 5 };
	lv_obj_t *slots_dropdown, *storeslot_button;
	lv_obj_t *spectrum_hold, *spectrum_color;
	lv_obj_t *waterfall_slider;
	lv_obj_t *signal_strength_offset_slider_label, *signal_strength_offset_slider;
	lv_obj_t *waterfall_slider_label, *waterfallsize_slider, *waterfallsize_slider_label;
	int waterfallgain, waterfallsize, spectrumgain;
	lv_obj_t *spectrum_slider_label, *spectrum_slider, *smeter_delay_slider_label, *smeter_delay_slider;
	lv_obj_t *tileview, *settings_tile;

	void event_handler_morse_class(lv_event_t* e);
	void waterfall_slider_event_cb_class(lv_event_t *e);
	void event_handler_hold_class(lv_event_t *e);
	void waterfallsize_slider_event_class(lv_event_t *e);
	void signal_strength_offset_event_class(lv_event_t *e);
	void spectrum_slider_event_cb_class(lv_event_t *e);
	void smeter_delay_event_cb_class(lv_event_t *e);
	void event_handler_color_class(lv_event_t *e);
	void storeslot_button_event_cb_class(lv_event_t *e);
	void slots_dropdown_handler_cb_class(lv_event_t *e);
	void storeslots();
	int get_storeslots(std::string item);
	void set_slider_slot();

public:
	void init(lv_obj_t *o_tab, lv_coord_t w);	
	int get_waterfallgain() { return waterfallgain; }
	int get_spectrumgain() { return spectrumgain; }
	
	static constexpr auto event_handler_morse = EventHandler<gui_display, &gui_display::event_handler_morse_class>::staticHandler;
	static constexpr auto waterfall_slider_event_cb = EventHandler<gui_display, &gui_display::waterfall_slider_event_cb_class>::staticHandler;
	static constexpr auto event_handler_hold = EventHandler<gui_display, &gui_display::event_handler_hold_class>::staticHandler;
	static constexpr auto waterfallsize_slider_event_cb = EventHandler<gui_display, &gui_display::waterfallsize_slider_event_class>::staticHandler;
	static constexpr auto signal_strength_offset_event_cb = EventHandler<gui_display, &gui_display::signal_strength_offset_event_class>::staticHandler;
	static constexpr auto spectrum_slider_event_cb = EventHandler<gui_display, &gui_display::spectrum_slider_event_cb_class>::staticHandler;
	static constexpr auto smeter_delay_event_cb = EventHandler<gui_display, &gui_display::smeter_delay_event_cb_class>::staticHandler;
	static constexpr auto event_handler_color = EventHandler<gui_display, &gui_display::event_handler_color_class>::staticHandler;
	static constexpr auto storeslot_button_event_cb = EventHandler<gui_display, &gui_display::storeslot_button_event_cb_class>::staticHandler;
	static constexpr auto slots_dropdown_handler_cb = EventHandler<gui_display, &gui_display::slots_dropdown_handler_cb_class>::staticHandler;
	
};

extern gui_display guidisplay;