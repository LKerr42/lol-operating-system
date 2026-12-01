#ifndef PS2_H
#define PS2_h

// -- ports --

#define PS2_DATA_PORT    0x60
#define PS2_STATUS_PORT  0x64
#define PS2_CMD_PORT     0x64

// -- status --

#define PS2_STATUS_OUTPUT_FULL 0x01
#define PS2_STATUS_INPUT_FULL  0x02

// -- commands --

#define PS2_CMD_DISABLE_PORT1   0xAD
#define PS2_CMD_DISABLE_PORT2   0xA7
#define PS2_CMD_ENABLE_PORT1    0xAE
#define PS2_CMD_READ_CONFIG     0x20
#define PS2_CMD_WRITE_CONFIG    0x60
#define PS2_CMD_SELF_TEST       0xAA
#define PS2_CMD_TEST_PORT1      0xAB

int init_PS2();

#endif