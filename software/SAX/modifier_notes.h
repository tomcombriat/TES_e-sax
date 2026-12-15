#ifndef _modifier_notes_
#define _modifier_notes_


/*
      Combriat 2018, 2019, 2020, 2026
      This file is part of the OS embedded in the e-sax - TES
      This code is under GPL3


      This is the include file for the class managing one modifier note
*/


#define N_ACTION 6
enum modifier_action { MODIFIER_DISABLED,
                       MODIFIER_CHORD,
                       MODIFIER_ARP,
                       MODIFIER_ARP_RAND,
                       MODIFIER_TEMPORARY_TRANSPOSE,
                       MODIFIER_PERMANENT_TRANSPOSE };

class modifier_note
{
  public:
    modifier_note();

    void set_action(int8_t _action);
    void set_value(int8_t _modifier);
    int8_t get_action();
    int8_t get_value();
    String get_action_name();
    char get_short_action_name();
    String get_display_name();

    void set_temporary_transpose(int8_t _temporary_transpose);
    int8_t get_temporary_transpose();

    void pressed();
    void released();
    void update_pressed(bool _pressed);
    bool has_been_pressed();
    bool has_been_released();
    bool is_pressed();
    unsigned long get_last_press_time();
    void breath_out();
    void breath_in();


    bool apply(byte * note, byte * previous_note);
    void stop();

    void set_arp(unsigned int N, float * times, int * notes, char _name, String * l_name);
    void set_arp_sustain(int _sustain_scaling);
    void set_tempo(unsigned long);
    void set_chord(unsigned int N, int * _notes, char _name, String * _long_name);
    void load_arp(unsigned int selected);
    void load_chord(unsigned int selected);

  private:
    arpegio_mono arp;
    chord _chord;
    int8_t action = MODIFIER_DISABLED;
    int8_t value = 0;
    int8_t temporary_transpose = 0;
    bool currently_pressed = false;
    bool pressed_event = false;
    bool released_event = false;
    unsigned long last_press_time = 0;
    bool arp_prestarted = false;
};


#endif
