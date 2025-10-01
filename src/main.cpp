#include "jit.cpp"
#include "errors.cpp"
#include "instructions.cpp"

#include <llvm/ExecutionEngine/Orc/LLJIT.h>
#include <llvm/ExecutionEngine/Orc/Shared/ExecutorAddress.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/Support/TargetSelect.h>
#include <llvm/ExecutionEngine/Orc/LLJIT.h>



int main(int argc,char* argv[]) {
	if(argc<2) {
		errors::fatal_error("No code file specified");
	}

	llvm::LLVMContext ctx;
	auto module = std::make_unique<llvm::Module>("meow", ctx);
	llvm::InitializeNativeTarget();
	llvm::InitializeNativeTargetAsmPrinter();
	jit::AddFunctionToIR(ctx,module.get(),instructions::InstructionType::Add);
	jit::AddFunctionToIR(ctx,module.get(),instructions::InstructionType::Xor);
	jit::AddFunctionToIR(ctx,module.get(),instructions::InstructionType::Sub);
	jit::AddFunctionToIR(ctx,module.get(),instructions::InstructionType::Mul);

	auto jit_builder = llvm::orc::LLJITBuilder();
	auto jit = jit_builder.create();
	if (!jit) {
		std::cerr << "Failed to create JIT" << std::endl;
		return 1;
	}


	if (auto err = jit->get()->addIRModule(llvm::orc::ThreadSafeModule(std::move(module), std::make_unique<llvm::LLVMContext>()))) {
	    errors::fatal_error("Failed to add IR module for JIT compilation: " + llvm::toString(std::move(err)));
	}



	auto instructions = instructions::readInstructions(argv[1]);
	std::unordered_map<std::string, llvm::orc::ExecutorAddr> fn_symbols;

	for (const auto &instruction : instructions) {

	    if (fn_symbols.find(instructions::getInstructionName(instruction->op)) == fn_symbols.end()) {
	        fn_symbols[instructions::getInstructionName(instruction->op)] = instructions::GetExecutorAddr(*jit->get(), instructions::getInstructionName(instruction->op));
	    }
	    auto *fn = reinterpret_cast<int64_t (*)(int64_t, int64_t)>(fn_symbols[instructions::getInstructionName(instruction->op)].getValue());
	    int64_t value = fn(instruction->x, instruction->y);
	    std::cout << value << std::endl;
	}
}
