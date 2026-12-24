# PolyTechCodes

ESP32 code (Arduino IDE) for the polytechnic robotics sessions.

**Student page:** https://elxtronlabs.github.io/PolyTechCodes/

Each sketch is in `sketches/<name>/<name>.ino`, so it opens directly in the Arduino IDE.

## Turn the page on (once)

1. Open **Settings > Pages** in this repository.
2. Under **Build and deployment**, choose **Deploy from a branch**.
3. Choose the `main` branch and the `/ (root)` folder, then **Save**.

The page is usually live within a few minutes. Later changes to `main` appear the same way.

## Add a sketch

1. Choose **Add file > Create new file** and name it `sketches/my_sketch/my_sketch.ino`. The folder and file names must match. Paste the code and commit.
2. Edit `sketches.json` and add an entry. Only `folder` and `title` are required.

```json
{
  "folder": "my_sketch",
  "title": "My sketch",
  "group": "Sensors",
  "summary": "What it does, in one sentence.",
  "parts": ["ESP32 DevKit", "LED"],
  "wiring": [["LED", "long leg", "26"], ["LED", "short leg", "GND"]],
  "note": "A warning or tip.",
  "steps": ["First thing to do.", "Next thing to do."],
  "try": "A challenge for students."
}
```

Put a comma between entries, but not after the last one. In `wiring`, each row is part, its pin, ESP32 pin (a GPIO number such as `26`, or `3V3`, `VIN`, `GND`). Those pins light up on the board drawing.

If a sketch has a line like `const char DEVICE_NAME[] = "My-ESP32";`, the page adds a box where students can type their own name (used as the Bluetooth or WiFi name).

## Link to one sketch

Add `#` and the folder name with hyphens: https://elxtronlabs.github.io/PolyTechCodes/#blink

## Move or rename the repository

Change `OWNER` and `REPO` at the top of the script in `index.html`, and the links in this file.
