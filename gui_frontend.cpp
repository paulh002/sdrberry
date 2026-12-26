#include "gui_frontend.h"
#include "Settings.h"
#include "screen.h"
#include <cstring>
#include "sdrberry.h"
#include "gui_sdr.h"
#include "gui_bar.h"

gui_frontend guifrontend;

void gui_frontend::init(lv_obj_t *o_tab, lv_obj_t *tabbuttons, lv_coord_t w)
{

	const lv_coord_t x_margin = 10;
	const lv_coord_t y_margin = 20;
	const int x_number_buttons = 4;
	const int y_number_buttons = 4;
	const lv_coord_t tab_margin = 20;

	int button_width_margin = ((w - tab_margin) / x_number_buttons);
	int button_width = ((w - tab_margin) / x_number_buttons) - x_margin;
	int button_height = 40;
	int button_height_margin = button_height + y_margin;
	int ibutton_x = 0, ibutton_y = 0;
	int i = 0;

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
	m_button_group = lv_group_create();
	ibuttons = number_of_buttons;
	for (i = 0; i < ibuttons; i++)
	{
		char str[80];

		button[i] = lv_btn_create(o_tab);
		lv_group_add_obj(m_button_group, button[i]);
		lv_obj_add_style(button[i], &style_btn, 0);
		lv_obj_add_event_cb(button[i], button_handler, LV_EVENT_CLICKED, (void *)this);
		lv_obj_align(button[i], LV_ALIGN_TOP_LEFT, x_margin + ibutton_x * button_width_margin, ibutton_y * button_height_margin);
		lv_obj_set_size(button[i], button_width, button_height);
		lv_obj_add_flag(button[i], LV_OBJ_FLAG_CHECKABLE);

		lv_obj_t *lv_label = lv_label_create(button[i]);
		switch (i)
		{
		case 0:
			strcpy(str, "Pre-amp");
			lv_obj_add_flag(button[i], LV_OBJ_FLAG_CHECKABLE);
			lv_obj_set_user_data(button[i], NULL);
			lv_obj_add_state(button[i], LV_STATE_DISABLED);
			break;
		case 1:
			strcpy(str, "Antenne 1");
			lv_obj_add_flag(button[i], LV_OBJ_FLAG_CHECKABLE);		
			lv_obj_set_user_data(button[i], NULL);
			lv_obj_add_state(button[i], LV_STATE_CHECKED);
			break;
		case 2:
			strcpy(str, "Antenne 2");
			lv_obj_add_flag(button[i], LV_OBJ_FLAG_CHECKABLE);
			lv_obj_set_user_data(button[i], NULL);
			break;
		case 3:
			strcpy(str, "RX1/RX2 Split");
			lv_obj_add_flag(button[i], LV_OBJ_FLAG_CHECKABLE);
			lv_obj_set_user_data(button[i], NULL);
			break;
		}
		lv_label_set_text(lv_label, str);
		lv_obj_center(lv_label);

		ibutton_x++;
		if (ibutton_x >= x_number_buttons)
		{
			ibutton_x = 0;
			ibutton_y++;
		}
	}
	

		
	//ibutton_y++;
	attenuator_slider = lv_slider_create(o_tab);
	lv_obj_set_width(attenuator_slider, w - 50);
	lv_slider_set_range(attenuator_slider, 1, 1000);
	lv_obj_align_to(attenuator_slider, o_tab, LV_ALIGN_TOP_LEFT, x_margin, ibutton_y * button_height_margin + 10);
	lv_obj_add_event_cb(attenuator_slider, attenuator_slider_event_cb, LV_EVENT_VALUE_CHANGED, (void *)this);
	
	attenuator_slider_label = lv_label_create(o_tab);
	lv_label_set_text(attenuator_slider_label, "attenuation 0 db");
	lv_obj_align_to(attenuator_slider_label, attenuator_slider, LV_ALIGN_TOP_MID, 0, -20);
	
	
	lv_group_add_obj(m_button_group, attenuator_slider);
}

