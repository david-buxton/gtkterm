// Test1. test lis_sig()

Issue:

lis_sig() is defined in serial.c and called by interface.c

Unlike baud.c, however, serial.c may have numerous dependencies on other GTKTerm modules, which
could cause linker errors when building our test executable.

Approach:

Manual integration test

NB. This regression test won't run automatically through meson test

Test procedure

1. Add a g_print() inside the ioctl() failure branch in lis_sig()       # done
2. Run GTKTerm with a virtual serial port.                               # done
3. Confirm that ENOTTY is encountered but the connection remains open.  # done
4. Send and receive serial data to confirm continued operation.         # done
5. Temporarily revert our fix to if (errno != EINVAL).              # done
6. Repeat the test and confirm that GTKTerm closes the port.    # done
7. Restore the fix and remove the temporary logging.  # done

//Test 2.  test udev()

Test procedure:

1. Temporarily restore the original initial check in device_monitor_start()   # done
2. Rebuild and run      # done
3. expect the port to open successfully but then immediately close because udev cannot find the virtual serial device   # done
4. Restore the fix


// Test 3. Disconnections and reconnections

Test //	Expected behaviour // GTKTerm handles disconnection gracefully

3.2. Terminate socat while connected

Send stream of data via simulated device:

while true; do printf 'TEMP=23.5\r\n' > /dev/pts/4; sleep 1; done

terminate socat using Ctrl+C in its terminal

Observed: GTKTerm successfully detects the unexpected disconnection through the io_err() callback and closes the serial port.


3.3 Reconnection // Communication can be restored without restarting the application if data stops and then socat is restarted

1. Stop the simulated data
2. Restart socat
3. Without restarting GTKTerm, attempt to reopen the virtual port through the GUI.

Observed - no issues, GKTerm again starts recieving data once the simulated device starts sending again




3.3. Attempt to open a nonexistent port	 // Appropriate error, no crash

Observed -

- Appropriate error message.
- No application crash.
- GUI remains responsive.



3.4.  Bidirectional communication (RX and TX)	 // Both directions handled

1. Start GTKTerm connected to /dev/pts/3 as normal
2. In the simulated device terminal, stop the temperature transmission loop and run: cat /dev/pts/4
3. Type STATUS into the GTKTerm window is this message will go from terminal and then to the cat terminal

Observed - sucessful message transmission


For all tests, Build and run commands used:

meson compile -C build
./build/src/gtkterm --port /dev/pts/3 --speed 9600


// Physical hardware tests remain outstanding - To do
