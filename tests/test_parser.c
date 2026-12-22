#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include "ring_buffer.h"
#include "frame_parser.h"

int main(void) {
    uint8_t storage[64];
    ring_buffer_t rb;
    rb_init(&rb, storage, sizeof(storage));

    uint8_t cmd = 0x10U;
    uint8_t payload[] = {0x01U, 0x02U, 0x03U};
    uint8_t crc_input[] = {cmd, 3U, 0x01U, 0x02U, 0x03U};
    uint16_t crc = crc16_ccitt(crc_input, sizeof(crc_input));

    /* Noise bytes before a valid frame */
    assert(rb_push(&rb, 0x00U));
    assert(rb_push(&rb, 0xFFU));
    assert(rb_push(&rb, FRAME_SOF));
    assert(rb_push(&rb, cmd));
    assert(rb_push(&rb, 3U));
    for (uint8_t i = 0; i < 3U; i++) {
        assert(rb_push(&rb, payload[i]));
    }
    assert(rb_push(&rb, (uint8_t)(crc >> 8)));
    assert(rb_push(&rb, (uint8_t)(crc & 0xFFU)));

    frame_parser_t parser;
    parser_init(&parser);
    frame_t decoded;
    bool got_frame = false;
    uint8_t byte;

    while (rb_pop(&rb, &byte)) {
        if (parser_feed_byte(&parser, byte, &decoded)) {
            got_frame = true;
            break;
        }
    }

    assert(got_frame);
    assert(decoded.cmd == cmd);
    assert(decoded.len == 3U);
    assert(decoded.payload[0] == 0x01U && decoded.payload[2] == 0x03U);

    printf("All UART protocol parser checks passed.\n");
    return 0;
}
