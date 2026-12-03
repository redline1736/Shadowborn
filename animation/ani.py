import mss
import time
import keyboard
import os

def record(output_folder="frames", duration=5):
    os.makedirs(output_folder, exist_ok=True)

    with mss.mss() as sct:
        monitor = sct.monitors[1]  # full screen
        start_time = time.time()
        frame = 0

        print("Recording started...")

        while time.time() - start_time < duration:
            sct_img = sct.grab(monitor)
            filename = f"{output_folder}/frame_{frame:05d}.png"

            mss.tools.to_png(sct_img.rgb, sct_img.size, output=filename)
            frame += 1

    print(f"Done! Captured {frame} frames.")


print("Press CTRL + R to start recording...")

# Wait until hotkey is pressed
keyboard.wait("ctrl+r")

# Start capturing screenshots
record(duration=5)   # change 5 to however many seconds you want
