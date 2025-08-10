set(LLVM_TARGET_DEFINITIONS ConvertEmbeddedToLLVM.td)
mlir_tablegen(ConvertEmbeddedToLLVM.h.inc -gen-pass-decls -name ConvertEmbeddedToLLVM)
add_public_tablegen_target(MLIRConvertEmbeddedToLLVMIncGen)

add_mlir_conversion_library(MLIREmbeddedToLLVMConversion
  ConvertEmbeddedToLLVM.cpp

  DEPENDS
  MLIRConvertEmbeddedToLLVMIncGen

  LINK_LIBS PUBLIC
  MLIREmbeddedDialect
  MLIRLLVMCommonConversion
  MLIRLLVMDialect
  MLIRStandardToLLVM
  MLIRTransforms
  )
