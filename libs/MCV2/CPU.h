#include <stdint.h>
#include <memory>

#pragma once

// 16 registers, although reg 0 is not used, and is instead used as a 0 register
// Keep 16 here to preserve indexes
#define NUM_REGS 16
// Number of cells in instruction RAM
#define INSTR_RAM_LEN 16
// 8-bit registers used to address = 1^8 slots = 256
#define DATA_RAM_LEN 256
#define PORTS_LEN 256
// Number of slots in stack
#define STACK_DEPTH 16

// Wrapper around CPU state, with registers, flags and memories
struct CPU
{
    // 12-bit instruction addresses
    // Don't need to store a CIR as we can derive the current instr from the
    // program counter.
    uint16_t programCounter;
    // The next program counter is calculated during an instruction, but not
    // "released" until the next clock cycle. So store it here to preserve state
    // between instruction steps.
    uint16_t nextProgramCounter;

    // ALU output flags - each is 1 bit
    uint8_t zeroFlag;
    uint8_t carryFlag;

    uint8_t registers[NUM_REGS];
    // Store instruction memory in compact bit form as in the actual CPU, but
    // convert to/from instruction structs when dealing with them.
    // Instructions = 18-bit
    uint32_t instrRam[INSTR_RAM_LEN];
    uint8_t dataRam[DATA_RAM_LEN];
    uint8_t ports[PORTS_LEN];

    // 12-bit instruction addresses
    uint16_t stack[STACK_DEPTH];

    void resetState()
    {
        programCounter = 0;
        nextProgramCounter = 0;
        zeroFlag = 0;
        carryFlag = 0;
        memset(registers, 0, NUM_REGS);
        memset(instrRam, 0, INSTR_RAM_LEN);
        memset(dataRam, 0, DATA_RAM_LEN);
        memset(ports, 0, PORTS_LEN);
        memset(stack, 0, STACK_DEPTH);
    }
};