#include "presets.h"
#include "arpegio_mono.h"
#include "chord.h"
#include "modifier_notes.h"
#include "midi_cc.h"

/*
      Combriat 2018, 2019, 2020
      This file is part of the OS embedded in the e-sax - TES
      This code is under GPL3


      This is the class file for the class managing presets
*/



/* Parameters to save:
    byte midi_channel = 2;
    int midi_transpose = 0;
    int midi_octave = 0;     3

    int global_mode = MODE_NORMAL;
    int breath_sensitivity = 3;     5

    bool pitchbend_enable = false;
    bool dynamic_velocity = true;
    bool delta_mode = true;     6 (grouped)


    int normal_up_modifier = +1;
    int normal_mid_modifier = -1;
    int normal_down_modifier = +7;      9

    int selected_chord[3] = {0, 1, 2};    12

    int selected_arp[3] = {0, 1, 2};      15

  byte  midi_cc X_CC(71, 64);
  byte midi_cc Y_CC(1, 64);
  byte midi_cc breath_CC(74);
  byte midi_cc pitchbend_amp_CC(5);   21

  int pitchbend_amp_CC get_value() / set_value()
  int X_CC get_value() / set_value()      23

*/




void eeprom_init()
{
     digitalWrite(LED_BUILTIN,HIGH);
  for (byte i = 0; i < N_presets; i++)
  {
    preset_save(i);
  }
  //save_joy_input_ranges();
}



