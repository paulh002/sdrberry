#pragma once
#include "AudioInput.h"
#include "lvgl_.h"
#include "Settings.h"
#include "sdrberry.h"
#include "vfo.h"
#include "gui_vfo.h"


class gui_rx
{
private:
	lv_group_t* button_group{ nullptr };
	lv_style_t style_btn, box_style;
	const int number_of_buttons{ 5 };
	lv_obj_t *drp_noise;
	lv_obj_t *check_cw;
	lv_obj_t *noise_slider;
	lv_obj_t *filter_slider, *filter_slider_label, *filter_type_label, *filter_type_dropdown, *filter_order_dropdown;
	lv_obj_t *noise_slider_label, *waterfall_slider_label, *waterfallsize_slider, *waterfallsize_slider_label;
	lv_obj_t *tileview, *main_tile, *gain_tile, *page1_tile, *agc_box, *antenne_box;

	void event_handler_morse_class(lv_event_t* e);
	void noise_handler_class(lv_event_t* e);
	void filter_type_handler_cb_class(lv_event_t *e);
	void noise_slider_event_cb_class(lv_event_t *e);
	void filter_slider_event_cb_class(lv_event_t *e);
	void filter_order_handler_cb_class(lv_event_t *e);
	
  public:
	void init(lv_obj_t *o_tab, lv_obj_t *tabbuttons, lv_coord_t w, lv_coord_t h);	
	bool get_cw();
	void set_cw(bool bcw);
	void toggle_cw();
	int get_noise();
	void enable_filter_settings(bool enable);
	void set_filter_order_handler(bool reset);
	int get_filter_type();
	bool get_filter_type_fir();

	static constexpr auto event_handler_morse = EventHandler<gui_rx, &gui_rx::event_handler_morse_class>::staticHandler;
	static constexpr auto noise_handler = EventHandler<gui_rx, &gui_rx::noise_handler_class>::staticHandler;
	static constexpr auto filter_type_handler_cb = EventHandler<gui_rx, &gui_rx::filter_type_handler_cb_class>::staticHandler;
	static constexpr auto noise_slider_event_cb = EventHandler<gui_rx, &gui_rx::noise_slider_event_cb_class>::staticHandler;
	static constexpr auto filter_slider_event_cb = EventHandler<gui_rx, &gui_rx::filter_slider_event_cb_class>::staticHandler;
	static constexpr auto filter_order_handler_cb = EventHandler<gui_rx, &gui_rx::filter_order_handler_cb_class>::staticHandler;
};

extern gui_rx guirx;