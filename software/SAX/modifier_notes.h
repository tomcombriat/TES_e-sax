#ifndef _modifier_notes_
#define _modifier_notes_


/*
      Combriat 2018, 2019, 2020, 2026
      This file is part of the OS embedded in the e-sax - TES
      This code is under GPL3


      This is the include file for the class managing one modifier note
*/


enum modifier_action { MODIFIER_DISABLED,
                       MODIFIER_CHORD,
                       MODIFIER_ARP,
                       MODIFIER_TEMPORARY_TRANSPOSE,
                       MODIFIER_PERMANENT_TRANSPOSE };

class modifier_note
{
  public:
    modifier_note();

    void set_mode(byte _mode);

    void set_action(byte _action);
    void set_value(int8_t _modifier);
    byte get_action();
    int8_t get_value();
    String get_action_name();
    char get_display_name();

    void set_temporary_transpose(int8_t _temporary_transpose);
    void set_permanent_transpose(int8_t _permanent_transpose);
    int8_t get_temporary_transpose();
    int8_t get_permanent_transpose();

    void pressed();
    void released();
    void update_pressed(bool _pressed);
    bool has_been_pressed();
    bool has_been_released();
    bool is_pressed();
    unsigned long get_last_press_time();

    bool apply(byte * note, byte * previous_note);
    void stop();

    void set_arp(unsigned int N, float * times, int * notes, char _name, String * l_name);
    void set_chord(unsigned int N, int * _notes, char _name, String * _long_name);
    void load_arp(unsigned int selected);
    void load_chord(unsigned int selected);

  private:
    arpegio_mono arp;
    chord _chord;
    byte action = MODIFIER_DISABLED;
    int8_t value = 0;
    int8_t temporary_transpose = 0;
    int8_t permanent_transpose = 0;
    byte mode = 0;
    bool currently_pressed = false;
    bool pressed_event = false;
    bool released_event = false;
    unsigned long last_press_time = 0;
};


#endif
