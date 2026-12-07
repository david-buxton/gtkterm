#ifndef DIAGNOSTICS_H_
#define DIAGNOSTICS_H_

#include <stdint.h>
#include <stddef.h>

void diagnostics_record_rx(size_t bytes);
void diagnostics_record_tx(size_t bytes);

uint64_t diagnostics_get_rx_bytes(void);
uint64_t diagnostics_get_tx_bytes(void);

void diagnostics_reset(void);

#endif