void preset_save(byte i)
{
  /*

    EEPROM.write( i * N_presets_parameters, static_cast<uint16> (midi_channel));
    EEPROM.write( i * N_presets_parameters + 1, static_cast<uint16> (midi_transpose));
    EEPROM.write( i * N_presets_parameters + 2, static_cast<uint16> (midi_octave));
    EEPROM.write( i * N_presets_parameters + 3, static_cast<uint16> (global_mode));
    EEPROM.write( i * N_presets_parameters + 4, static_cast<uint16> (breath.get_sensitivity()));
    EEPROM.write( i * N_presets_parameters + 5, static_cast<uint16> (pitchbend_enable + (dynamic_velocity << 1) + (delta_mode << 2) + (HQ_breath << 3)));
    EEPROM.write( i * N_presets_parameters + 6, static_cast<uint16> (normal_up_modifier));
    EEPROM.write( i * N_presets_parameters + 7, static_cast<uint16> (normal_mid_modifier));
    EEPROM.write( i * N_presets_parameters + 8, static_cast<uint16> (normal_down_modifier));
    EEPROM.write( i * N_presets_parameters + 9, static_cast<uint16> (selected_chord[0]));
    EEPROM.write( i * N_presets_parameters + 10, static_cast<uint16> (selected_chord[1]));
    EEPROM.write( i * N_presets_parameters + 11, static_cast<uint16> (selected_chord[2]));
    EEPROM.write( i * N_presets_parameters + 12, static_cast<uint16> (selected_arp[0]));
    EEPROM.write( i * N_presets_parameters + 13, static_cast<uint16> (selected_arp[1]));
    EEPROM.write( i * N_presets_parameters + 14, static_cast<uint16> (selected_arp[2]));
    EEPROM.write( i * N_presets_parameters + 15, static_cast<uint16> (X_CC.get_control()));
    EEPROM.write( i * N_presets_parameters + 16, static_cast<uint16> (Y_CC.get_control()));
    EEPROM.write( i * N_presets_parameters + 17, static_cast<uint16> (breath_CC.get_control()));
    EEPROM.write( i * N_presets_parameters + 18, static_cast<uint16> (pitchbend_amp_CC.get_control()));
    EEPROM.write( i * N_presets_parameters + 19, static_cast<uint16> (X_CC.get_biais()));
    EEPROM.write( i * N_presets_parameters + 20, static_cast<uint16> (Y_CC.get_biais()));
    EEPROM.write( i * N_presets_parameters + 21, static_cast<uint16> (pitchbend_amp_CC.get_value()));
    EEPROM.write( i * N_presets_parameters + 22, static_cast<uint16> (breath.get_curvature()));
  */

  EEPROM.write(i * N_presets_parameters, static_cast<byte> (midi_channel));
  EEPROM.write(i * N_presets_parameters + 1, static_cast<byte> (midi_transpose));
  EEPROM.write(i * N_presets_parameters + 2, static_cast<byte> (midi_octave));
  EEPROM.write(i * N_presets_parameters + 3, static_cast<byte> (global_mode));
  EEPROM.write(i * N_presets_parameters + 4, static_cast<byte> (breath.get_sensitivity()));
  EEPROM.write(i * N_presets_parameters + 5, static_cast<byte> (breath.get_curvature()));
  EEPROM.write(i * N_presets_parameters + 6, static_cast<byte> (pitchbend_enable + (dynamic_velocity << 1) + (delta_mode << 2) + (HQ_breath << 3) + (LED_mode<<4)));
  EEPROM.write(i * N_presets_parameters + 7, static_cast<byte> (modifiers_notes[0].get_action()));
  EEPROM.write(i * N_presets_parameters + 8, static_cast<byte> (modifiers_notes[0].get_value()));
  EEPROM.write(i * N_presets_parameters + 9, static_cast<byte> (modifiers_notes[1].get_action()));
  EEPROM.write(i * N_presets_parameters + 10, static_cast<byte> (modifiers_notes[1].get_value()));
  EEPROM.write(i * N_presets_parameters + 11, static_cast<byte> (modifiers_notes[2].get_action()));
  EEPROM.write(i * N_presets_parameters + 12, static_cast<byte> (modifiers_notes[2].get_value()));
  EEPROM.write(i * N_presets_parameters + 13, static_cast<byte> (modifiers_notes[3].get_action()));
  EEPROM.write(i * N_presets_parameters + 14, static_cast<byte> (modifiers_notes[3].get_value()));
  EEPROM.write(i * N_presets_parameters + 15, static_cast<byte> (modifiers_notes[4].get_action()));
  EEPROM.write(i * N_presets_parameters + 16, static_cast<byte> (modifiers_notes[4].get_value()));
  EEPROM.write(i * N_presets_parameters + 17, static_cast<byte> (modifiers_notes[5].get_action()));
  EEPROM.write(i * N_presets_parameters + 18, static_cast<byte> (modifiers_notes[5].get_value()));
  EEPROM.write(i * N_presets_parameters + 19, static_cast<byte> (X_CC.get_control()));
  EEPROM.write(i * N_presets_parameters + 20, static_cast<byte> (Y_CC.get_control()));
  EEPROM.write(i * N_presets_parameters + 21, static_cast<byte> (breath_CC.get_control()));
  EEPROM.write(i * N_presets_parameters + 22, static_cast<byte> (pitchbend_amp_CC.get_control()));
  EEPROM.write(i * N_presets_parameters + 23, static_cast<byte> ((modifier_order << 7) + (X_CC.get_biais() & 0b01111111)));

}

