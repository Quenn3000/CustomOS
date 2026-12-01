#include <interrupt_handlers.hpp>
#include <interrupt_descriptor_table.hpp>
#include <ioport.hpp>
#include <types.hpp>
#include <utils.hpp>

// default handler
extern "C" __attribute__((interrupt)) void default_handler(uint64_t* entry) {
    Port8Bit master_port(PIC_MASTER_COMMAND_PORT);
    master_port.write(0x20); // reti
}