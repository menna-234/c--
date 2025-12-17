#include <iostream>
#include <iomanip>
#include <string>
#include <map>
#include <vector>
#include <sstream>
#include <algorithm>
using namespace std;
bool pass1Executed = false;
map<string, int> symbolTable;
map<string, string> opcodeTable = {
    {"LDA", "00"}, {"STA", "0C"}, {"ADD", "18"},
    {"COMP", "28"}, {"JLT", "38"}, {"TIX", "2C"},
    {"LDX", "04"}};
struct Instruction {
    int location;
    string label;
    string opcode;
    string operand;
    string objectCode;};
vector<Instruction> instructions;
string decToHex(int dec, int width = 4) {
    stringstream ss;
    ss << uppercase << std::hex << setw(width) << setfill('0') << dec;
    return ss.str();}
void initializeInstructions() {
    instructions = {
        {0, "", "Prog1", "START", ""},
        {0, "", "LDA", "ZERO", ""},
        {0, "", "STA", "INDEX", ""},
        {0, "Loop", "LDX", "INDEX", ""},
        {0, "", "LDA", "ZERO", ""},
        {0, "", "STA", "ALPHA,x", ""},
        {0, "", "LDA", "INDEX", ""},
        {0, "", "ADD", "THREE", ""},
        {0, "", "STA", "INDEX1", ""},
        {0, "", "COMP", "K300", ""},
        {0, "", "TIX", "TWENTY", ""},
        {0, "", "JLT", "Loop", ""},
        {0, "INDEX", "RESW", "1", ""},
        {0, "ALPHA", "RESW", "100", ""},
        {0, "ZERO", "WORD", "0", ""},
        {0, "K300", "WORD", "300", ""},
        {0, "THREE", "WORD", "3", ""},
        {0, "TWENTY", "WORD", "20", ""},
        {0, "", "END", "", ""}};}
void passOne() {
    pass1Executed = true;
    int locctr = 0x0000;
    symbolTable.clear();
    cout << ">>> Pass 1 Executed Successfully! <<<" << endl;
    for (auto& inst : instructions) {
        if (inst.opcode == "START") {
            inst.location = locctr;
            continue;}
        if (inst.opcode == "END") {
            inst.location = locctr;
            break;}
        inst.location = locctr;
        if (!inst.label.empty()) {
            symbolTable[inst.label] = locctr;}
        if (opcodeTable.find(inst.opcode) != opcodeTable.end()) {
            locctr += 3;
        } else if (inst.opcode == "WORD") {
            locctr += 3;
        } else if (inst.opcode == "RESW") {
            locctr += 3 * stoi(inst.operand);
        } else if (inst.opcode == "RESB") {
            locctr += stoi(inst.operand);
        } else if (inst.opcode == "BYTE") {
            locctr += 1;}}}
void passTwo() {
    if (!pass1Executed) {
        cout << "!!! ERROR: Pass 1 must be executed before Pass 2 !!!" << endl;
        cout << "!!! Cannot generate object code without locations !!!" << endl;
        return;}
    cout << "\n>>> Pass 2 Executed Successfully! <<<\n" << endl;
    for (auto& inst : instructions) {
        if (inst.opcode == "START" || inst.opcode == "END" ||
            inst.opcode == "RESW" || inst.opcode == "RESB") {
            inst.objectCode = "";
            continue;}
        if (opcodeTable.find(inst.opcode) != opcodeTable.end()) {
            string opcode = opcodeTable[inst.opcode];
            string operand = inst.operand;
            string address = "0000";
            bool indexed = false;
            if (operand.find(",x") != string::npos) {
                indexed = true;
                operand = operand.substr(0, operand.find(","));}
            if (symbolTable.find(operand) != symbolTable.end()) {
                int addr = symbolTable[operand];
                if (indexed) {
                    addr += 0x8000; }
                address = decToHex(addr, 4);}
            inst.objectCode = opcode + address;}
        else if (inst.opcode == "WORD") {
            int value = stoi(inst.operand);
            inst.objectCode = decToHex(value, 6);}}}
