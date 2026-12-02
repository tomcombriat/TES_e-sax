if (global_mode == MODE_NORMAL) {

  octave.manual_input(bool(current_touch & 0b000000000000000000000001));

  unsigned int current_touch_no_mod = current_touch & (0b011111111111111111111110);  // removing dead valves and modifiers

  /// Note mapping
  Serial.println(current_touch_no_mod);
  delay(500);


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
      break; /// stopped here
    case 4426962-16:  //A# (F)
      note[0] = 58;
      break;
    case 4951186-16:  //A# (F#)
      note[0] = 58;
      break;
    case 4426898-16:  //A# (E)
      note[0] = 58;
      break;
    case 4426770-16:  //A# (D)
      note[0] = 58;
      break;
    case 4434962-16:  //A# (D#)
      note[0] = 58;
      break;
    case 232466-16:  //A# (C)
      note[0] = 58;
      break;
    case 4951250-16:  //B
      note[0] = 59;
      left_menu.manual_input(1);
      break;
    case 4918512-16:  //C
      note[0] = 60;
      right_menu.manual_input(1);
      break;       
    case 4852976-16:  //C (G)
      note[0] = 60;
      break;
    case 4394224-16:  //C (F)
      note[0] = 60;
      break;
    case 4328688-16:  //C (F (G)))
      note[0] = 60;
      break;
    case 4918456-16:  //C (F#)
      note[0] = 60;
      break;
    case 4852920-16:  //C (F# (G))
      note[0] = 60;
      break;
    case 4394168-16:  //C (E)
      note[0] = 60;
      break; 
    case 4328624-16:  //C (E (G))
      note[0] = 60;
      break;
    case 4394032-16:  //C (D)
      note[0] = 60;
      break;
    case 4328496-16:  //C (D (G))
      note[0] = 60;
      break;
    case 4402224-16:  //C (D#)
      note[0] = 60;
      break;
    case 4336688-16:  //C (D# (G))
      note[0] = 60;
      break;
    case 4967634-16:  //C (mod mid)
      note[0] = 60;
      break;
    case 4951282-16:  //C#
      note[0] = 61;
      break;
    case 4426994-16:  //C# (F)
      up_menu.manual_input(1);
      note[0] = 61;
      break;
    case 4951218-16:  //C# (F#)
      down_menu.manual_input(1);
      note[0] = 61;
      break;
    case 4426930-16:  //C# (E)
      note[0] = 61;
      break;
    case 4426802-16:  //C# (D)
      note[0] = 61;
      break;
    case 4434994-16:  //C# (D#)
      note[0] = 61;
      break;
    case 232498-16:  //C# (C)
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
  Serial.println("coucou");
}
