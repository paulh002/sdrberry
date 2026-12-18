#include "gui_rx.h"
#include "gui_bar.h"
#include "gui_vfo.h"
#include "gui_squelch.h"
#include "gui_frontend.h"
#include "Catinterface.h"
#include "Demodulator.h"
#include "Spectrum.h"
#include "screen.h"
#include "gui_gain.h"
#include "SecondScreen.h"
#include "SignalStrength.h"

gui_rx guirx;

void gui_rx::event_handler_morse_class(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	lv_obj_t *obj = (lv_obj_t *)lv_event_get_target(e);
	if (code == LV_EVENT_VALUE_CHANGED)
	{
		SetTabView_morse(lv_obj_get_state(obj) & LV_STATE_CHECKED);
	}
}

void gui_rx::toggle_cw()
{
	if (lv_obj_get_state(check_cw) & LV_STATE_CHECKED)
	{
		int bandwidth{2500};
		lv_obj_clear_state(check_cw, LV_STATE_CHECKED);
		gbar.set_filter_dropdown(bandwidth);
	}
	else
	{
		int bandwidth{500};
		lv_obj_add_state(check_cw, LV_STATE_CHECKED);
		gbar.set_filter_dropdown(bandwidth);
	}
	lv_obj_send_event(check_cw, LV_EVENT_VALUE_CHANGED, nullptr);
}

void gui_rx::set_cw(bool bcw)
{
	if (bcw)
		lv_obj_add_state(check_cw, LV_STATE_CHECKED);
	else
		lv_obj_clear_state(check_cw, LV_STATE_CHECKED);
	lv_obj_send_event(check_cw, LV_EVENT_VALUE_CHANGED, nullptr);
}

bool gui_rx::get_cw()
{
	return lv_obj_get_state(check_cw) & LV_STATE_CHECKED;
}

void gui_rx::noise_handler_class(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	lv_obj_t *obj = (lv_obj_t *)lv_event_get_target(e);
	if (code == LV_EVENT_VALUE_CHANGED)
	{
		int noise = get_noise();
		Settings_file.save_int("Radio", "noise", noise);
		Settings_file.write_settings();
		if (gbar.get_noise())
		{
			Demodulator::set_noise_filter(noise + 1);
		}
	}
}

void gui_rx::filter_type_handler_cb_class(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	lv_obj_t *obj = (lv_obj_t *)lv_event_get_target(e);
	if (code == LV_EVENT_VALUE_CHANGED)
	{
		int filter_type = lv_dropdown_get_selected(obj);
		Settings_file.save_int("Radio", "filter_type", filter_type);
		Settings_file.write_settings();
		Demodulator::set_filter_type(filter_type);
		gbar.set_filter_dropdown(gbar.get_filter_frequency());
		enable_filter_settings(true);
	}
}

bool gui_rx::get_filter_type_fir()
{
	if (lv_dropdown_get_selected(filter_type_dropdown) > 2)
		return true;
	return false;
}

void gui_rx::filter_slider_event_cb_class(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	lv_obj_t *obj = (lv_obj_t *)lv_event_get_target(e);
	if (code == LV_EVENT_VALUE_CHANGED)
	{
		std::string buf = strlib::sprintf("filter low-cut %d", 10 * lv_slider_get_value(obj));
		lv_label_set_text(filter_slider_label, buf.c_str());
		Settings_file.save_int("Radio", "low-cut", 10 * lv_slider_get_value(obj));
		Settings_file.write_settings();
		Demodulator::set_filter_offset(10 * lv_slider_get_value(obj));
	}
}

void gui_rx::set_filter_order_handler(bool reset)
{
	int sel_order = Settings_file.get_int("Radio", "filter_order", 4);
	if (reset)
		sel_order = 4;
	lv_dropdown_set_selected(filter_order_dropdown, sel_order);
	switch (sel_order)
	{
	case 0:
		sel_order = 6;
		break;
	case 1:
		sel_order = 8;
		break;
	case 2:
		sel_order = 12;
		break;
	case 3:
		sel_order = 18;
		break;
	case 4:
		sel_order = 20;
		break;
	default:
		sel_order = 6;
		break;
	}
	Demodulator::set_filter_order(sel_order);
	printf("filter order %d\n", sel_order);
}

