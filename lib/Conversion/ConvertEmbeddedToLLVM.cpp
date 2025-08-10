#include "mlir/Conversion/ConvertEmbeddedToLLVM.h"
#include "mlir/Dialect/EmbeddedDialect.h"
#include "mlir/Dialect/EmbeddedTypes.h"
#include "mlir/Dialect/LLVMIR/LLVMDialect.h"
#include "mlir/Conversion/LLVMCommon/ConversionTarget.h"
#include "mlir/Conversion/LLVMCommon/TypeConverter.h"
#include "mlir/IR/PatternMatch.h"
#include "mlir/Pass/Pass.h"
#include "mlir/Transforms/DialectConversion.h"

using namespace mlir;
using namespace mlir::emb;

namespace {

class EmbeddedTypeConverter : public LLVMTypeConverter {
public:
  using LLVMTypeConverter::LLVMTypeConverter;

  Type convertType(Type type) override {
    if (auto bitType = type.dyn_cast<UnsignedBitType>()) {
      // 将嵌入式位类型转换为LLVM整数类型
      return IntegerType::get(getContext(), bitType.getBitWidth());
    }
    return LLVMTypeConverter::convertType(type);
  }
};

template <typename OpType>
class EmbeddedOpConversion : public OpConversionPattern<OpType> {
public:
  using OpConversionPattern<OpType>::OpConversionPattern;

  LogicalResult matchAndRewrite(OpType op, typename OpType::Adaptor adaptor,
                                ConversionPatternRewriter &rewriter) const override {
    // 对于简单操作，直接复制操作数并更新类型
    rewriter.replaceOpWithNewOp<OpType>(op, adaptor.getOperands());
    return success();
  }
};

class ConvertEmbeddedToLLVMPass
    : public impl::ConvertEmbeddedToLLVMBase<ConvertEmbeddedToLLVMPass> {
public:
  void runOnOperation() override {
    ModuleOp module = getOperation();
    MLIRContext *context = &getContext();

    // 配置转换目标
    LLVMConversionTarget target(*context);
    target.addLegalDialect<LLVM::LLVMDialect>();
    target.addIllegalDialect<EmbeddedDialect>();

    // 创建类型转换器
    EmbeddedTypeConverter typeConverter(context);

    // 配置转换模式
    RewritePatternSet patterns(context);
    patterns.add<EmbeddedOpConversion<LoadOp>,
                 EmbeddedOpConversion<StoreOp>>(typeConverter, context);

    // 执行转换
    if (failed(applyPartialConversion(module, target, std::move(patterns)))) {
      signalPassFailure();
    }
  }
};

} // namespace

std::unique_ptr<OperationPass<ModuleOp>> mlir::emb::createConvertEmbeddedToLLVMPass() {
  return std::make_unique<ConvertEmbeddedToLLVMPass>();
}