void gui_frontend::button_handler_class(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	lv_obj_t *obj = (lv_obj_t *)lv_event_get_target(e);

	if (code == LV_EVENT_CLICKED)
	{
		if (obj == button[pre_amp_button])
		{
			if (lv_obj_get_state(obj) & LV_STATE_CHECKED)
			{
				std::string lna = "PREAMP";
				SdrDevices.SdrDevices.at(default_radio)->setGain(SOAPY_SDR_RX, guisdr.get_current_rx_channel(), lna, 1.0);
			}
			else
			{
				std::string lna = "PREAMP";
				SdrDevices.SdrDevices.at(default_radio)->setGain(SOAPY_SDR_RX, guisdr.get_current_rx_channel(), lna, 0.0);					
			}
		}
		if (obj == button[ant1_button] || obj == button[ant2_button])
		{
			lv_obj_clear_state(button[ant1_button], LV_STATE_CHECKED);
			lv_obj_clear_state(button[ant2_button], LV_STATE_CHECKED);
			lv_obj_add_state(obj, LV_STATE_CHECKED); 
			if (obj == button[ant1_button] && antennas.size() >= 3)
			{
				SdrDevices.SdrDevices[default_radio]->setAntenna(SOAPY_SDR_RX, 0, antennas.at(0));
			}
			if (obj == button[ant2_button] && antennas.size() >= 3)
			{
				SdrDevices.SdrDevices[default_radio]->setAntenna(SOAPY_SDR_RX, 0, antennas.at(1));
			}
		}
		if (obj == button[split_button] && antennas.size() >= 3)
		{
			if (lv_obj_get_state(button[split_button]) & LV_STATE_CHECKED)
			{
				std::string ant = antennas.at(2) + "1";
				SdrDevices.SdrDevices[default_radio]->setAntenna(SOAPY_SDR_RX, 0, ant);
			}
			else
			{
				std::string ant = antennas.at(2) + "0";
				SdrDevices.SdrDevices[default_radio]->setAntenna(SOAPY_SDR_RX, 0, ant);
			}				
		}
	}
}

void gui_frontend::attenuator_slider_event_class(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	lv_obj_t *obj = (lv_obj_t *)lv_event_get_target(e);

	if (code == LV_EVENT_VALUE_CHANGED)
	{
		std::string buf = strlib::sprintf("attenuation %d db", att_steps * lv_slider_get_value(obj));
		lv_label_set_text(attenuator_slider_label, buf.c_str());
		std::string att = "ATT";
		SdrDevices.SdrDevices.at(default_radio)->setGain(SOAPY_SDR_RX, guisdr.get_current_rx_channel(), att, lv_slider_get_value(obj));	
		int value = lv_slider_get_value(obj) * -1;
		if (value < 8)
			gbar.set_att_button(value);
	}
}

void gui_frontend::set_attenuator_slider(int value)
{
	if (!attenuator_slider)
		return;
	if (value > att_max || value < att_min)
		return;
	std::string buf = strlib::sprintf("attenuation %d db", att_steps * value);
	lv_label_set_text(attenuator_slider_label, buf.c_str());
	lv_slider_set_value(attenuator_slider, value, LV_ANIM_ON);
	std::string att = "ATT";
	SdrDevices.SdrDevices.at(default_radio)->setGain(SOAPY_SDR_RX, guisdr.get_current_rx_channel(), att, value);
}

void gui_frontend::check_preamp()
{
	if (button[pre_amp_button])
	{	
		lv_obj_add_state(button[pre_amp_button], LV_STATE_DISABLED);			
		try
		{
			std::vector<std::string>  gains = SdrDevices.SdrDevices.at(default_radio)->listGains(SOAPY_SDR_RX, guisdr.get_current_rx_channel());
			for (auto col : gains)
			{
				if (col == "PREAMP")
					lv_obj_remove_state(button[pre_amp_button], LV_STATE_DISABLED);
			}
		}
		catch (const std::exception&)
		{
			printf("No SOAPYSDR Preamp found\n");		
		}
		check_attenuator();
	}
}

void gui_frontend::check_attenuator()
{
	if (attenuator_slider)
	{
		lv_obj_add_state(attenuator_slider, LV_STATE_DISABLED);			
		try
		{
			std::vector<std::string>  gains = SdrDevices.SdrDevices.at(default_radio)->listGains(SOAPY_SDR_RX, guisdr.get_current_rx_channel());
			for (auto col : gains)
			{
				if (col == "ATT")
				{
					lv_obj_remove_state(attenuator_slider, LV_STATE_DISABLED); 
					SoapySDR::Range att_range = SdrDevices.SdrDevices.at(default_radio)->getGainRange(SOAPY_SDR_RX, guisdr.get_current_rx_channel(), "ATT");
					att_steps = att_range.step();	
					att_max = att_range.maximum() / att_steps;	
					att_min = att_range.minimum() / att_steps;	
					lv_slider_set_range(attenuator_slider, att_range.minimum() / att_steps, att_range.maximum() / att_steps);
					set_attenuator_slider(Settings_file.get_int("ANTENNE", "attenuator", 1));
				}
			}
		}
		catch (const std::exception&)
		{
			printf("No SOAPYSDR Attenuator found\n");		
		}
	}
}

void gui_frontend::add_antenna(std::string ant)
{
	antennas.push_back(ant);
}

void gui_frontend::reset_antenna()
{
	antennas.clear();
}