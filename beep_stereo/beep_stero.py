import math
import wave
import struct

# Parameters for WAV file generation
samplerate = 48000     # 48 kHz sample rate
duration_s = 0.025      # 0.25 seconds
num_frames = int(samplerate * duration_s)
# freq = 261.26           # 440 Hz, "A4" tone
freq = 440           # 440 Hz, "A4" tone
amplitude = 0.1        # amplitude scale [0..1]

# Generate the WAV file (beep_stereo.wav)
with wave.open("beep_stereo.wav", 'wb') as wf:
    wf.setnchannels(2)       # stereo
    wf.setsampwidth(2)       # 16 bits per sample
    wf.setframerate(samplerate)
    for i in range(num_frames):
        t = i / samplerate
        sample_val = amplitude * math.sin(2 * math.pi * freq * t)
        # Scale to 16-bit range
        val_int = int(sample_val * 32767)
        # Pack as little-endian 16-bit stereo (L, R)
        data = struct.pack('<hh', val_int, val_int)
        wf.writeframesraw(data)

# --- 1. Convert the entire WAV file into a C array and save to file ---

# Read the complete WAV file
with open("beep_stereo.wav", "rb") as f:
    wav_data = f.read()

# Prepare the C array for the full WAV file
output_lines_full = []
output_lines_full.append("const uint8_t beep_stereo_wav[] = {")
line_length = 12
line = "   "
for i, b in enumerate(wav_data):
    line += f"0x{b:02X}, "
    if (i + 1) % line_length == 0:
        output_lines_full.append(line)
        line = "   "
if line.strip():
    output_lines_full.append(line)
output_lines_full.append("};")
output_lines_full.append(f"const uint32_t beep_stereo_wav_len = {len(wav_data)};")
output_str_full = "\n".join(output_lines_full)

# Write the full array to a text file
with open("beep_stereo_array.h", "w") as outfile:
    outfile.write(output_str_full)


# Optionally, print the outputs to the console
print("Full WAV array saved to beep_stereo_array.txt")
print("PCM data array saved to _array_data.txt")
