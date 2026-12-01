#include <drivers/keyboard/ps2.h>
#include <arch/x86_64/io.h>

#include <stdint.h>

// -- polling helpers --

static uint8_t ps2_read_status() {
    return io_inb(PS2_STATUS_PORT);
}

static int ps2_wait_write() {
    uint32_t timeout = 100000;

    while (timeout--) {
        if ((io_inb(PS2_STATUS_PORT) & PS2_STATUS_INPUT_FULL) == 0) return 1;
    }
    return 0;
}

static int ps2_wait_read() {
    uint32_t timeout = 100000;

    while (timeout--) {
        if ((io_inb(PS2_STATUS_PORT) & PS2_STATUS_OUTPUT_FULL) != 0) return 1;
    }
    return 0;
}

static void ps2_write_command(uint8_t cmd) {
    if (ps2_wait_write()) { //wait for write to be empty
        io_outb(PS2_CMD_PORT, cmd);
    }
}

static void ps2_write_data(uint8_t data) {
    if (ps2_wait_write()) { //wait for write to be empty
        io_outb(PS2_DATA_PORT, data);
    }
}

static uint8_t ps2_read_data() {
    if (ps2_wait_read()) {
        return io_inb(PS2_DATA_PORT);
    }
    return 0;
}

// -- init --

int init_PS2() {
    //disable both ports temporarily
    ps2_write_command(PS2_CMD_DISABLE_PORT1);
    ps2_write_command(PS2_CMD_DISABLE_PORT2);

    //plush any pending outputs
    while (ps2_read_status() & PS2_STATUS_OUTPUT_FULL) {
        io_inb(PS2_DATA_PORT);
    }

    //disable IRQs and translation during setup
    ps2_write_command(PS2_CMD_READ_CONFIG);
    uint8_t config = ps2_read_data();
    config &= ~(1 << 0); // Disable IRQ1
    config &= ~(1 << 1); // Disable IRQ12
    config &= ~(1 << 6); // Disable translation (use raw Scancode Set 2)
    ps2_write_command(PS2_CMD_WRITE_CONFIG);
    ps2_write_data(config);

    ps2_write_command(PS2_CMD_SELF_TEST);

    if (ps2_read_data() != 0x55) {
        return 0;
    }

    //restore config
    ps2_write_command(PS2_CMD_WRITE_CONFIG);
    ps2_write_data(config);

    //test port 1
    ps2_write_command(PS2_CMD_TEST_PORT1);
    if (ps2_read_data() != 0x00) {
        return 0;
    }

    //enable port 1
    ps2_write_command(PS2_CMD_ENABLE_PORT1);

    //reset keyboard
    ps2_write_data(0xFF);
    if (ps2_read_data() != 0xFA) return 0; // ACK
    if (ps2_read_data() != 0xAA) return 0; // BAT

    // Enable keyboard scanning
    ps2_write_data(0xF4);

    if (ps2_read_data() != 0xFA) {
        return 0;
    }

    //enable IRQ1
    config |= (1 << 0);
    config &= ~(1 << 4); // Enable first PS/2 port clock
    config &= ~(1 << 6); // Enable translation
    ps2_write_command(PS2_CMD_WRITE_CONFIG);
    ps2_write_data(config);

    return 1;
}