void printCompleteTable() {
    cout << "================================================================" << endl;
    cout << "                    COMPLETE ASSEMBLY TABLE" << endl;
    cout << "================================================================" << endl;
    if (pass1Executed) {
        cout << "+------+-------+---------+-----------+------------+" << endl;
        cout << "| Loc  | Label | Opcode  |  Operand  | ObjectCode |" << endl;
        cout << "+------+-------+---------+-----------+------------+" << endl;
    } else {
        cout << "+-------+---------+-----------+------------+" << endl;
        cout << "| Label | Opcode  |  Operand  | ObjectCode |" << endl;
        cout << "+-------+---------+-----------+------------+" << endl;}
    for (const auto& inst : instructions) {
        if (inst.opcode == "START") {
            if (pass1Executed) {
                cout << "| " << setw(4) << decToHex(inst.location, 4)
                     << " | " << setw(5) << inst.label
                     << " | " << setw(7) << inst.opcode
                     << " | " << setw(9) << inst.operand
                     << " | " << setw(10) << "-" << " |" << endl;}
                      else {
                cout << "| " << setw(5) << inst.label
                     << " | " << setw(7) << inst.opcode
                     << " | " << setw(9) << inst.operand
                     << " | " << setw(10) << "-" << " |" << endl;}
            continue;}
        if (pass1Executed) {
            cout << "| " << setw(4) << decToHex(inst.location, 4)
                 << " | " << left << setw(5) << inst.label
                 << " | " << setw(7) << inst.opcode
                 << " | " << setw(9) << inst.operand
                 << " | " << right << setw(10) << inst.objectCode << " |" << endl;}
                  else {
            cout << "| " << left << setw(5) << inst.label
                 << " | " << setw(7) << inst.opcode
                 << " | " << setw(9) << inst.operand
                 << " | " << right << setw(10) << "-" << " |" << endl;}}
    if (pass1Executed) {
        cout << "+------+-------+---------+-----------+------------+" << endl;}
        else {
        cout << "+-------+---------+-----------+------------+" << endl;}
    if (!pass1Executed) {
        cout << "\n*** WARNING: Pass 1 not executed - No locations or object code generated ***\n" << endl;}}
void generateObjectProgram() {
    if (!pass1Executed) {
        cout << "\n========================================" << endl;
        cout << "          OBJECT PROGRAM" << endl;
        cout << "========================================\n" << endl;
        cout << "!!! ERROR: Cannot generate object program !!!" << endl;
        cout << "!!! Pass 1 must be executed first !!!\n" << endl;
        return;}
    cout << "\n========================================" << endl;
    cout << "          OBJECT PROGRAM" << endl;
    cout << "========================================\n" << endl;
    string progName = "PROG1";
    int startAddr = 0x0000;
    int progLength = instructions[instructions.size()-1].location;
    cout << "H^" << left << setw(6) << progName
         << "^" << decToHex(startAddr, 6)
         << "^" << decToHex(progLength, 6) << endl;
    cout << "T^000000^21^";
    for (int i = 1; i <= 10; i++) {
        if (!instructions[i].objectCode.empty()) {
            cout << instructions[i].objectCode;
            if (i < 10) cout << "^";}}
    cout << endl;
    cout << "T^00001E^03^" << instructions[11].objectCode << endl;
    cout << "T^000150^0C^";
    for (int i = 14; i <= 17; i++) {
        if (!instructions[i].objectCode.empty()) {
            cout << instructions[i].objectCode;
            if (i < 17) cout << "^";}}
    cout << endl;
    cout << "E^" << decToHex(startAddr, 6) << endl;}
int main() {
    cout << "\n════════════════════════════════════════" << endl;
    cout << "           SIC ASSEMBLER " << endl;
    cout << "\n════════════════════════════════════════" << endl;
    initializeInstructions();
    passOne();
    passTwo();
    printCompleteTable();
    generateObjectProgram();
    return 0;}