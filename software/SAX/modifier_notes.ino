#include "modifier_notes.h"
#include "note_manager.h"


modifier_note::modifier_note() {}

void modifier_note::set_action(int8_t _action) {

  action = _action;
  if (action >= N_ACTION) action = 0;
  else if (action == 0) action = N_ACTION - 1;
  if (action == MODIFIER_ARP_RAND) arp.set_random(true);
  else if (action == MODIFIER_ARP) arp.set_random(false);
}

void modifier_note::set_value(int8_t _modifier) {
  value = _modifier;
}

int8_t modifier_note::get_action() {
  return action;
}

int8_t modifier_note::get_value() {
  return value;
}

void modifier_note::set_arp_sustain(int _sustain_scaling) {
  if ((action == MODIFIER_ARP) || (action == MODIFIER_ARP_RAND)) arp.set_sustain_scaling(_sustain_scaling);
}

void modifier_note::set_tempo(unsigned long _tempo) {
  if ((action == MODIFIER_ARP) || (action == MODIFIER_ARP_RAND)) arp.set_tempo(_tempo);
}

String modifier_note::get_action_name() {
  switch (action) {
    case MODIFIER_CHORD:
      return "Chd";
    case MODIFIER_ARP:
      return "Arp";
    case MODIFIER_ARP_RAND:
      return "ArpR";
    case MODIFIER_TEMPORARY_TRANSPOSE:
      return "Tmp";
    case MODIFIER_PERMANENT_TRANSPOSE:
      return "Prm";
    default:
      return "Off";
  }
}

char modifier_note::get_short_action_name() {
  switch (action) {
    case MODIFIER_CHORD:
      return 'C';
    case MODIFIER_ARP:
      return 'A';
    case MODIFIER_ARP_RAND:
      return 'R';
    case MODIFIER_TEMPORARY_TRANSPOSE:
      return 'T';
    case MODIFIER_PERMANENT_TRANSPOSE:
      return 'P';
    default:
      return 'O';
  }
}

String modifier_note::get_display_name() {
  if (action == MODIFIER_CHORD) return String(_chord.get_name());
  if (action == MODIFIER_ARP || action == MODIFIER_ARP_RAND) return String(arp.get_name());
  else return String(value);
}

void modifier_note::set_temporary_transpose(int8_t _temporary_transpose) {
  temporary_transpose = _temporary_transpose;
}



int8_t modifier_note::get_temporary_transpose() {
  return temporary_transpose;
}



void modifier_note::pressed() {
  pressed_event = true;
  currently_pressed = true;
  last_press_time = millis();

  if (action == MODIFIER_TEMPORARY_TRANSPOSE) temporary_transpose += value;
  else if (action == MODIFIER_ARP || action == MODIFIER_ARP_RAND) arp_prestarted = true;  //
}

void modifier_note::released() {
  released_event = true;
  currently_pressed = false;

  if (action == MODIFIER_TEMPORARY_TRANSPOSE) temporary_transpose -= value;
  else if (action == MODIFIER_ARP || action == MODIFIER_ARP_RAND) arp.stop();
}

void modifier_note::update_pressed(bool _pressed) {
  currently_pressed = _pressed;
}

bool modifier_note::has_been_pressed() {
  bool r = pressed_event;
  pressed_event = false;
  return r;
}

bool modifier_note::has_been_released() {
  bool r = released_event;
  released_event = false;
  return r;
}

bool modifier_note::is_pressed() {
  return currently_pressed;
}

unsigned long modifier_note::get_last_press_time() {
  return last_press_time;
}

bool modifier_note::apply(byte* note, byte* previous_note) {
  if (note[0] == 0) return false;

  if (action == MODIFIER_TEMPORARY_TRANSPOSE) {
    for (byte i = 0; i < POLYPHONY; i++) {
      if (note[i] != 0) note[i] += temporary_transpose;
    }
    return false;
  }

  if (action == MODIFIER_ARP || action == MODIFIER_ARP_RAND) 
  {
    if (arp_prestarted) {
      arp.start();
      arp_prestarted = false;
    }

    if (arp.is_started()) {
      arp.change(note[0]);
      note[0] = arp.next();
    }
}

  if (action == MODIFIER_CHORD && currently_pressed) {
    _chord.apply(note, previous_note);
    return true;
  }

  if ((action == MODIFIER_CHORD || action == MODIFIER_ARP || action == MODIFIER_ARP_RAND) && (pressed_event || released_event)) return true;

  return false;
}

void modifier_note::stop() {
  arp.stop();
}

void modifier_note::set_arp(unsigned int N, float* times, int* notes, char _name, String* l_name) {
  arp.set_notes(N, times, notes, _name, l_name);
}

void modifier_note::set_chord(unsigned int N, int* _notes, char _name, String* _long_name) {
  _chord.set_notes(N, _notes, _name, _long_name);
}

void modifier_note::load_arp(unsigned int selected) {
  if (selected >= N_ARP) selected = 0;
  value = selected;
  arp.set_notes(arp_N[selected], arp_times[selected], arp_notes[selected], arp_name[selected], arp_long_names[selected]);
}

void modifier_note::load_chord(unsigned int selected) {
  if (selected >= N_CHORD) selected = 0;
  value = selected;
  _chord.set_notes(chord_N[selected], chord_notes[selected], chord_name[selected], chord_long_names[selected]);
}

void modifier_note::breath_out() {
  if ((action == MODIFIER_ARP || action == MODIFIER_ARP_RAND) && arp.is_started()) arp.stop();
}

void modifier_note::breath_in() {
  if ((action == MODIFIER_ARP || action == MODIFIER_ARP_RAND) && is_pressed()) arp_prestarted=true;
}
