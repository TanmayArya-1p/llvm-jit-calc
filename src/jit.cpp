#pragma once

#include <llvm/IR/Argument.h>
#include <llvm/IR/BasicBlock.h>
#include <llvm/IR/DerivedTypes.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Type.h>
#include <array>
#include <bits/stdc++.h>
#include "instructions.cpp"
#include "errors.cpp"


namespace jit {

void AddFunctionToIR(llvm::LLVMContext& ctx,llvm::Module *module, const instructions::InstructionType& op) {
	auto int_64t_llvm = llvm::Type::getInt64Ty(ctx);
	std::string func_name = instructions::getInstructionName(op);
	std::array<llvm::Type*, 2> args_list = {int_64t_llvm, int_64t_llvm};

	llvm::IRBuilder<> ir_builder(ctx);

	llvm::FunctionType* func_type = llvm::FunctionType::get(int_64t_llvm,args_list,false);
	llvm::Function* func = llvm::Function::Create(func_type,llvm::Function::ExternalLinkage,instructions::getInstructionName(op),module);


	llvm::BasicBlock* entry_bb = llvm::BasicBlock::Create(ctx, "entry", func);

	ir_builder.SetInsertPoint(entry_bb);



	auto args = func->args().begin();
	llvm::Argument* arg1 = args++;
	llvm::Argument* arg2 = args;
	llvm::Value* result;

	if(op == instructions::InstructionType::Add) {
		result = ir_builder.CreateAdd(arg1,arg2);
	} else if(op == instructions::InstructionType::Sub) {
		result = ir_builder.CreateSub(arg1,arg2);
	} else if(op == instructions::InstructionType::Mul) {
		result = ir_builder.CreateMul(arg1,arg2);
	} else if(op == instructions::InstructionType::Xor) {
		result = ir_builder.CreateXor(arg1,arg2);
	} else {
		errors::fatal_error("Unsupported instruction type");
	}
	ir_builder.CreateRet(result);
}

}
