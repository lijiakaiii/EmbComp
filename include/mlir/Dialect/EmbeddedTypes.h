#ifndef MLIR_DIALECT_EMBEDDEDTYPES_H_
#define MLIR_DIALECT_EMBEDDEDTYPES_H_

#include "mlir/IR/Types.h"

namespace mlir {
namespace emb {

#define GET_TYPEDEF_CLASSES
#include "mlir/Dialect/EmbeddedTypes.h.inc"

} // namespace emb
} // namespace mlir

#endif // MLIR_DIALECT_EMBEDDEDTYPES_H_
