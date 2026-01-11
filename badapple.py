import serial
import time
import os
import sys

# Configuration for Max Stable 24 FPS at 500k Baud
PORT = 'COM6'
BAUD = 500000
WIDTH = 96
HEIGHT = 72
FPS = 24
RAW_FILE = "badapple_96x72.raw"

FRAME_SIZE = (WIDTH * HEIGHT) // 8

print(f"Bad Apple Max Stable 24 FPS Streamer - {WIDTH}x{HEIGHT}")
print(f"Baud: {BAUD} | Target: {FPS} FPS")

if not os.path.exists(RAW_FILE):
    print(f"\nError: {RAW_FILE} not found!")
    print(f"RUN HIS TO GENERATE:")
    print(f'ffmpeg -i badapple.mp4 -vf "fps={FTPS},scale={WIDTH}:{HEIGHT},format=monow" -f rawvideo {RAW_FILE}')
    sys.exit(1)

print(f"Opening port {PORT}...")
try:
    ser = serial.Serial(PORT, BAUD, timeout=1, dsrdtr=False, rtscts=False)
except Exception as e:
    print(f"Failed to open port: {e}")
    sys.exit(1)

time.sleep(1.5)
ser.reset_input_buffer()
ser.reset_output_buffer()

print("Handshaking...")
ser.write(b"PING\n")
ser.flush()

connected = False
start_wait = time.time()
while time.time() - start_wait < 5:
    if ser.in_waiting:
        line = ser.readline().decode(errors='ignore').strip()
        if "READY" in line:
            print("ESP32 Connected!")
            connected = True
            break
    time.sleep(0.01)

if not connected:
    print("Warning: Handshake failed. Trying to stream anyway...")
    time.sleep(1)

f = open(RAW_FILE, "rb")
start_time = time.time()
frame_count = 0

print(f"Streaming {RAW_FILE} at {FPS} FPS...")
try:
    while True:
        frame_start = time.time()
        
        data = f.read(FRAME_SIZE)
        if not data:
            print("\nLooping video...")
            f.seek(0)
            data = f.read(FRAME_SIZE)
            
        ser.write(b"FRAME")
        ser.write(data)
        ser.flush()
        
        frame_count += 1
        
        if frame_count % 30 == 0:
            elapsed = time.time() - start_time
            print(f"Sent {frame_count:5d} frames | Actual FPS: {frame_count/elapsed:.1f} | Max Stability")
            
        # Precise timing for 24 FPS
        elapsed_loop = time.time() - frame_start
        sleep_time = (1.0 / FPS) - elapsed_loop
        if sleep_time > 0:
            time.sleep(sleep_time)
            
except KeyboardInterrupt:
    print("\n\nPlayback stopped by user.")
finally:
    ser.close()
    f.close()
    print("Serial port closed.")
