#ifndef MLIR_CONVERSION_CONVERTIMEMBEDDEDTOLLVM_H_
#define MLIR_CONVERSION_CONVERTIMEMBEDDEDTOLLVM_H_

#include "mlir/Pass/Pass.h"

namespace mlir {
namespace emb {

std::unique_ptr<OperationPass<ModuleOp>> createConvertEmbeddedToLLVMPass();

} // namespace emb
} // namespace mlir

#endif // MLIR_CONVERSION_CONVERTIMEMBEDDEDTOLLVM_H_
