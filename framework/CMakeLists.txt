include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../third_party/ncnn/src)
include_directories(images/include)
add_library(image_utils STATIC images/src/image_utils.cpp)
