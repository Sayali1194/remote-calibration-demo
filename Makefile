CFLAGS = -std=c11 -Wall -Wextra

all: device test

device: device.c calibration.c storage_file.c
	$(CC) $(CFLAGS) -o $@ $^

test: test_calibration.c calibration.c
	$(CC) $(CFLAGS) -o test_runner $^
	./test_runner

demo: device
	python3 technician.py

.PHONY: all test demo