void preset_recall(byte i)
{

  byte data;
  data = EEPROM.read(i * N_presets_parameters);
  midi_channel = static_cast<byte>(data);
  data = EEPROM.read( i * N_presets_parameters + 1);
  midi_transpose = static_cast<int8_t>(data);
  data = EEPROM.read( i * N_presets_parameters + 2);
  midi_octave = static_cast<int8_t>(data);
  modifier_permanent_transpose = midi_octave * 12;
  modifier_temporary_transpose = 0;
  for (byte j = 0; j < 6; j++)
  {
    modifiers_notes[j].set_permanent_transpose(0);
    modifiers_notes[j].set_temporary_transpose(0);
  }
  data = EEPROM.read( i * N_presets_parameters + 3);
  global_mode = static_cast<byte>(data);
  data = EEPROM.read( i * N_presets_parameters + 4);
  breath.set_sensitivity(static_cast<int8_t>(data));
  data = EEPROM.read( i * N_presets_parameters + 5);
  breath.set_curvature(static_cast<int8_t>(data));
  data = EEPROM.read( i * N_presets_parameters + 6);
  pitchbend_enable = bool(data & 0b1);
  dynamic_velocity = bool(data & 0b10);
  delta_mode = bool(data & 0b100);
  HQ_breath = bool (data & 0b1000);
  LED_mode = bool (data & 0b10000);

  if (!pitchbend_enable)
  {
    joy_Y.compute_scaling_factor(JOY_BASE_TARGET_RANGE);
    joy_Y.set_min_max(-JOY_BASE_TARGET_RANGE, JOY_BASE_TARGET_RANGE);
  }
  else
  {
    joy_Y.set_min_max(-JOY_PB_TARGET_RANGE, JOY_PB_TARGET_RANGE - 1);
    joy_Y.compute_scaling_factor(JOY_PB_TARGET_RANGE);
  }
  joy_X.compute_scaling_factor(JOY_BASE_TARGET_RANGE);


  data =  EEPROM.read( i * N_presets_parameters + 7);
  modifiers_notes[0].set_action(static_cast<byte>(data));
  data = EEPROM.read( i * N_presets_parameters + 8);
  if (modifiers_notes[0].get_action() == MODIFIER_CHORD) modifiers_notes[0].load_chord(static_cast<byte>(data));
  else if (modifiers_notes[0].get_action() == MODIFIER_ARP) modifiers_notes[0].load_arp(static_cast<byte>(data));
  else modifiers_notes[0].set_value(static_cast<int8_t>(data));
  data = EEPROM.read( i * N_presets_parameters + 9);
  modifiers_notes[1].set_action(static_cast<byte>(data));
  data = EEPROM.read( i * N_presets_parameters + 10);
  if (modifiers_notes[1].get_action() == MODIFIER_CHORD) modifiers_notes[1].load_chord(static_cast<byte>(data));
  else if (modifiers_notes[1].get_action() == MODIFIER_ARP) modifiers_notes[1].load_arp(static_cast<byte>(data));
  else modifiers_notes[1].set_value(static_cast<int8_t>(data));
  data = EEPROM.read( i * N_presets_parameters + 11);
  modifiers_notes[2].set_action(static_cast<byte>(data));
  data = EEPROM.read( i * N_presets_parameters + 12);
  if (modifiers_notes[2].get_action() == MODIFIER_CHORD) modifiers_notes[2].load_chord(static_cast<byte>(data));
  else if (modifiers_notes[2].get_action() == MODIFIER_ARP) modifiers_notes[2].load_arp(static_cast<byte>(data));
  else modifiers_notes[2].set_value(static_cast<int8_t>(data));
  data = EEPROM.read( i * N_presets_parameters + 13);
  modifiers_notes[3].set_action(static_cast<byte>(data));
  data = EEPROM.read( i * N_presets_parameters + 14);
  if (modifiers_notes[3].get_action() == MODIFIER_CHORD) modifiers_notes[3].load_chord(static_cast<byte>(data));
  else if (modifiers_notes[3].get_action() == MODIFIER_ARP) modifiers_notes[3].load_arp(static_cast<byte>(data));
  else modifiers_notes[3].set_value(static_cast<int8_t>(data));
  data = EEPROM.read( i * N_presets_parameters + 15);
  modifiers_notes[4].set_action(static_cast<byte>(data));
  data = EEPROM.read( i * N_presets_parameters + 16);
  if (modifiers_notes[4].get_action() == MODIFIER_CHORD) modifiers_notes[4].load_chord(static_cast<byte>(data));
  else if (modifiers_notes[4].get_action() == MODIFIER_ARP) modifiers_notes[4].load_arp(static_cast<byte>(data));
  else modifiers_notes[4].set_value(static_cast<int8_t>(data));
  data = EEPROM.read( i * N_presets_parameters + 17);
  modifiers_notes[5].set_action(static_cast<byte>(data));
  data = EEPROM.read( i * N_presets_parameters + 18);
  if (modifiers_notes[5].get_action() == MODIFIER_CHORD) modifiers_notes[5].load_chord(static_cast<byte>(data));
  else if (modifiers_notes[5].get_action() == MODIFIER_ARP) modifiers_notes[5].load_arp(static_cast<byte>(data));
  else modifiers_notes[5].set_value(static_cast<int8_t>(data));
  data = EEPROM.read( i * N_presets_parameters + 19);
  X_CC.set_control(static_cast<byte>(data));
  data = EEPROM.read( i * N_presets_parameters + 20);
  Y_CC.set_control(static_cast<byte>(data));
  data = EEPROM.read( i * N_presets_parameters + 21);
  breath_CC.set_control(static_cast<byte>(data));
  data = EEPROM.read( i * N_presets_parameters + 22);
  pitchbend_amp_CC.set_control(static_cast<byte>(data));
  data = EEPROM.read( i * N_presets_parameters + 23);
  modifier_order = bool(data & 0b10000000);
  X_CC.set_biais(static_cast<byte>(data & 0b01111111));
  X_CC.update();


  //breath.set_scaling_factor(((breath_sensitivity * 0.1) + 1) * 127 / 2000.);


}


