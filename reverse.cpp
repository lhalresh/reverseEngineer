#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sstream>
#include <cstdint>
#include <vector>

using namespace std;

struct Instruction {
    string inst;
    int code;         
    int functionCode; 
};

struct RegTable {
    string reg;
    int address;
};

// Lookup tables as requested in hints
const Instruction instrTable[5] = {
    {"add",  0,  32}, 
    {"sub",  0,  34}, 
    {"addi", 8,  -1}, 
    {"lw",   35, -1}, 
    {"sw",   43, -1}  
};

const RegTable registers[6] = {
    {"$0",   0},
    {"$t0",  8},
    {"$t1",  9},
    {"$t2", 10},
    {"$s0", 16},
    {"$s1", 17}
};

string getRegName(int regAddr) {
    for (int i = 0; i < 6; i++) {
        if (registers[i].address == regAddr) {
            return registers[i].reg;
        }
    }
    return "$" + to_string(regAddr); 
}

void decodeInstruction(uint32_t machineCode) {
    int opcode = (machineCode >> 26) & 0x3F;
    int rs     = (machineCode >> 21) & 0x1F;
    int rt     = (machineCode >> 16) & 0x1F;
    int rd     = (machineCode >> 11) & 0x1F;
    int funct  = machineCode & 0x3F;
    int16_t immediate = machineCode & 0xFFFF; 

    for (int i = 0; i < 5; ++i) {
        if (instrTable[i].code == opcode) {
            if (opcode == 0) { 
                if (instrTable[i].functionCode == funct) {
                    cout << instrTable[i].inst << " "
                         << getRegName(rd) << ", "
                         << getRegName(rs) << ", "
                         << getRegName(rt) << endl;
                    return;
                }
            } else { 
                if (instrTable[i].inst == "addi") {
                    cout << instrTable[i].inst << " "
                         << getRegName(rt) << ", "
                         << getRegName(rs) << ", "
                         << immediate << endl;
                } else if (instrTable[i].inst == "lw" || instrTable[i].inst == "sw") {
                    cout << instrTable[i].inst << " "
                         << getRegName(rt) << ", "
                         << immediate << "(" << getRegName(rs) << ")" << endl;
                }
                return;
            }
        }
    }
    cout << "Unknown Instruction: 0x" << hex << machineCode << dec << endl;
}

int main(int argc, char* argv[]) {
    string filename = (argc > 1) ? argv[1] : "test2.txt";
    ifstream infile(filename);

    if (!infile.is_open()) {
        cerr << "Error opening file: " << filename << endl;
        return 1;
    }

    string hexStr;
    while (infile >> hexStr) {
        if (hexStr.substr(0, 2) == "0x" || hexStr.substr(0, 2) == "0X") {
            hexStr = hexStr.substr(2);
        }
        uint32_t machineCode = stoul(hexStr, nullptr, 16);
        decodeInstruction(machineCode);
    }

    infile.close();
    return 0;
}