/*
 * GTKTerm serial communications regression tests
 *
 * Changes under test:
 * 1. Device monitoring: a failed udev lookup must not invalidate an
 *    already-open serial port. Linux pseudo-terminals may not be
 *    registered with udev.
 * 2. Modem control: lis_sig() must tolerate ENOTTY as well as EINVAL
 *    when a serial interface does not support modem control signals.
 * 3. Linux baud configuration: correct the inverted BOTHER validation
 *    condition so successful custom baud configuration is not rejected.
 *
 * Purpose:
 * Verify that virtual serial interfaces can be used without losing
 * support for standard and non-standard baud rates, and guard against
 * regressions in existing serial communications functionality.
 *
 * Current automated coverage: production baud configuration function.
 * Outstanding integration coverage: udev startup, lis_sig(), GTKTerm
 * RX/TX, disconnect/reconnect, suspend/resume and physical serial ports.
 * PTYs cannot validate electrical baud timing or modem control lines.
 */

#include <glib.h>   // g_test_add_data_func() belongs to GLib's unit testing framework (GTest).
#include <pty.h>    // openpty() belongs to the Unix utility library (libutil).
#include <unistd.h>
#include <termios.h>
#include "config.h"
#include "serial.h"

static void test_baud(gconstpointer data) // gconstpointer is a GLib type equivalent to typedef const void *gconstpointer;. GPOINTER_TO_UINT() recovers that value without dereferencing the pointer.
{
    const unsigned int requested = GPOINTER_TO_UINT(data); // decode the pointer to get the actual value
    int master_fd = -1;
    int slave_fd = -1;
    unsigned int actual;

    g_assert_cmpint(openpty(&master_fd, &slave_fd, NULL, NULL, NULL), ==, 0); // creating a pseudo-terminal pair with openpty and checking that its creation was successful

    /* Exercise the production implementation in src/baud.c. */
    actual = set_port_baudrate(requested, slave_fd);

    close(slave_fd);  // teardown
    close(master_fd);

    g_assert_cmpuint(actual, ==, requested);
}

static void test_baud_custom(void)
{
#if defined(HAVE_LINUX_TERMIOS_H) && !defined(HAVE_CFSETOBAUD)
    test_baud(GUINT_TO_POINTER(123456));      // use glib macro and save on declaring and defining the integer, and derefing the ptr
#else
    g_test_skip("Linux termios2 implementation is not selected");
#endif
}

static void test_baud_invalid_fd(void)
{
    g_assert_cmpuint(set_port_baudrate(9600, -1), ==, 0);
}

int main(int argc, char **argv)
{
    g_test_init(&argc, &argv, NULL);

    g_test_add_data_func("/baud/9600", GUINT_TO_POINTER(9600), test_baud);    // register the test
    g_test_add_data_func("/baud/115200", GUINT_TO_POINTER(115200), test_baud);
    g_test_add_func("/baud/custom", test_baud_custom);
    g_test_add_func("/baud/invalid-fd", test_baud_invalid_fd);

    return g_test_run();
}

/*
ID	 // Test // scenario // 	Expected behaviour // 	Priority
T01	 // Valid virtual serial port at startup	 // Opens and remains open // 	High
T02 // 	Non-existent virtual serial port	 // Reports connection failure	 // High
T03	 // Valid physical USB serial port at startup	 // Opens normally	 // High
T04	 // Non-existent physical serial port	 // Reports connection failure // 	High
T05	 // Unplug physical USB serial device	 // Detects disconnection	 // High
T06	 // Reconnect USB device with autoreconnect enabled	 // Automatically reconnects // 	High
T07	 // Reconnect USB device with autoreconnect disabled	 // Remains disconnected	 // High
T08	 // Terminate socat during communications	 // Handles lost connection gracefully	 // High
T09 // 	Manually close and reopen virtual port	 // Reconnects successfully	 // edium
T10	 // Switch between physical and virtual ports // Both operate correctly	 // Medium
T11	 // Suspend and resume with physical port	 // Existing behaviour preserved	 // Medium
T12	 // Suspend and resume with virtual port // 	Connection recovers appropriately	 // Medium
T13	 // Port exists but permission is denied	 // Reports appropriate error	 // Medium
T14	 // Port locked by another application // 	Reports appropriate error	 // Medium
*/
