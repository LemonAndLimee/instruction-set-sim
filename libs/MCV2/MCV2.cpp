#include <string>
#include <iostream>
#include <sstream>
#include <vector>
#include <stdio.h>

#include "ArchitectureAPI.h"
#include "Instructions.h"
#include "CPU.h"
#include "Utility.h"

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
    // Load first block of instructions into RAM ready for execution
    cpu.loadInstrBlock(assembledProgram.instructions, 0);
}

extern "C" ARCH_EXPORT
bool getVarInfo(const char* variable, VariableInfo* info)
{
    if (variable == nullptr || info == nullptr)
    {
        std::cerr << "Passed nullptr to get var info function.\n";
        return false;
    }
    std::string varString = std::string(variable);
    if (varString.size() == 0)
    {
        std::cerr << "Received empty variable string.\n";
        return false;
    }

    if (varString == "pc")
    {
        info->pointer = (void*)(&cpu.programCounter);
        info->bitLen = 16; // 12-bit instr addr = uint16_t
    }
    else if (varString == "pc.next")
    {
        info->pointer = (void*)(&cpu.nextProgramCounter);
        info->bitLen = 16; // 12-bit instr addr = uint16_t
    }
    else if (varString[0] == 'r')
    {
        std::string numStr = varString.substr(1);
        int regNum;
        if (!getIntFromString(numStr, 4, &regNum)) return false;
        info->pointer = (void*)(&cpu.registers[regNum]);
        info->bitLen = 8; // 8-bit register value
    }
    else if (varString == "alu.zero")
    {
        info->pointer = (void*)(&cpu.zeroFlag);
        info->bitLen = 8; // 1-bit flag = uint8_t
    }
    else if (varString == "alu.carry")
    {
        info->pointer = (void*)(&cpu.carryFlag);
        info->bitLen = 8; // 1-bit flag = uint8_t
    }
    else if (varString.starts_with("instr_ram"))
    {
        // Expect a string of [x]
        std::string accessStr = varString.substr(9);
        if (accessStr.size() < 3 || accessStr[0] != '[' || accessStr[accessStr.size()-1] != ']')
        {
            std::cerr << "Invalid syntax, must be addressed with [x]\n";
            return false;
        }
        std::string addrStr = accessStr.substr(1, accessStr.size()-2);
    
        // Expect 4-bit address
        int addr;
        if (!getIntFromString(addrStr, 4, &addr)) return false;
    
        info->pointer = (void*)(&cpu.instrRam[addr]);
        info->bitLen = 32; // 18-bit instruction = uint32_t
    }
    else if (varString.starts_with("data_ram"))
    {
        std::string accessStr = varString.substr(8);
        if (accessStr.size() < 3 || accessStr[0] != '[' || accessStr[accessStr.size()-1] != ']')
        {
            std::cerr << "Invalid syntax, must be addressed with [x]\n";
            return false;
        }
        std::string addrStr = accessStr.substr(1, accessStr.size()-2);
    
        // Expect 8-bit address
        int addr;
        if (!getIntFromString(addrStr, 8, &addr)) return false;
    
        info->pointer = (void*)(&cpu.dataRam[addr]);
        info->bitLen = 8; // 8-bit word
    }
    else if (varString.starts_with("port"))
    {
        std::string accessStr = varString.substr(4);
        if (accessStr.size() < 3 || accessStr[0] != '[' || accessStr[accessStr.size()-1] != ']')
        {
            std::cerr << "Invalid syntax, must be addressed with [x]\n";
            return false;
        }
        std::string addrStr = accessStr.substr(1, accessStr.size()-2);
    
        // Expect 8-bit address
        int addr;
        if (!getIntFromString(addrStr, 8, &addr)) return false;
    
        info->pointer = (void*)(&cpu.ports[addr]);
        info->bitLen = 8; // 8-bit word
    }
    else if (varString.starts_with("stack"))
    {
        std::string accessStr = varString.substr(5);
        if (accessStr.size() < 3 || accessStr[0] != '[' || accessStr[accessStr.size()-1] != ']')
        {
            std::cerr << "Invalid syntax, must be addressed with [x]\n";
            return false;
        }
        std::string addrStr = accessStr.substr(1, accessStr.size()-2);
    
        // Expect 4-bit address
        int addr;
        if (!getIntFromString(addrStr, 4, &addr)) return false;
    
        info->pointer = (void*)(&cpu.stack[addr]);
        info->bitLen = 16; // 12-bit instr addr = uint16_t
    }
    else
    {
        std::cerr << "Unknown variable '" << varString << "'\n";
        return false;
    }
    return true;
}

extern "C" ARCH_EXPORT
bool step()
{
    // Set PC = next PC
    // If next PC is in a new block, we need to "load" a block of instructions into RAM.
    uint8_t currentBlock = (cpu.programCounter & 0xFF0) >> 4;
    uint8_t nextBlock = (cpu.nextProgramCounter & 0xFF0) >> 4;
    if (nextBlock != currentBlock)
    {
        // Load to RAM
        cpu.loadInstrBlock(assembledProgram.instructions, nextBlock);
    }
    cpu.programCounter = cpu.nextProgramCounter;
    printf("PC = 0x%04x    %d\n", cpu.programCounter, cpu.programCounter);
    // Get current instruction and print
    uint32_t compactInstr = cpu.instrRam[cpu.programCounter & 0xF];
    InstructionPtr instruction = compactToInstruction(compactInstr);
    std::cout << "Current instr = " << instruction->getPrettyString();
    printf(
        "    (%d %d %d %d)    (0x%05x)\n",
        instruction->opcode, instruction->op1, instruction->op2, instruction->op3, compactInstr
    );

    // Decode opcode and call relevant instruction function
    // If opcode is HLT, return false
    if (instruction->opcode == 0) return false;

    try
    {
        cpu.executeInstruction(instruction);
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error executing instruction. Stopping...\n";
        return false;
    }

    return true;
}