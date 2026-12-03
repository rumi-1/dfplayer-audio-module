# Audio Module

Plays piano notes with a DFPlayer Mini. There are 85 samples, from C1 to C8.

## Files

- `audio.ino`: Arduino Nano sketch that drives the DFPlayer
- `note_map.csv`: which track number plays which note

## SD card setup

Format the card as FAT32. Then copy the files on so the card looks like this:

```
SD card (root)
└── MP3/
    ├── 0001.mp3   (C1)
    ├── 0002.mp3   (C#1)
    ├── ...
    ├── 0037.mp3   (C4, middle C)
    ├── ...
    └── 0085.mp3   (C8)
```

- The folder must be named `MP3` and must be at the top level of the card.
- Filenames must be 4-digit numbers: `0001.mp3`, `0002.mp3`, and so on.
- If you copy from a Mac, run `dot_clean -m /Volumes/<card>` before ejecting. It deletes the hidden `._` files, which can confuse the DFPlayer.

## Wiring

| DFPlayer | Nano |
|---|---|
| TX | A0 (RX) |
| RX | A1 (TX) |
| VCC | 5V |
| GND | GND |
| SPK1 / SPK2 | Speaker |

## Usage

Play a note with:

```cpp
player.playMp3Folder(track);
```

To work out the track number for a note:

```
track = (octave - 1) * 12 + semitone + 1
```

The semitone values are C=0, C#=1, D=2, D#=3, E=4, F=5, F#=6, G=7, G#=8, A=9, A#=10, B=11. You can also use track = MIDI note - 23.

| Note | Track |
|---|---|
| C4 | 37 |
| D4 | 39 |
| E4 | 41 |
| A4 | 46 |

Use `playMp3Folder()`, not `play()`. `play()` picks files by the order they were copied onto the card, not by name. The DFPlayer plays one file at a time, so each new note cuts off the previous one.

## Credits

- **Piano samples:** from [Tone.js](https://tonejs.github.io/)
- **DFPlayer library:** [DFRobotDFPlayerMini](https://github.com/DFRobot/DFRobotDFPlayerMini) by DFRobot.
