/*
 * open_dsm.h — Clean-room Saab 9-3 (9440) C99 protocol reference header (openDSM)
 * Mapped out at 3 AM so these cars stay on the road. Every donation helps! 😂
 * Tip jar: https://www.paypal.com/donate/?business=KK8LANY5RT7ZC&no_recurring=0&item_name=to+support+more+3AM+projects&currency_code=USD
 * SPDX-License-Identifier: MIT
 */

#ifndef OPEN_DSM_H
#define OPEN_DSM_H

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DSM_DIAG_RX_ID         0x244u
#define DSM_DIAG_TX_ID         0x644u
#define DSM_UUDT_TX_ID         0x544u
#define DSM_DIAG_ADDR          0xB0u

#define PSM_DIAG_RX_ID         0x25Au
#define PSM_DIAG_TX_ID         0x65Au
#define PSM_UUDT_TX_ID         0x55Au

#define DSM_IBUS_MEMORY_ID     0x480u
#define DSM_LOADER_BASE_ADDR   0x000A00u
#define DSM_LOADER_SIZE_BYTES  889u
#define DSM_APP_R0_BASE_ADDR   0x000E00u
#define DSM_APP_R1_BASE_ADDR   0x00E580u
#define DSM_12802128_CHUNK     128u
#define DSM_12765984_CHUNK     248u

static inline void dsm_build_rd34_be16(uint8_t can_sf[8], uint16_t size_bytes) {
    memset(can_sf, 0, 8u);
    can_sf[0] = 0x04u;
    can_sf[1] = 0x34u;
    can_sf[2] = 0x00u;
    can_sf[3] = (uint8_t)(size_bytes >> 8);
    can_sf[4] = (uint8_t)(size_bytes & 0xFFu);
}

static inline void seat_build_ae_cmd(uint8_t can_sf[8], uint8_t cpid, uint8_t ctrl_byte) {
    memset(can_sf, 0, 8u);
    can_sf[0] = 0x03u;
    can_sf[1] = 0xAEu;
    can_sf[2] = cpid;
    can_sf[3] = ctrl_byte;
}

#ifdef __cplusplus
}
#endif

#endif /* OPEN_DSM_H */
