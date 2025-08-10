#include "mlir/Dialect/EmbeddedDialect.h"
#include "mlir/Dialect/EmbeddedTypes.h"
#include "mlir/IR/DialectImplementation.h"
#include "llvm/ADT/TypeSwitch.h"

using namespace mlir;
using namespace mlir::emb;

#include "mlir/Dialect/EmbeddedOpsDialect.cpp.inc"

void EmbeddedDialect::initialize() {
  addTypes<
#define GET_TYPEDEF_LIST
#include "mlir/Dialect/EmbeddedTypes.cpp.inc"
  >();
  addOperations<
#define GET_OP_LIST
#include "mlir/Dialect/EmbeddedOps.cpp.inc"
  >();
}

Type EmbeddedDialect::parseType(DialectAsmParser &parser) const {
  StringRef keyword;
  if (parser.parseKeyword(&keyword))
    return Type();

  // 解析无符号位类型: u1-u32
  if (keyword.startswith("u")) {
    StringRef bitWidthStr = keyword.substr(1);
    unsigned bitWidth;
    if (bitWidthStr.getAsInteger(10, bitWidth) || 
        !UnsignedBitType::isValidBitWidth(bitWidth)) {
      parser.emitError(parser.getCurrentLocation(), 
                      "invalid bit width for unsigned type: ") << bitWidth;
      return Type();
    }
    return UnsignedBitType::get(getContext(), bitWidth);
  }

  parser.emitError(parser.getCurrentLocation(), "unknown embedded type: ") << keyword;
  return Type();
}

void EmbeddedDialect::printType(Type type, DialectAsmPrinter &printer) const {
  TypeSwitch<Type>(type)
    .Case<UnsignedBitType>([&](auto t) {
      printer << "u" << t.getBitWidth();
    })
    .Default([](Type) {
      llvm_unreachable("unhandled embedded type");
    });
}
