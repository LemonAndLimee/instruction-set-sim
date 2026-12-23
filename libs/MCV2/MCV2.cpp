#include <string>
#include <iostream>
#include <sstream>
#include <vector>
#include <stdio.h>

#include "ArchitectureAPI.h"
#include "Instructions.h"
#include "CPU.h"

using namespace Instructions;

// Currently loaded program
static Program assembledProgram;
static CPU cpu;

static ArchitectureInfo archInfo = {
    1,      // Version
    "MCV2"  // Name
};

// Library exports:

extern "C" ARCH_EXPORT
ArchitectureInfo* getArchitectureInfo(bool print)
{
    if (print)
    {
        std::cout << archInfo.name << " version " << archInfo.version << "\n";
        std::cout << "Minecraft CPU V2, built in 2026.\n";
        std::cout << "Specs:\n";
        std::cout << "  Instruction format: opcode[5:0] op1[3:0] op2[3:0] op2[3:0]\n";
        std::cout << "  Word len = 1 byte\n";
        std::cout << "  16 registers, 16-cell instr RAM, 256 bytes data RAM, 256 ports, 16-depth stack\n";
        std::cout << "Variables:\n";
        std::cout << "  pc            Program counter\n";
        std::cout << "  pc.next       Next PC value, to be written on the next clock pulse\n";
        std::cout << "  rx            Register number x, e.g. r0\n";
        std::cout << "  alu.zero      ALU zero flag\n";
        std::cout << "  alu.carry     ALU carry flag\n";
        std::cout << "  instr_ram[x]  Instruction RAM cell at addr x\n";
        std::cout << "  data_ram[x]   Data RAM cell at addr x\n";
        std::cout << "  stack[x]      Stack slot x\n";
        std::cout << "  port[x]       Port buffer at addr x\n";
    }
    return &archInfo;
}

extern "C" ARCH_EXPORT
bool loadProgram(const char* programStr)
{
    // Reset loaded program struct
    assembledProgram.instructions.clear();
    assembledProgram.lineAddresses.clear();

    if (programStr == nullptr)
    {
        std::cerr << "Passed nullptr program string to assemble function.\n";
        return false;
    }
    std::string line;
    std::istringstream stream(programStr);
    std::vector<std::string> lines;
    while (std::getline(stream, line))
    {
        lines.push_back(line);
    }

    if (!assembleProgram(lines, assembledProgram))
    {
        std::cerr << "Failed to assemble program.\n";
        return false;
    }

    return true;
}

extern "C" ARCH_EXPORT
void reset()
{
    cpu.resetState();
}