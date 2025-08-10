//===- ConvertEmbeddedToLLVM.td - Conversion patterns ----*- tablegen -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef MLIR_CONVERSION_EMBEDDED_TO_LLVM_TD
#define MLIR_CONVERSION_EMBEDDED_TO_LLVM_TD

include "mlir/Conversion/Passes.td"
include "mlir/Dialect/LLVMIR/LLVMOps.td"
#include "../Dialect/EmbeddedTypes.td"

// 转换Pass定义
def ConvertEmbeddedToLLVM : Pass<"convert-embedded-to-llvm", "ModuleOp"> {
  let summary = "Convert the Embedded dialect to LLVM IR";
  let description = [{
    This pass converts operations from the Embedded dialect to the LLVM IR dialect,
    handling the bit field types by mapping them to appropriate LLVM integer types.
  }];
  let constructor = "mlir::emb::createConvertEmbeddedToLLVMPass()";
  let dependentDialects = ["LLVM::LLVMDialect"];
}

#endif // MLIR_CONVERSION_EMBEDDED_TO_LLVM_TD
