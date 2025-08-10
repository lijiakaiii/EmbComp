#include "mlir/Dialect/EmbeddedTypes.h"
#include "mlir/Dialect/EmbeddedDialect.h"
#include "mlir/IR/DialectImplementation.h"

using namespace mlir;
using namespace mlir::emb;

#define GET_TYPEDEF_CLASSES
#include "mlir/Dialect/EmbeddedTypes.cpp.inc"

// 验证位宽是否有效
bool UnsignedBitType::verify(function_ref<InFlightDiagnostic ()> emitError, unsigned bitWidth) {
  if (!isValidBitWidth(bitWidth)) {
    return emitError() << "bit width must be between 1 and 32, but got " << bitWidth;
  }
  return false;
}
