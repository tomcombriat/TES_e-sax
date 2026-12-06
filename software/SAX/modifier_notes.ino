#include "modifier_notes.h"
#include "note_manager.h"



/*
      Combriat 2018, 2019, 2020, 2026
      This file is part of the OS embedded in the e-sax - TES
      This code is under GPL3


      This is the class file for the class managing modifiers notes:
      arpegiators, chords and transpositions
*/



modifier_notes::modifier_notes() {}

void modifier_notes::set_mode(byte _mode)
{
  mode = _mode;
}

void modifier_notes::set_arp(unsigned int i, unsigned int N, float * times, int * notes)
{
  arps[i].set_notes(N, times, notes);
}

void modifier_notes::set_arp(unsigned int i, unsigned int N, float * times, int * notes, char _name)
{
  arps[i].set_notes(N, times, notes, _name);
}

void modifier_notes::set_arp(unsigned int i, unsigned int N, float * times, int * notes, char _name, String * l_name)
{
  arps[i].set_notes(N, times, notes, _name, l_name);
}

void modifier_notes::set_chord(unsigned int i, unsigned int N, int * _notes)
{
  chords[i].set_notes(N, _notes);
}

void modifier_notes::set_chord(unsigned int i, unsigned int N, int * _notes, char _name)
{
  chords[i].set_notes(N, _notes, _name);
}

void modifier_notes::set_chord(unsigned int i, unsigned int N, int * _notes, char _name, String * _long_name)
{
  chords[i].set_notes(N, _notes, _name, _long_name);
}

void modifier_notes::set_modifier(unsigned int i, int8_t _modifier)
{
  modifiers[i] = _modifier;
}

void modifier_notes::set_temporary_transpose(int8_t _temporary_transpose)
{
  temporary_transpose = _temporary_transpose;
}

void modifier_notes::set_permanent_transpose(int8_t _permanent_transpose)
{
  permanent_transpose = _permanent_transpose;
}

void modifier_notes::update(TES_Button * _octave, TES_Button * _modifier_sub_up, TES_Button * _modifier_sub_down, TES_Button * * _modifiers, bool _played)
{
  if (_octave->has_been_pressed()) temporary_transpose += 12;
  if (_octave->has_been_released()) temporary_transpose -= 12;
  if (_modifier_sub_up->has_been_released()) permanent_transpose += 12;
  if (_modifier_sub_down->has_been_released()) permanent_transpose -= 12;

  if (mode == MODE_ARPEGIO || mode == MODE_ARPEGIO_RAND)
  {
    if (_modifiers[0]->has_been_released())
    {
      arps[0].stop();
      if (_modifiers[1]->is_pressed() && !arps[1].is_started()) arps[1].start();
      if (_modifiers[2]->is_pressed() && !arps[2].is_started()) arps[2].start();
    }
    if (_modifiers[1]->has_been_released())
    {
      arps[1].stop();
      if (_modifiers[0]->is_pressed() && !arps[0].is_started()) arps[0].start();
      if (_modifiers[2]->is_pressed() && !arps[2].is_started()) arps[2].start();
    }
    if (_modifiers[2]->has_been_released())
    {
      arps[2].stop();
      if (_modifiers[0]->is_pressed() && !arps[0].is_started()) arps[0].start();
      if (_modifiers[1]->is_pressed() && !arps[1].is_started()) arps[1].start();
    }

    if (_played)
    {
      for (byte i = 0; i < 3; i++)
      {
        if (_modifiers[i]->has_been_pressed() && !arps[i].is_started())
        {
          arps[i].start();
          for (byte j = 0; j < 3; j++) if (j != i) arps[j].stop();
        }
      }
    }
    else
    {
      int last_in_arp = -1;
      unsigned long last_time = 0;
      for (byte i = 0; i < 3; i++)
      {
        if (_modifiers[i]->is_pressed() && _modifiers[i]->get_last_press_time() > last_time)
        {
          last_time = _modifiers[i]->get_last_press_time();
          last_in_arp = i;
        }
      }
      if (last_in_arp != -1) arps[last_in_arp].start();
    }
  }
}

void modifier_notes::set_tempo(unsigned long _tempo)
{
  for (byte i = 0; i < 3; i++) arps[i].set_tempo(_tempo);
}

void modifier_notes::set_sustain_scaling(int _sustain_scaling)
{
  for (byte i = 0; i < 3; i++) arps[i].set_sustain_scaling(_sustain_scaling);
}

bool modifier_notes::apply(byte * note, byte * previous_note, TES_Button * * _modifiers, bool _replacing_chord)
{
  if (note[0] == 0) return false;

  for (byte i = 0; i < POLYPHONY; i++)
  {
    if (note[i] != 0) note[i] += permanent_transpose + temporary_transpose;
  }

  if (mode == MODE_EWI)
  {
    if (_modifiers[0]->is_pressed()) note[0] += modifiers[0];
    if (_modifiers[1]->is_pressed()) note[0] += modifiers[1];
    if (_modifiers[2]->is_pressed()) note[0] += modifiers[2];
  }

  if (mode == MODE_ARPEGIO || mode == MODE_ARPEGIO_RAND)
  {
    for (byte i = 0; i < 3; i++)
    {
      if (arps[i].is_started())
      {
        arps[i].change(note[0]);
        note[0] = arps[i].next();
      }
    }
  }

  if (mode == MODE_CHORD)
  {
    if (_replacing_chord == true)
    {
      int last_in_chord = -1;
      unsigned long last_time = 0;
      for (byte i = 0; i < 3; i++)
      {
        if (_modifiers[i]->is_pressed() && _modifiers[i]->get_last_press_time() > last_time)
        {
          last_time = _modifiers[i]->get_last_press_time();
          last_in_chord = i;
        }
      }
      if (last_in_chord != -1) chords[last_in_chord].apply(note, previous_note);
    }
    else
    {
      if (_modifiers[0]->is_pressed()) chords[0].apply(note, previous_note);
      if (_modifiers[1]->is_pressed()) chords[1].apply(note, previous_note);
      if (_modifiers[2]->is_pressed()) chords[2].apply(note, previous_note);
    }

    if (_modifiers[0]->has_been_pressed() || _modifiers[1]->has_been_pressed() || _modifiers[2]->has_been_pressed()) return true;
    if (_modifiers[0]->has_been_released() || _modifiers[1]->has_been_released() || _modifiers[2]->has_been_released()) return true;
  }

  return false;
}

void modifier_notes::stop()
{
  for (byte i = 0; i < 3; i++) arps[i].stop();
}

arpegio_mono * modifier_notes::get_arp(unsigned int i)
{
  return &arps[i];
}

chord * modifier_notes::get_chord(unsigned int i)
{
  return &chords[i];
}

int8_t modifier_notes::get_modifier(unsigned int i)
{
  return modifiers[i];
}