void gui_rx::filter_order_handler_cb_class(lv_event_t *e) 
{
	lv_event_code_t code = lv_event_get_code(e);
	lv_obj_t *obj = (lv_obj_t *)lv_event_get_target(e);
	if (code == LV_EVENT_VALUE_CHANGED)
	{
		int sel_order = lv_dropdown_get_selected(obj);
		Settings_file.save_int("Radio", "filter_order", sel_order);
		Settings_file.write_settings();
		switch(sel_order)
		{
			case 0:
				sel_order = 6;
				break;
			case 1:
				sel_order = 8;
				break;
			case 2:
				sel_order = 12;
				break;
			case 3:
				sel_order = 18;
				break;
			case 4:
				sel_order = 20;
				break;
			default:
				sel_order = 6;
				break;
			}
			Demodulator::set_filter_order(sel_order);
			printf("filter order %d\n", sel_order);
	}
}

int gui_rx::get_noise()
{
	return lv_dropdown_get_selected(drp_noise);
}

void gui_rx::init(lv_obj_t *o_tab, lv_obj_t *tabbuttons, lv_coord_t w, lv_coord_t h)
{

	const lv_coord_t x_margin = 10;
	const lv_coord_t y_margin = 10;
	const int x_number_buttons = 7;
	const int y_number_buttons = 4;
	const lv_coord_t tab_margin = 20;

	int button_width_margin = ((w - tab_margin) / x_number_buttons);
	int button_width_margin_2 = ((w - tab_margin) / 5);
	int button_width = ((w - tab_margin) / x_number_buttons) - x_margin;
	int button_height = 50;
	int button_height_margin = button_height + y_margin;
	int ibutton_x = 0, ibutton_y = 0;
	

	
	lv_obj_set_style_pad_top(o_tab, 10, LV_PART_MAIN);
	lv_obj_set_style_pad_bottom(o_tab, 5, LV_PART_MAIN);
	lv_obj_set_style_pad_right(o_tab, 5, LV_PART_MAIN);
	lv_obj_set_style_pad_left(o_tab, 5, LV_PART_MAIN);

	tileview = lv_tileview_create(o_tab);
	lv_obj_clear_flag(tileview, LV_OBJ_FLAG_SCROLL_ELASTIC);
	gain_tile = lv_tileview_add_tile(tileview, 0, 2, (lv_dir_t)(LV_DIR_BOTTOM | LV_DIR_TOP));
	guigain.init(gain_tile, w, screenWidth);
	main_tile = lv_tileview_add_tile(tileview, 0, 1, (lv_dir_t)(LV_DIR_BOTTOM | LV_DIR_TOP));
	page1_tile = lv_tileview_add_tile(tileview, 0, 0, (lv_dir_t)(LV_DIR_BOTTOM | LV_DIR_TOP));
	lv_obj_set_style_pad_top(page1_tile, 0, LV_PART_MAIN);
	
	lv_style_init(&box_style);
	lv_style_set_radius(&box_style, 0);
	lv_style_set_bg_color(&box_style, lv_color_black());
	lv_style_set_bg_opa(&box_style, 0); //LV_OPA_100
	lv_style_set_border_width(&box_style, 0);
	lv_style_set_border_color(&box_style, lv_color_black());
	
	if (screenWidth < 1200)
	{
		guisquelch.init(page1_tile, tabbuttons, w);	
	}
	else
	{
		agc_box = lv_obj_create(page1_tile);
		lv_obj_add_style(agc_box, &box_style, 0);
		lv_obj_set_style_pad_top(agc_box, 0, LV_PART_MAIN);
		lv_obj_clear_flag(agc_box, LV_OBJ_FLAG_SCROLLABLE);
		lv_obj_set_size(agc_box, w / 2, h);
		guisquelch.init(agc_box, tabbuttons, w / 2);
	
		antenne_box = lv_obj_create(page1_tile);
		lv_obj_add_style(antenne_box, &box_style, 0);
		lv_obj_set_style_pad_top(antenne_box, 0, LV_PART_MAIN);
		lv_obj_clear_flag(antenne_box, LV_OBJ_FLAG_SCROLLABLE);
		lv_obj_set_size(antenne_box, w / 2 - 20, h);
		lv_obj_set_x(antenne_box, w / 2);
		guifrontend.init(antenne_box, tabbuttons, w / 2 - 20);
	}
	
	lv_style_init(&style_btn);
	lv_style_set_radius(&style_btn, 10);
	lv_style_set_bg_color(&style_btn, lv_color_make(0x60, 0x60, 0x60));
	lv_style_set_bg_grad_color(&style_btn, lv_color_make(0x00, 0x00, 0x00));
	lv_style_set_bg_grad_dir(&style_btn, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_btn, 255);
	lv_style_set_border_color(&style_btn, lv_color_make(0x9b, 0x36, 0x36)); // lv_color_make(0x2e, 0x44, 0xb2)
	lv_style_set_border_width(&style_btn, 2);
	lv_style_set_border_opa(&style_btn, 255);
	lv_style_set_outline_color(&style_btn, lv_color_black());
	lv_style_set_outline_opa(&style_btn, 255);
	lv_obj_clear_flag(o_tab, LV_OBJ_FLAG_SCROLLABLE);
	lv_obj_clear_flag(main_tile, LV_OBJ_FLAG_SCROLLABLE);
	lv_obj_clear_flag(page1_tile, LV_OBJ_FLAG_SCROLLABLE);
	
	button_group = lv_group_create();
	
	lv_obj_t *filter_type_label = lv_label_create(main_tile);
	lv_label_set_text(filter_type_label, "Filter type");
	lv_obj_align(filter_type_label, LV_ALIGN_TOP_LEFT, x_margin, y_margin);

	filter_type_dropdown = lv_dropdown_create(main_tile);
	lv_obj_align(filter_type_dropdown, LV_ALIGN_TOP_LEFT, x_margin, y_margin + button_height_margin * 0.5);
	lv_dropdown_clear_options(filter_type_dropdown);
	lv_group_add_obj(button_group, filter_type_dropdown);
	lv_dropdown_set_options(filter_type_dropdown, "Butterworth\n" "Chebyshev - 1\n" "Chebyshev - 2\n" "Parks-McClellan");
	int filter_type = Settings_file.get_int("Radio", "filter_type");
	Demodulator::set_filter_type(filter_type);
	lv_dropdown_set_selected(filter_type_dropdown, filter_type);
	lv_obj_add_event_cb(filter_type_dropdown, filter_type_handler_cb, (lv_event_code_t)LV_EVENT_VALUE_CHANGED, (void *)this);
	lv_obj_set_width(filter_type_dropdown, button_width_margin_2);

	lv_obj_t *filter_order_label = lv_label_create(main_tile);
	lv_label_set_text(filter_order_label, "Filter order");
	lv_obj_align(filter_order_label, LV_ALIGN_TOP_LEFT, x_margin, y_margin + button_height_margin * 1.5);
	
	filter_order_dropdown = lv_dropdown_create(main_tile);
	lv_obj_align(filter_order_dropdown, LV_ALIGN_TOP_LEFT, x_margin, y_margin + button_height_margin * 2);
	lv_group_add_obj(button_group, filter_order_dropdown);
	lv_dropdown_set_options(filter_order_dropdown, "6\n"
												  "8\n"
												  "12\n"
												  "18\n"
													"20");

	lv_obj_add_event_cb(filter_order_dropdown, filter_order_handler_cb, (lv_event_code_t)LV_EVENT_VALUE_CHANGED, (void *)this);
	set_filter_order_handler(false);
	
	lv_obj_t *noise_label = lv_label_create(main_tile);
	lv_label_set_text(noise_label, "Noise suppression");
	lv_obj_align(noise_label, LV_ALIGN_TOP_RIGHT, x_margin * -2, y_margin);

	drp_noise = lv_dropdown_create(main_tile);
	lv_obj_align(drp_noise, LV_ALIGN_TOP_RIGHT, x_margin * -2, y_margin + 0.5 *  button_height_margin);
	lv_dropdown_clear_options(drp_noise);
	lv_group_add_obj(button_group, drp_noise);
	lv_dropdown_add_option(drp_noise, "Leaky LMS", LV_DROPDOWN_POS_LAST);
	//lv_dropdown_add_option(drp_noise, "LMS", LV_DROPDOWN_POS_LAST);
	lv_dropdown_add_option(drp_noise, "Spectral", LV_DROPDOWN_POS_LAST);
	lv_dropdown_add_option(drp_noise, "Kim", LV_DROPDOWN_POS_LAST);
	//lv_dropdown_add_option(drp_noise, "fft", LV_DROPDOWN_POS_LAST);

	int noise = Settings_file.get_int("Radio", "noise");
	lv_dropdown_set_selected(drp_noise, noise);
	lv_obj_add_event_cb(drp_noise, noise_handler, (lv_event_code_t)LV_EVENT_VALUE_CHANGED, (void*)this);

	filter_slider_label = lv_label_create(main_tile);
	lv_obj_align(filter_slider_label, LV_ALIGN_TOP_MID, 0, y_margin + ibutton_y * button_height_margin);
	std::string buf = strlib::sprintf("filter low-cut %d hz", Settings_file.get_int("Radio", "filter_offset"));
	lv_label_set_text(filter_slider_label, buf.c_str());

	filter_slider = lv_slider_create(main_tile);
	lv_obj_set_width(filter_slider, w / 2 - 50);
	lv_slider_set_range(filter_slider, 0, 100);
	lv_obj_align_to(filter_slider, filter_slider_label, LV_ALIGN_OUT_BOTTOM_MID, 0, 10);
	lv_obj_add_event_cb(filter_slider, filter_slider_event_cb, LV_EVENT_VALUE_CHANGED, (void *)this);
	lv_group_add_obj(button_group, filter_slider);
	lv_slider_set_value(filter_slider, Settings_file.get_int("Radio", "low-cut") / 10, LV_ANIM_OFF);
	Demodulator::set_filter_offset(Settings_file.get_int("Radio", "low-cut"));

	ibutton_y++;
	noise_slider_label = lv_label_create(main_tile);
	lv_obj_align(noise_slider_label, LV_ALIGN_TOP_MID, 0, y_margin + ibutton_y * button_height_margin);

	buf = strlib::sprintf("noise thresshold %d db", Settings_file.get_int("Radio", "NoiseThreshold"));
	lv_label_set_text(noise_slider_label, buf.c_str());
	Demodulator::set_noise_threshold(Settings_file.get_int("Radio", "NoiseThreshold"));

	noise_slider = lv_slider_create(main_tile);
	lv_obj_set_width(noise_slider, w / 2 - 50);
	lv_slider_set_range(noise_slider, -100, 0);
	lv_obj_align_to(noise_slider, noise_slider_label, LV_ALIGN_OUT_BOTTOM_MID, 0, 10);
	lv_obj_add_event_cb(noise_slider, noise_slider_event_cb, LV_EVENT_VALUE_CHANGED, (void *)this);
	lv_group_add_obj(button_group, noise_slider);

	lv_group_add_obj(button_group, lv_tabview_get_tab_btns(tabview_mid));
	
	ibutton_y++;
	check_cw = lv_checkbox_create(main_tile);
	lv_group_add_obj(button_group, check_cw);
	lv_checkbox_set_text(check_cw, "Morse Decoder");
	lv_obj_add_event_cb(check_cw, event_handler_morse, LV_EVENT_ALL, (void *)this);
	lv_obj_align(check_cw, LV_ALIGN_TOP_LEFT, x_margin, 2 * y_margin + (ibutton_y + 1) * button_height_margin);
	lv_group_add_obj(button_group, check_cw);

	lv_group_add_obj(button_group, lv_tabview_get_tab_btns(tabview_mid));
	lv_obj_set_tile_id(tileview, 0, 0, LV_ANIM_OFF);
	enable_filter_settings(true);
}

