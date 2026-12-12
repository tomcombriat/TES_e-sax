
octave.manual_input(bool(current_touch & 0b000000000000000000000001));

unsigned int current_touch_no_oct = current_touch & (0b011111111111111111111110);

if (global_mode == MODE_NORMAL) {


  unsigned int current_touch_no_mod = current_touch & (0b011111111111111111111110);  // removing dead valves and modifiers

/// Note mapping
#ifdef NOTE_CONFIG
  Serial.println(current_touch_no_mod, NOTE_CONFIG);
  delay(500);
#endif


  switch (current_touch_no_mod) {

    case 2048:  //A# bass
      note[0] = 46;
      break;
    case 133120:
      note[0] = 47;  //B
      break;
    case 134144:  //C bass
      note[0] = 48;
      break;
    case 134400:  //C# bass
      note[0] = 49;
      break;
    case 4328448:  //D
      note[0] = 50;
      break;
    case 4336640:  //D#
      note[0] = 51;
      break;
    case 4328576:  //E
      note[0] = 52;
      break;
    case 4328640:  //F
      note[0] = 53;
      break;
    case 4852864:  //F#
      note[0] = 54;
      break;
    case 4329152:  //F# (sub down)
      note[0] = 54;
      break;
    case 4852928:  //G
      note[0] = 55;
      break;
    case 4852932:  //G#
      note[0] = 56;
      break;
    case 4853188:  //G# (C#)
      note[0] = 56;
      break;
    case 4851908:  //G# (B)
      note[0] = 56;
      break;
    case 4720836:  //G#  (Bb)
      note[0] = 56;
      break;
    case 4918464:  //A
      note[0] = 57;
      break;
    case 4394176:  //A (F)
      note[0] = 57;
      break;
    case 4918400:  //A (F#)
      note[0] = 57;
      break;
    case 4394112:  //A (E)
      note[0] = 57;
      break;
    case 4393984:  //A (D)
      note[0] = 57;
      break;
    case 4402176:  //A (D#)
      note[0] = 57;
      break;
    case 199680:  //A (C)
      note[0] = 57;
      break;
    case 4918466:  //A# (std)
      note[0] = 58;
      break;
    case 4918472:  //A# (mod down)
      note[0] = 58;
      break;
    case 4394178:  //A# (F)
      note[0] = 58;
      break;
    case 4951170:  //A# (F#)
      note[0] = 58;
      break;
    case 4394114:  //A# (E)
      note[0] = 58;
      break;
    case 4393986:  //A# (D)
      note[0] = 58;
      break;
    case 4402178:  //A# (D#)
      note[0] = 58;
      break;
    case 199682:  //A# (C)
      note[0] = 58;
      break;
    case 4951234:  //B
      note[0] = 59;
      left_menu.manual_input(1);
      break;
    case 4918496:  //C
      note[0] = 60;
      right_menu.manual_input(1);
      break;
    case 4852960:  //C (G)
      note[0] = 60;
      break;
    case 4394208:  //C (F)
      note[0] = 60;
      break;
    case 4328672:  //C (F (G)))
      note[0] = 60;
      break;
    case 4918432:  //C (F#)
      note[0] = 60;
      break;
    case 4852896:  //C (F# (G))
      note[0] = 60;
      break;
    case 4394144:  //C (E)
      note[0] = 60;
      break;
    case 4328608:  //C (E (G))
      note[0] = 60;
      break;
    case 4394016:  //C (D)
      note[0] = 60;
      break;
    case 4328480:  //C (D (G))
      note[0] = 60;
      break;
    case 4402208:  //C (D#)
      note[0] = 60;
      break;
    case 4336672:  //C (D# (G))
      note[0] = 60;
      break;
    case 4967618:  //C (mod mid)
      note[0] = 60;
      break;
    case 4951266:  //C#
      note[0] = 61;
      break;
    case 4394210:  //C# (F)
      up_menu.manual_input(1);
      note[0] = 61;
      break;
    case 4951202:  //C# (F#)
      down_menu.manual_input(1);
      note[0] = 61;
      break;
    case 4394146:  //C# (E)
      note[0] = 61;
      break;
    case 4394018:  //C# (D)
      note[0] = 61;
      break;
    case 4402210:  //C# (D#)
      note[0] = 61;
      break;
    case 199714:  //C# (C)
      note[0] = 61;
      break;
    case 5999842:  //D
      note[0] = 62;
      break;
    case 6003938:  //D#
      note[0] = 63;
      break;
    case 6003954:  //E
      note[0] = 64;
      break;
    case 6266098:  //F
      note[0] = 65;
      break;
    case 8363250:  //F#
      note[0] = 66;
      break;
  }
}

