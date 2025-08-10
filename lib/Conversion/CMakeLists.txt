set(LLVM_TARGET_DEFINITIONS ConvertEmbeddedToLLVM.td)
# 生成转换Pass的TableGen文件，使用唯一目标名称
mlir_tablegen(ConvertEmbeddedToLLVM.h.inc -gen-pass-decls -name ConvertEmbeddedToLLVM)
add_public_tablegen_target(MLIREmbeddedToLLVMConversionIncGen)

# 添加转换库，包含该目录下所有源文件
add_mlir_conversion_library(MLIREmbeddedToLLVMConversion
  ConvertEmbeddedToLLVM.cpp

  DEPENDS
  MLIREmbeddedToLLVMConversionIncGen

  LINK_LIBS PUBLIC
  MLIREmbeddedDialect
  MLIRLLVMCommonConversion
  MLIRLLVMDialect
  MLIRTransforms
  )