void gui_rx::enable_filter_settings(bool enable)
{
	if (enable)
	{
		lv_obj_clear_state(filter_type_dropdown, LV_STATE_DISABLED);
		if (get_filter_type_fir())
		{
			lv_obj_add_state(filter_slider, LV_STATE_DISABLED);
			lv_obj_add_state(filter_order_dropdown, LV_STATE_DISABLED);			
		}
		else
		{
			lv_obj_clear_state(filter_slider, LV_STATE_DISABLED);
			lv_obj_clear_state(filter_order_dropdown, LV_STATE_DISABLED);			
		}
	}
	else
	{
		lv_obj_add_state(filter_type_dropdown, LV_STATE_DISABLED);
		lv_obj_add_state(filter_slider, LV_STATE_DISABLED);
		lv_obj_add_state(filter_order_dropdown, LV_STATE_DISABLED);
	}
}

void gui_rx::noise_slider_event_cb_class(lv_event_t *e)
{
	lv_obj_t *slider = (lv_obj_t *)lv_event_get_target(e);

	std::string buf = strlib::sprintf("noise thresshold %d db", lv_slider_get_value(slider));
	lv_label_set_text(noise_slider_label, buf.c_str());
	lv_obj_align_to(noise_slider_label, slider, LV_ALIGN_OUT_TOP_MID, 0, -10);
	Settings_file.save_int("Radio","NoiseThreshold",lv_slider_get_value(slider));
	Settings_file.write_settings();
	if (gbar.get_noise())
	{
		Demodulator::set_noise_threshold(lv_slider_get_value(slider));
	}
}
