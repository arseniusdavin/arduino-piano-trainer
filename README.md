# Arduino Piano Trainer

**iPiano** started in 2020 as my microcontroller course project at BINUS University, made with my classmate **Rheinnacya Ivanne**. This is the cleaned-up code.

A 25-key piano for the Arduino Uno with a memory game. Play freely, or press a level button: the Arduino plays four notes and you repeat them. A green light means correct, red means wrong.

| Level | Button | Notes used |
|---|---|---|
| Easy | 2 | 8 |
| Medium | 3 | 16 |
| Hard | 4 | 25 |

## Other pins

| Part | Pin |
|---|---|
| Keys 1-8, 9-16, 17-25 | A3, A4, A5 |
| Speaker | 8 |
| Red LED, green LED | 5, 6 |

Wire the level buttons to GND. Each group of keys shares one analog pin through a resistor ladder: every key gives a different voltage. Change `KEY_LIMIT` to match the readings from your resistors. With no key pressed, the pin should read close to 1023.

No extra libraries are needed.

## License

MIT. See [LICENSE](LICENSE).