else {

  modifier_up.manual_input(bool(current_touch & 0b000000000000000000010000));
  modifier_mid.manual_input(bool(current_touch & 0b000000000100000000000000));
  modifier_down.manual_input(bool(current_touch & 0b000000000000000000001000));
  modifier_sub_up.manual_input(bool(current_touch & 0b001000000000000000000000));
  modifier_sub_down.manual_input(bool(current_touch & 0b000000000000001000000000));

  unsigned int current_touch_no_mod = current_touch & (0b010111111011110111100110);  // removing dead valves and modifiers

/// Note mapping
#ifdef NOTE_CONFIG
  Serial.println(current_touch_no_mod, NOTE_CONFIG);
  delay(500);
#endif



  switch (current_touch_no_mod) {

    case 2048:  //A# bass
      note[0] = 46;
      break;
    case 133120:
      note[0] = 47;  //B
      break;
    case 134144:  //C bass
      note[0] = 48;
      break;
    case 134400:  //C# bass
      note[0] = 49;
      break;
    case 4328448:  //D
      note[0] = 50;
      break;
    case 4336640:  //D#
      note[0] = 51;
      break;
    case 4328576:  //E
      note[0] = 52;
      break;
    case 4328640:  //F
      note[0] = 53;
      break;
    case 4852864:  //F#
      note[0] = 54;
      break;
    case 4852928:  //G
      note[0] = 55;
      break;
    case 4852932:  //G#
      note[0] = 56;
      break;
    case 4853188:  //G# (C#)
      note[0] = 56;
      break;
    case 4851908:  //G# (B)
      note[0] = 56;
      break;
    case 4720836:  //G#  (Bb)
      note[0] = 56;
      break;
    case 4918464:  //A
      note[0] = 57;
      break;
    case 4394176:  //A (F)
      note[0] = 57;
      break;
    case 4918400:  //A (F#)
      note[0] = 57;
      break;
    case 4394112:  //A (E)
      note[0] = 57;
      break;
    case 4393984:  //A (D)
      note[0] = 57;
      break;
    case 4402176:  //A (D#)
      note[0] = 57;
      break;
    case 199680:  //A (C)
      note[0] = 57;
      break;
    case 4918466:  //A# (std)
      note[0] = 58;
      break;
    case 4394178:  //A# (F)
      note[0] = 58;
      break;
    case 4951170:  //A# (F#)
      note[0] = 58;
      break;
    case 4394114:  //A# (E)
      note[0] = 58;
      break;
    case 4393986:  //A# (D)
      note[0] = 58;
      break;
    case 4402178:  //A# (D#)
      note[0] = 58;
      break;
    case 199682:  //A# (C)
      note[0] = 58;
      break;
    case 4951234:  //B
      note[0] = 59;
      left_menu.manual_input(1);
      break;
    case 4918496:  //C
      note[0] = 60;
      right_menu.manual_input(1);
      break;
    case 4852960:  //C (G)
      note[0] = 60;
      break;
    case 4394208:  //C (F)
      note[0] = 60;
      break;
    case 4328672:  //C (F (G)))
      note[0] = 60;
      break;
    case 4918432:  //C (F#)
      note[0] = 60;
      break;
    case 4852896:  //C (F# (G))
      note[0] = 60;
      break;
    case 4394144:  //C (E)
      note[0] = 60;
      break;
    case 4328608:  //C (E (G))
      note[0] = 60;
      break;
    case 4394016:  //C (D)
      note[0] = 60;
      break;
    case 4328480:  //C (D (G))
      note[0] = 60;
      break;
    case 4402208:  //C (D#)
      note[0] = 60;
      break;
    case 4336672:  //C (D# (G))
      note[0] = 60;
      break;
    case 4951266:  //C#
      note[0] = 61;
      break;
    case 4394210:  //C# (F)
      up_menu.manual_input(1);
      note[0] = 61;
      break;
    case 4951202:  //C# (F#)
      down_menu.manual_input(1);
      note[0] = 61;
      break;
    case 4394146:  //C# (E)
      note[0] = 61;
      break;
    case 4394018:  //C# (D)
      note[0] = 61;
      break;
    case 4402210:  //C# (D#)
      note[0] = 61;
      break;
    case 199714:  //C# (C)
      note[0] = 61;
      break;
    case 5999842:  //D
      note[0] = 62;
      break;
    case 6003938:  //D#
      note[0] = 63;
      break;
    case 6266082:  //E
      note[0] = 64;
      break;
  }
}

/*Serial.println(current_touch_no_oct);
delay(500);*/
switch (current_touch_no_oct) {
  case 4893922:
    up_preset.manual_input(1);
    break;
  case 691426:
    down_preset.manual_input(1);
    break;
    case 4885602:
    tap.add_tap();
    break;


}