void get_joy_input_ranges()
{
  /*
    uint16 data;
    EEPROM.read(EEPROM.PageBase1 + (N_presets) * N_presets_parameters + 23, &data);
    joy_X.set_input_range(static_cast<int16>(data));
    EEPROM.read(EEPROM.PageBase1 + (N_presets) * N_presets_parameters + 24, &data);
    joy_Y.set_input_range(static_cast<int16>(data));

    if (!pitchbend_enable)
    {
    joy_Y.compute_scaling_factor(JOY_BASE_TARGET_RANGE);
    joy_Y.set_min_max(-JOY_BASE_TARGET_RANGE, JOY_BASE_TARGET_RANGE);
    }
    else
    {
    joy_Y.set_min_max(-JOY_PB_TARGET_RANGE, JOY_PB_TARGET_RANGE - 1);
    joy_Y.compute_scaling_factor(JOY_PB_TARGET_RANGE);
    }
    joy_X.compute_scaling_factor(JOY_BASE_TARGET_RANGE);
  */
  uint16_t data;
  data = EEPROM.read( N_presets * N_presets_parameters + 24);
  data += EEPROM.read( N_presets * N_presets_parameters + 25) << 8;
  joy_X.set_input_range(static_cast<uint16_t>(data));

  data = 0;
  data = EEPROM.read( N_presets * N_presets_parameters + 26);
  data += EEPROM.read( N_presets * N_presets_parameters + 27) << 8;
  joy_Y.set_input_range(static_cast<uint16_t>(data));

  if (!pitchbend_enable)
  {
    joy_Y.compute_scaling_factor(JOY_BASE_TARGET_RANGE);
    joy_Y.set_min_max(-JOY_BASE_TARGET_RANGE, JOY_BASE_TARGET_RANGE);
  }
  else
  {
    joy_Y.set_min_max(-JOY_PB_TARGET_RANGE, JOY_PB_TARGET_RANGE - 1);
    joy_Y.compute_scaling_factor(JOY_PB_TARGET_RANGE);
  }
  joy_X.compute_scaling_factor(JOY_BASE_TARGET_RANGE);

}


void save_joy_input_ranges()

{

  EEPROM.write((N_presets) * N_presets_parameters + 24, static_cast<byte> (joy_X.get_input_range()));
  EEPROM.write((N_presets) * N_presets_parameters + 25, static_cast<byte> (joy_X.get_input_range() >> 8));
  EEPROM.write((N_presets) * N_presets_parameters + 26, static_cast<byte> (joy_Y.get_input_range()));
  EEPROM.write((N_presets) * N_presets_parameters + 27, static_cast<byte> (joy_Y.get_input_range() >> 8));

}
