# 1. 创建LLVM构建目录
mkdir -p ../llvm-project/build && cd ../llvm-project/build

# 2. 运行CMake配置，指定外部项目
cmake -G Ninja \
  -DLLVM_ENABLE_PROJECTS="mlir" \
  -DLLVM_EXTERNAL_PROJECTS="embeddeddialect" \
  -DLLVM_EXTERNAL_EMBEDDEDDIALECT_SOURCE_DIR="../../EmbComp" \
  -DCMAKE_BUILD_TYPE=Debug \
  ../llvm

# 3. 编译项目
ninja embedded-opt