#include "frame_parser.h"
#include <string.h>

uint16_t crc16_ccitt(const uint8_t *data, uint8_t len) {
    uint16_t crc = 0xFFFFU;
    for (uint8_t i = 0; i < len; i++) {
        crc ^= (uint16_t)data[i] << 8;
        for (uint8_t b = 0; b < 8; b++) {
            if (crc & 0x8000U) {
                crc = (uint16_t)((crc << 1) ^ 0x1021U);
            } else {
                crc = (uint16_t)(crc << 1);
            }
        }
    }
    return crc;
}

void parser_init(frame_parser_t *p) {
    memset(p, 0, sizeof(*p));
    p->state = PARSER_WAIT_SOF;
}

bool parser_feed_byte(frame_parser_t *p, uint8_t byte, frame_t *out_frame) {
    switch (p->state) {
        case PARSER_WAIT_SOF:
            if (byte == FRAME_SOF) {
                p->state = PARSER_READ_CMD;
            }
            break;

        case PARSER_READ_CMD:
            p->current.cmd = byte;
            p->state = PARSER_READ_LEN;
            break;

        case PARSER_READ_LEN:
            if (byte > FRAME_MAX_PAYLOAD) {
                p->state = PARSER_WAIT_SOF;
            } else {
                p->current.len = byte;
                p->payload_idx = 0;
                p->state = (byte == 0U) ? PARSER_READ_CRC_H : PARSER_READ_PAYLOAD;
            }
            break;

        case PARSER_READ_PAYLOAD:
            p->current.payload[p->payload_idx++] = byte;
            if (p->payload_idx >= p->current.len) {
                p->state = PARSER_READ_CRC_H;
            }
            break;

        case PARSER_READ_CRC_H:
            p->rx_crc = (uint16_t)byte << 8;
            p->state = PARSER_READ_CRC_L;
            break;

        case PARSER_READ_CRC_L: {
            p->rx_crc |= (uint16_t)byte;
            uint8_t buf[2 + FRAME_MAX_PAYLOAD];
            buf[0] = p->current.cmd;
            buf[1] = p->current.len;
            if (p->current.len > 0U) {
                memcpy(&buf[2], p->current.payload, p->current.len);
            }
            uint16_t calc_crc = crc16_ccitt(buf, (uint8_t)(2U + p->current.len));
            p->state = PARSER_WAIT_SOF;
            if (calc_crc == p->rx_crc && out_frame != NULL) {
                *out_frame = p->current;
                return true;
            }
            break;
        }

        default:
            p->state = PARSER_WAIT_SOF;
            break;
    }
    return false;
}
