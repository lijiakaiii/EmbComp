add_mlir_dialect(EmbeddedOps emb)

# 添加方言库，包含该目录下所有源文件
add_mlir_library(MLIREmbeddedDialect
  EmbeddedDialect.cpp
  EmbeddedTypes.cpp

  DEPENDS
  MLIREmbeddedOpsIncGen

  LINK_LIBS PUBLIC
  MLIRIR
  )
