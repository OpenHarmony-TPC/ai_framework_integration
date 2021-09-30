# ai_framework_integration

#### 使用说明

目前编译还是基于BUILD.gn套了一个壳子使用cmake进行编译的，所以编译还是有一点限制，后续会完全转到gn上面。
  1. 由于还不是完全基于gn编译的，所以在添加模块之前需要先整体编译OpenHarmony代码
  2. 下载代码到third_party目录
  3. 修改 ./toolchains/open_harmony.toolchain中的PROJECT_ROOT变量即可

