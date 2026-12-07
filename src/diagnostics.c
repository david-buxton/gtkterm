#include "diagnostics.h"

static uint64_t rx_bytes = 0; // 64-bit counters to accommodate long-running industrial monitoring applications
static uint64_t tx_bytes = 0;

// track sent bytes

void diagnostics_record_rx(size_t bytes)
{
    rx_bytes += bytes;
}

void diagnostics_record_tx(size_t bytes)
{
    tx_bytes += bytes;
}

// track recieved bytes

uint64_t diagnostics_get_rx_bytes(void)
{
    return rx_bytes;
}

uint64_t diagnostics_get_tx_bytes(void)
{
    return tx_bytes;
}

void diagnostics_reset(void)
{
    rx_bytes = 0;
    tx_bytes = 0;
}
