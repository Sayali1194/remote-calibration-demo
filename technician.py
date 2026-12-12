"""Plays the remote service person: calibrates the device without a visit."""
import os
import subprocess

REFERENCE_MM = 500  # known true distance at the installation

exe = "device.exe" if os.name == "nt" else "./device"
device = subprocess.Popen([exe], stdin=subprocess.PIPE,
                          stdout=subprocess.PIPE, text=True)

def send(command):
    device.stdin.write(command + "\n")
    device.stdin.flush()
    reply = device.stdout.readline().strip()
    print(f"-> {command}\n<- {reply}\n")
    return dict(field.split("=", 1) for field in reply.split())

status = send("STATUS")
version = int(status["version"]) + 1
scale = 1000
offset = REFERENCE_MM - int(status["raw"])

print("Good calibration:")
send(f"CAL {version} {offset} {scale} {REFERENCE_MM}")
print("Bad calibration (rejected, old values stay):")
send(f"CAL {version + 1} {-offset} {scale} {REFERENCE_MM}")

device.stdin.close()
device.wait()
