#include <iostream>

#include "CPU.h"

void CPU::resetState()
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
    currentStackLen = 0;
}

/**
 * \brief  Loads block of instructions into compact form in the instruction RAM.
 */
void CPU::loadInstrBlock(std::vector<InstructionPtr>& instructions, uint8_t blockIndex)
{
    std::cout << "Loading block " << int(blockIndex) << " into RAM...\n";
    uint16_t blockStartIndex = blockIndex * INSTR_RAM_LEN;
    for (size_t index = 0; index < INSTR_RAM_LEN; index++)
    {
        size_t globalIndex = index + blockStartIndex;
        // If the block is only partially filled, pad the rest with halt instructions
        if (globalIndex > instructions.size()-1)
        {
            instrRam[index] = 0;
            continue;
        }
        InstructionPtr instr = instructions[blockStartIndex + index];
        uint32_t compactInstr = instructionToCompact(instr);
        instrRam[index] = compactInstr;
    }
}

// Use generic function signature for all instructions, so they can be accessed via a table
// Each instruction is responsible for modifying any registers/memories etc., and updating
// the next PC (do not change the current PC as this will be done via the step function).
typedef void (*instrFn)(uint8_t, uint8_t, uint8_t, CPU&);

static void ADD(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void ADDI(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void SUB(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void AND(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void OR(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void NAND(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void NOR(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void XOR(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void NOT(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void RS(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void LS(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void CMP(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void LD(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void LDI(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void STR(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void BRU(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void BRE(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void BRNE(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void BRGE(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void BRLT(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void CALL(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void RETN(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void PTW(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);
static void PTR(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu);

static const std::unordered_map<std::string, instrFn> opcodeFunctions = {
    {"ADD",  ADD},
    {"ADDI", ADDI},
    {"SUB",  SUB},
    {"AND",  AND},
    {"OR",   OR},
    {"NAND", NAND},
    {"NOR",  NOR},
    {"XOR",  XOR},
    {"NOT",  NOT},
    {"RS",   RS},
    {"LS",   LS},
    {"CMP",  CMP},
    {"LD",   LD},
    {"LDI",  LDI},
    {"STR",  STR},
    {"BRU",  BRU},
    {"BRE",  BRE},
    {"BRNE", BRNE},
    {"BRGE", BRGE},
    {"BRLT", BRLT},
    {"CALL", CALL},
    {"RETN", RETN},
    {"PTW",  PTW},
    {"PTR",  PTR},
};

/**
 * \brief  Executes given instruction, modifying CPU state accordingly.
 */
void CPU::executeInstruction(InstructionPtr instruction)
{
    // Access function by opcode string as this allows the string->int mappings to change
    // without disrupting all references in code
    std::string opcodeString = instruction->getOpcodeString();

    if (!opcodeFunctions.contains(opcodeString))
    {
        std::cerr << "Cannot execute opcode " << opcodeString << ": no function mapping.\n";
        return;
    }
    instrFn instructionFn = opcodeFunctions.at(opcodeString);
    instructionFn(instruction->op1, instruction->op2, instruction->op3, *this);

    // R0 doesn't actually exist in hardware, and is always used to refer to immediate zero
    // Easiest way to enforce this it just to ensure it is set to zero at the end of each cycle
    registers[0] = 0;
}

static void ADD(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint8_t reg1 = cpu.registers[op2];
    uint8_t reg2 = cpu.registers[op3];
    uint8_t result = reg1 + reg2;
    cpu.registers[op1] = result;

    // Set flags
    cpu.zeroFlag = result == 0;
    // Carry is true if result overflows 8 bits
    cpu.carryFlag = (uint16_t)(reg1 + reg2) > 0xFF;

    cpu.nextProgramCounter = cpu.programCounter+1;
}

static void ADDI(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint8_t immediate = ((op2 & 0xF) << 4) | (op3 & 0xF);
    uint8_t result = (cpu.registers[op1] + immediate) & 0xFF;
    cpu.registers[op1] = result;

    // Set flags
    cpu.zeroFlag = result == 0;
    // Carry is true if result overflows 8 bits
    cpu.carryFlag = (uint16_t)(cpu.registers[op1] + immediate) > 0xFF;

    cpu.nextProgramCounter = cpu.programCounter+1;
}

static void SUB(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint8_t reg1 = cpu.registers[op2];
    uint8_t reg2 = cpu.registers[op3];
    uint8_t result = reg1 - reg2;
    cpu.registers[op1] = result;

    // Set flags
    cpu.zeroFlag = result == 0;
    // We know that the carry out is 1 if A >= B, else 0
    cpu.carryFlag = reg1 >= reg2;

    cpu.nextProgramCounter = cpu.programCounter+1;
}

static void AND(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint8_t reg1 = cpu.registers[op2];
    uint8_t reg2 = cpu.registers[op3];
    uint8_t result = reg1 & reg2;
    cpu.registers[op1] = result;

    // Set flags
    cpu.zeroFlag = result == 0;
    // Cout is disabled in control ROM
    cpu.carryFlag = 0;

    cpu.nextProgramCounter = cpu.programCounter+1;
}

static void OR(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint8_t reg1 = cpu.registers[op2];
    uint8_t reg2 = cpu.registers[op3];
    uint8_t result = reg1 | reg2;
    cpu.registers[op1] = result;

    // Set flags
    cpu.zeroFlag = result == 0;
    // Cout is disabled in control ROM
    cpu.carryFlag = 0;

    cpu.nextProgramCounter = cpu.programCounter+1;
}

static void NAND(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint8_t reg1 = cpu.registers[op2];
    uint8_t reg2 = cpu.registers[op3];
    uint8_t result = ~(reg1 & reg2);
    cpu.registers[op1] = result;

    // Set flags
    cpu.zeroFlag = result == 0;
    // Cout is disabled in control ROM
    cpu.carryFlag = 0;

    cpu.nextProgramCounter = cpu.programCounter+1;
}

static void NOR(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint8_t reg1 = cpu.registers[op2];
    uint8_t reg2 = cpu.registers[op3];
    uint8_t result = ~(reg1 | reg2);
    cpu.registers[op1] = result;

    // Set flags
    cpu.zeroFlag = result == 0;
    // Cout is disabled in control ROM
    cpu.carryFlag = 0;

    cpu.nextProgramCounter = cpu.programCounter+1;
}

static void XOR(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint8_t reg1 = cpu.registers[op2];
    uint8_t reg2 = cpu.registers[op3];
    uint8_t result = reg1 ^ reg2;
    cpu.registers[op1] = result;

    // Set flags
    cpu.zeroFlag = result == 0;
    // XOR does (invert A + B) with flood carry
    // This is NOT reg1 + reg2, where every carry in is set to 1
    // This means that the final cout will be dependent on the leftmost 2
    // bits being added:
    // 0 + 0 carry 1 = 1 carry 0
    // 1 + 0 carry 1, or 0 + 1 carry 1 = 0 carry 1
    // 1 + 1 carry 1 = 1 carry 1
    // Therefore, cout will be 0 if both bits are 0, else 1
    // OR them together to see if either is 1
    uint8_t leftmostBits = ((~reg1) & 0b10000000) | (reg2 & 0b10000000);
    cpu.carryFlag = leftmostBits > 0;

    cpu.nextProgramCounter = cpu.programCounter+1;
}

static void NOT(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    // Emulate fake instr by calling NOR Rd R1 R1
    NOR(op1, op2, op2, cpu);
}

static void RS(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint8_t reg1 = cpu.registers[op2];
    cpu.registers[op1] = reg1 >> 1;

    cpu.nextProgramCounter = cpu.programCounter+1;
}

static void LS(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint8_t reg1 = cpu.registers[op2];
    cpu.registers[op1] = reg1 << 1;

    cpu.nextProgramCounter = cpu.programCounter+1;
}

static void CMP(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    // Emulate fake instr by calling SUB R0 R1 R2
    SUB(0, op1, op2, cpu);
}

static void LD(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint8_t reg1 = cpu.registers[op2];
    uint8_t data = cpu.dataRam[reg1];
    cpu.registers[op1] = data;

    cpu.nextProgramCounter = cpu.programCounter+1;
}

static void LDI(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint8_t immediate = ((op2 & 0xF) << 4) | (op3 & 0xF);
    cpu.registers[op1] = immediate;

    cpu.nextProgramCounter = cpu.programCounter+1;
}

static void STR(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint8_t reg1 = cpu.registers[op2];
    uint8_t data = cpu.registers[op1];
    cpu.dataRam[reg1] = data;

    cpu.nextProgramCounter = cpu.programCounter+1;
}

static void BRU(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint16_t addr = ((op1 & 0xF) << 8) | ((op2 & 0xF) << 4) | (op3 & 0xF);
    cpu.nextProgramCounter = addr;
}

static void BRE(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint16_t addr = ((op1 & 0xF) << 8) | ((op2 & 0xF) << 4) | (op3 & 0xF);
    if (cpu.zeroFlag == 1) cpu.nextProgramCounter = addr;
    else cpu.nextProgramCounter = cpu.programCounter+1;
}

static void BRNE(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint16_t addr = ((op1 & 0xF) << 8) | ((op2 & 0xF) << 4) | (op3 & 0xF);
    if (cpu.zeroFlag == 0) cpu.nextProgramCounter = addr;
    else cpu.nextProgramCounter = cpu.programCounter+1;
}

static void BRGE(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint16_t addr = ((op1 & 0xF) << 8) | ((op2 & 0xF) << 4) | (op3 & 0xF);
    if (cpu.carryFlag == 1) cpu.nextProgramCounter = addr;
    else cpu.nextProgramCounter = cpu.programCounter+1;
}

static void BRLT(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint16_t addr = ((op1 & 0xF) << 8) | ((op2 & 0xF) << 4) | (op3 & 0xF);
    if (cpu.carryFlag == 0) cpu.nextProgramCounter = addr;
    else cpu.nextProgramCounter = cpu.programCounter+1;
}

static void CALL(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    // Push next sequential instr to stack
    if (cpu.currentStackLen >= STACK_DEPTH)
    {
        throw std::runtime_error("Cannot push to stack: overflow.");
        cpu.stack[cpu.currentStackLen] = cpu.programCounter+1;
        cpu.currentStackLen++;
    }
    cpu.stack[cpu.currentStackLen] = cpu.programCounter+1;
    cpu.currentStackLen++;

    // Branch to call location
    uint16_t addr = ((op1 & 0xF) << 8) | ((op2 & 0xF) << 4) | (op3 & 0xF);
    cpu.nextProgramCounter = addr;
}

static void RETN(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    // Pop from stack
    if (cpu.currentStackLen <= 0)
    {
        throw std::runtime_error("Stack has no items to pop.\n");
    }
    uint16_t poppedAddr = cpu.stack[cpu.currentStackLen-1];
    cpu.currentStackLen--;

    cpu.nextProgramCounter = poppedAddr;
}

static void PTW(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint8_t reg1 = cpu.registers[op2];
    uint8_t data = cpu.registers[op1];
    cpu.ports[reg1] = data;

    cpu.nextProgramCounter = cpu.programCounter+1;
}

static void PTR(uint8_t op1, uint8_t op2, uint8_t op3, CPU& cpu)
{
    uint8_t reg1 = cpu.registers[op2];
    uint8_t data = cpu.ports[reg1];
    cpu.registers[op1] = data;

    cpu.nextProgramCounter = cpu.programCounter+1;
}