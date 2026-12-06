#ifndef _modifier_notes_
#define _modifier_notes_

#include <TES_Button.h>


/*
      Combriat 2018, 2019, 2020, 2026
      This file is part of the OS embedded in the e-sax - TES
      This code is under GPL3


      This is the include file for the class managing modifiers notes:
      arpegiators, chords and transpositions
*/



class modifier_notes
{
  public:
    modifier_notes();

    void set_mode(byte _mode);

    void set_arp(unsigned int i, unsigned int N, float * times, int * notes);
    void set_arp(unsigned int i, unsigned int N, float * times, int * notes, char _name);
    void set_arp(unsigned int i, unsigned int N, float * times, int * notes, char _name, String * l_name);

    void set_chord(unsigned int i, unsigned int N, int * _notes);
    void set_chord(unsigned int i, unsigned int N, int * _notes, char _name);
    void set_chord(unsigned int i, unsigned int N, int * _notes, char _name, String * _long_name);

    void set_modifier(unsigned int i, int8_t _modifier);
    void set_temporary_transpose(int8_t _temporary_transpose);
    void set_permanent_transpose(int8_t _permanent_transpose);
    void update(TES_Button * _octave, TES_Button * _modifier_sub_up, TES_Button * _modifier_sub_down, TES_Button * * _modifiers, bool _played);
    void set_tempo(unsigned long _tempo);
    void set_sustain_scaling(int _sustain_scaling);

    bool apply(byte * note, byte * previous_note, TES_Button * * _modifiers, bool _replacing_chord);
    void stop();

    arpegio_mono * get_arp(unsigned int i);
    chord * get_chord(unsigned int i);
    int8_t get_modifier(unsigned int i);

  private:
    arpegio_mono arps[3];
    chord chords[3];
    int8_t modifiers[3] = {+1, -1, +7};
    int8_t temporary_transpose = 0;
    int8_t permanent_transpose = 0;
    byte mode = 0;
};



#endif
