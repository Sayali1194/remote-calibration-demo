# Remote calibration demo

Calibrating a shower's ultrasonic distance sensor without a site visit.
The sensor, device and storage are **simulated on a PC**; it has not been run on hardware.

## Run (needs gcc, make, Python 3)
    make test    # unit tests
    make demo    # remote calibration session

## Design
- `calibration.c`: portable logic with no hardware calls, so it is testable on a PC.
- Safety: range limits, increasing version numbers (blocks old commands),
  and a check against a known reference distance before new values become active.
- `storage_file.c`: two checksummed slots, so an interrupted write keeps the last good data.
- `ROLLBACK` returns to the previous values (one level).
- `device.c`: median filter on samples, simple text protocol.

## Limitations and next steps
- Text over stdin/stdout stands in for the network. Next: MQTT over TLS, device authentication.
- ESP32 port: real sensor driver, NVS storage, FreeRTOS tasks.
- Offset is computed from a single reference point; two points would also fit scale.
- A remote technician needs a trusted reference (for example a fixed, known distance in the install).
