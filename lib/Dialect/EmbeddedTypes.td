//===- EmbeddedTypes.td - Embedded dialect types ------------*- tablegen -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef MLIR_DIALECT_EMBEDDED_TYPES_TD
#define MLIR_DIALECT_EMBEDDED_TYPES_TD

include "mlir/IR/TypeBase.td"
include "mlir/IR/Dialect.td"

// 定义嵌入式方言
def Embedded_Dialect : Dialect {
  let name = "emb";
  let cppNamespace = "::mlir::emb";
  let description = "Dialect for embedded systems with bit field support";
  
  // 方言的文档描述
  let summary = "Dialect for embedded systems programming";
}

// 无符号位类型的基类
class Embedded_UnsignedBitType<string name, int minBits, int maxBits> : TypeDef<Embedded_Dialect, name> {
  let description = "An unsigned integer type with specific bit width";
  let mnemonic = "u";
  let parameters = (ins "unsigned":$bitWidth);
  
  let extraClassDeclaration = [{
    unsigned getBitWidth() const { return getImpl()->bitWidth; }
    
    // 验证位宽是否有效
    static bool isValidBitWidth(unsigned bitWidth) {
      return bitWidth >= ]#minBits[#" && bitWidth <= "]#maxBits[#";
    }
  }];
  
  let genVerifyDecl = 1;
  let hasCustomAssemblyFormat = 1;
}

// 定义u1到u32类型
def Embedded_UnsignedBit : Embedded_UnsignedBitType<"UnsignedBit", 1, 32>;

// 基本操作定义
def Embedded_LoadOp : Op<Embedded_Dialect, "load", [Pure]> {
  let arguments = (ins AnyTypeOf<[Embedded_UnsignedBit]>);
  let results = (outs AnyTypeOf<[Embedded_UnsignedBit]>);
  let assemblyFormat = "$operand attr-dict `:` type($result)";
}

def Embedded_StoreOp : Op<Embedded_Dialect, "store", [Pure]> {
  let arguments = (ins AnyTypeOf<[Embedded_UnsignedBit]>:$value, 
                       AnyTypeOf<[Embedded_UnsignedBit]>:$target);
  let assemblyFormat = "$value `,` $target attr-dict";
}

#endif // MLIR_DIALECT_EMBEDDED_TYPES_TD
