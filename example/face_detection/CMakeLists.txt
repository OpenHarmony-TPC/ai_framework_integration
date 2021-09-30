include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../third_party/ncnn/src)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../framework/images/include)
add_executable(faceDetection face_detection.cpp)
target_link_libraries(faceDetection PRIVATE ncnn image_utils)
