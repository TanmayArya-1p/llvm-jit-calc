#pragma once
#include <bits/stdc++.h>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <memory>
#include <llvm/ExecutionEngine/Orc/LLJIT.h>

#include "errors.cpp"


namespace instructions {

enum InstructionType {
	Add,Sub,Mul,Xor
};

std::string getInstructionName(const InstructionType& instype) {
	if(instype == InstructionType::Add) return "add";
	else if(instype == InstructionType::Sub) return "sub";
	else if(instype == InstructionType::Mul) return "mul";
	else if(instype == InstructionType::Xor) return "xor";
	else errors::fatal_error("Invalid instruction");
}

llvm::orc::ExecutorAddr GetExecutorAddr(llvm::orc::LLJIT &jit, const std::string &function_name) {
    auto sym = jit.lookup(function_name).get();
    if (!sym) {
        errors::fatal_error("Function not found in JIT: " + function_name);
    }
    return sym;
}


struct Instruction {
	InstructionType op;
	int64_t x;
	int64_t y;
	Instruction(const InstructionType& op, int64_t x, int64_t y) : op(op), x(x), y(y) {}
};


std::vector<std::unique_ptr<Instruction>> readInstructions(const std::string& filename) {
	std::vector<std::unique_ptr<Instruction>> instructions;
	std::ifstream file(filename);
	if(!file.is_open()) {
		errors::fatal_error("Failed to open file");
	}

	std::string opstring;
	int64_t x,y;

	while(file >> opstring >> x >> y) {
		InstructionType op;

		if(opstring == "add") op = InstructionType::Add;
		else if(opstring == "sub") op = InstructionType::Sub;
		else if(opstring == "mul") op = InstructionType::Mul;
		else if(opstring == "xor") op = InstructionType::Xor;
		else errors::fatal_error("Invalid instruction");
		instructions.push_back(std::make_unique<Instruction>(op, x, y));
	}
	return instructions;
}


}
