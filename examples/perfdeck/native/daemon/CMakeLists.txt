cmake_minimum_required(VERSION 3.18)
project(perfdeck_daemon CXX)

set(CMAKE_CXX_STANDARD 17)

# 可执行文件与源文件
set(DAEMON_DIR ${CMAKE_CURRENT_SOURCE_DIR})
set(SOURCES
  ${DAEMON_DIR}/main.cpp
  ${DAEMON_DIR}/daemon.cpp
  ${DAEMON_DIR}/connection_handler.cpp
  ${DAEMON_DIR}/client_writer.cpp
  ${DAEMON_DIR}/log_client.cpp
  ${DAEMON_DIR}/app_connection.cpp
  ${DAEMON_DIR}/packet_parser.cpp
  ${DAEMON_DIR}/data_collector.cpp
  ${DAEMON_DIR}/time_util.cpp
  ${DAEMON_DIR}/file_util.cpp
  ${DAEMON_DIR}/device_util.cpp
  ${DAEMON_DIR}/dex_client.cpp
  ${DAEMON_DIR}/dex_process.cpp
  ${DAEMON_DIR}/metrics/power_stat.cpp
  ${DAEMON_DIR}/metrics/frame_power.cpp
  ${DAEMON_DIR}/metrics/gpu_freq.cpp
  ${DAEMON_DIR}/metrics/temperature.cpp
  ${DAEMON_DIR}/metrics/fps_stat.cpp
  ${DAEMON_DIR}/metrics/screenshot.cpp
  ${DAEMON_DIR}/metrics/gpu_utilization.cpp
  ${DAEMON_DIR}/metrics/memory_stat.cpp
  ${DAEMON_DIR}/metrics/cpu_stat.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/gpu_counter_stat.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/adreno/adreno_gpu_counter_backend.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/adreno/adreno_counter_registry.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/adreno/adreno_custom_countable_factory.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/adreno/kgsl_perf_counter.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/adreno/kgsl_axx_metric_base.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/adreno/kgsl_axx_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/adreno/kgsl_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/adreno/kgsl_util.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_gpu_counter_backend.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_metric_base.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g1_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g31_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g51_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g52_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g57_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g68_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g71_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g72_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g76_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g77_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g78_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g310_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g510_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g610_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g615_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g620_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g625_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g710_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g715_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g720_metrics.cpp
  ${DAEMON_DIR}/metrics/gpu_counter/mali/mali_g725_metrics.cpp
  ${DAEMON_DIR}/protobuf/PerfDeckMessage.pb.cc
)

# ---------- Android NDK 交叉编译（由 build.bat 传入 CMAKE_TOOLCHAIN_FILE + ANDROID_ABI） ----------
if(NOT ANDROID)
  message(FATAL_ERROR "Only Android NDK build is supported. Use build.bat on Windows.")
endif()
if(NOT ANDROID_ABI)
  set(ANDROID_ABI "arm64-v8a")
endif()
if(NOT ANDROID_PLATFORM)
  set(ANDROID_PLATFORM android-21)
endif()
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE MinSizeRel CACHE STRING "Build type" FORCE)
endif()

# 拉取并编译 protobuf（与 .pb.cc 版本匹配：5.29.5）
include(FetchContent)
FetchContent_Declare(protobuf
  GIT_REPOSITORY https://github.com/protocolbuffers/protobuf.git
  GIT_TAG        v29.5
  GIT_SHALLOW    TRUE
)
set(protobuf_BUILD_PROTOC OFF CACHE BOOL "" FORCE)
set(protobuf_BUILD_TESTS OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(protobuf)

# 某些版本作为子工程构建时只暴露 libprotobuf 目标，没有 protobuf::libprotobuf 别名，这里补一个
if(TARGET libprotobuf AND NOT TARGET protobuf::libprotobuf)
  add_library(protobuf::libprotobuf ALIAS libprotobuf)
endif()

# libGPUCounters：C++ 运行时（device + hwcpipe），与主 README 一致。
# 说明：specification/README.md 描述的是 Python「lgcpy」+ XML/YAML 规范库，不参与 NDK 链接；见 docs/libGPUCounters_integration.md
set(HWCPIPE_WERROR OFF CACHE BOOL "" FORCE)
set(HWCPIPE_WALL OFF CACHE BOOL "" FORCE)
add_subdirectory(
  ${DAEMON_DIR}/libs/libGPUCounters
  ${CMAKE_BINARY_DIR}/libGPUCounters_build
)

add_executable(perfdeck_daemon ${SOURCES})
target_include_directories(perfdeck_daemon PRIVATE
  ${DAEMON_DIR}
  ${DAEMON_DIR}/metrics
  ${DAEMON_DIR}/protobuf
)
target_compile_options(perfdeck_daemon PRIVATE
  -ffunction-sections
  -fdata-sections
)
target_link_options(perfdeck_daemon PRIVATE
  -Wl,--gc-sections
)

target_link_libraries(perfdeck_daemon PRIVATE protobuf::libprotobuf log device hwcpipe)
set_target_properties(perfdeck_daemon PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY "${DAEMON_DIR}/out/${ANDROID_ABI}")
