#ifndef FRAME_PARSER_H
#define FRAME_PARSER_H

#include <stdint.h>
#include <stdbool.h>

#define FRAME_SOF          0xAAU
#define FRAME_MAX_PAYLOAD  32U

typedef struct {
    uint8_t cmd;
    uint8_t len;
    uint8_t payload[FRAME_MAX_PAYLOAD];
} frame_t;

typedef enum {
    PARSER_WAIT_SOF = 0,
    PARSER_READ_CMD,
    PARSER_READ_LEN,
    PARSER_READ_PAYLOAD,
    PARSER_READ_CRC_H,
    PARSER_READ_CRC_L
} parser_state_t;

typedef struct {
    parser_state_t state;
    uint8_t payload_idx;
    uint16_t rx_crc;
    frame_t current;
} frame_parser_t;

void parser_init(frame_parser_t *p);
bool parser_feed_byte(frame_parser_t *p, uint8_t byte, frame_t *out_frame);
uint16_t crc16_ccitt(const uint8_t *data, uint8_t len);

#endif
