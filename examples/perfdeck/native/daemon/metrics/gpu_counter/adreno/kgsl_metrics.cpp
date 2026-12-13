#include "kgsl_metrics.h"

AxxBase::AxxBase(int device_id, double gpu_max_frequency)
    : device_id_(device_id), gpu_max_frequency_(gpu_max_frequency) {}

int AxxBase::device_id() const { return device_id_; }

double AxxBase::gpu_max_frequency() const { return gpu_max_frequency_; }

AdrenoFamily AxxBase::family() const { return device_family(device_id_); }

const std::vector<AdrenoMetricsLabel> &AxxBase::metric_groups() const {
  return labels_;
}

unsigned int CSWTCH_259[30] = {
    0x3A699D00, 0x325DAD40, 0x3A699D00, 0x3A699D00, 0x325DAD40, 0x3C336080,
    0x19CF0E40, 0x1DCD6500, 0x2FAF0800, 0x2FAF0800, 0x2540BE40, 0x2540BE40,
    0x2540BE40, 0x3445F540, 0x283BAEC0, 0x29B92700, 0x22DE6440, 0x1D34CE80,
    0x1D34CE80, 0x35A4E900, 0x1A67A4C0, 0x202FBF00, 0x2CB41780, 0x22FCE8C0,
    0x32116200, 0x2CB41780, 0x32116200, 0x27EF6380, 0x294E5740, 0};

A6xMetrics::A6xMetrics(int device_id, double gpu_max_frequency)
    : AxxBase(device_id, gpu_max_frequency) {
  double effective_gpu_max_frequency = gpu_max_frequency_;
  if (effective_gpu_max_frequency <= 0.0) {
    if (device_id_ <= 0 || device_id_ > 30) {
      effective_gpu_max_frequency = 0.0;
    } else {
      effective_gpu_max_frequency = CSWTCH_259[device_id_ - 1];
    }
    gpu_max_frequency_ = effective_gpu_max_frequency;
  }

  AdrenoMetricsLabel general("GPU General", "Basic GPU metrics.");
  general.add_metric(std::make_unique<A6xClocksPerSecond>(
      device_id_, effective_gpu_max_frequency));
  general.add_metric(std::make_unique<A6xPercentBusy>(
      device_id_, effective_gpu_max_frequency));
  general.add_metric(std::make_unique<A6xGPUPercentUtilization>(
      device_id_, effective_gpu_max_frequency));
  general.add_metric(std::make_unique<A6xPercentCPOverhead>(
      device_id_, effective_gpu_max_frequency));
  general.add_metric(std::make_unique<A6xGpuPercentBusBusy>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(general));

  AdrenoMetricsLabel stalls(
      "GPU Stalls", "GPU metrics that measure stalls within the pipeline.");
  stalls.add_metric(std::make_unique<A6xPercentVertexFetchStall>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A6xPercentTextureFetchStall>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A6xL1TextureCacheMissPerPixel>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A6xPercentTextureL1Miss>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A6xPercentTextureL2Miss>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A6xPercentStalledonSystemMemory>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A6xPercentICacheMiss>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(stalls));

  AdrenoMetricsLabel primitive(
      "GPU Primitive Processing",
      "Metrics relating to primitive counts, rejection, etc.");
  primitive.add_metric(std::make_unique<A6xPreclippedPolygonsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A6xPercentPrimsTriviallyRejected>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A6xPercentPrimsClipped>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A6xAverageVerticesPerPolygon>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A6xReusedVerticesPerSecond>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A6xAveragePolygonArea>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(primitive));

  AdrenoMetricsLabel shader("GPU Shader Processing",
                            "Metrics related to GPU shader processing.");
  if (device_id_ >= 24 && device_id_ <= 29) {
    shader.add_metric(std::make_unique<A6xPercentWaveContextOccupancy>(
        device_id_, effective_gpu_max_frequency));
  }
  shader.add_metric(std::make_unique<A6xPercentShadersBusy>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xPercentShadersStalled>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xVerticesShadedPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xFragmentsShadedPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xVertexInstructionsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xFragmentInstructionsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xFragmentALUInstructionsPerSec_Full>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xFragmentALUInstructionsPerSec_Half>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(
      std::make_unique<A6xFragmentInterpolationInstructionsPerSecond>(
          device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xFragmentEFUInstructionsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xTexturesPerVertex>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xTexturesPerFragment>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xALUPerVertex>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xALUPerFragment>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xEFUPerFragment>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xEFUPerVertex>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xInterpolationInstructionsPerFragment>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xPercentTimeShadingFragments>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xPercentTimeShadingVertices>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xPercentTimeCompute>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xPercentShaderALUCapacityUtilized>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xPercentKernelALUCapacityUtilized>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xPercentTimeALUsWorking>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xPercentTimeEFUsWorking>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xPercentNearestFiltered>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xPercentLinearFiltered>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xPercentAnisotropicFiltered>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xPercentNonBaseLevelTextures>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A6xPercentTexturePipesBusy>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(shader));

  AdrenoMetricsLabel memory("GPU Memory Stats",
                            "GPU memory access related metrics.");
  memory.add_metric(std::make_unique<A6xReadTotalBW>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A6xWriteTotalBW>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A6xTextureMemoryReadBW_BytesPerSecond>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A6xUBWCTextureMemoryReadBW_BytesPerSecond>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A6xVertexMemoryRead_BytesPerSecond>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A6xSPMemoryRead_BytesPerSecond>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A6xAvgBytesPerFragment>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A6xAvgBytesPerVertex>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A6xVisStreamWrites_BytesPersec>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A6xAvgMemoryLatencyCycles>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(memory));

  AdrenoMetricsLabel preemption("GPU Preemption",
                                "GPU preemption related metrics.");
  preemption.add_metric(std::make_unique<A6xPreemptionsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  preemption.add_metric(std::make_unique<A6xAvgPreemptionDelay>(
      device_id_, effective_gpu_max_frequency));
  preemption.add_metric(std::make_unique<A6xAvgPreemptionSaveTime>(
      device_id_, effective_gpu_max_frequency));
  preemption.add_metric(std::make_unique<A6xAvgPreemptionRestoreTime>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(preemption));

  AdrenoMetricsLabel compute("GPU Compute", "GPU compute related metrics.");
  compute.add_metric(std::make_unique<A6xPercentComputeKernelLoadCycles>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A6xPercentGlobalBufferReadL2Hit>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A6xPercentGlobalBufferWriteL2Hit>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A6xPercentImageReadL2Hit>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A6xLocalMemoryAtomicInstructions>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A6xGlobalMemoryAtomicInstructions>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A6xLocalMemoryLoadInstructions>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A6xGlobalMemoryLoadInstructions>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A6xLocalMemoryStoreInstructions>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A6xGlobalMemoryStoreInstructions>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A6xAvgLoadStoreInstructionsPerCycle>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A6xLoadStoreUtilization>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A6xPercentL1Hit>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A6xBytesDataWriteRequested>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A6xBytesDataActuallyWritten>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A6xGlobalBufferDataReadRequestBW>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A6xGlobalImageDataReadRequestBW>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A6xGlobalBufferDataReadBW>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A6xGlobalImageUncompressedDataReadBW>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A6xGlobalImageCompressedDataReadBW>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(compute));
}

unsigned int CSWTCH_455[] = {0x35A4E900, 0x22921900, 0x3B9ACA00, 0x4A817C80,
                             0x41FB7AC0, 0x2BBFF380, 0x2C770E80, 0x4A817C80,
                             0x3E95BA80, 0x3E95BA80, 0x41DCF640, 0x35D2AFC0,
                             0x3B9ACA00, 0};

A7vMetrics::A7vMetrics(int device_id, double gpu_max_frequency)
    : AxxBase(device_id, gpu_max_frequency) {

  double effective_gpu_max_frequency = gpu_max_frequency_;
  if (effective_gpu_max_frequency <= 0.0) {
    if ((unsigned int)(device_id_ - 31) > 0xC) {
      effective_gpu_max_frequency = 0.0;
    } else {
      effective_gpu_max_frequency =
          static_cast<double>(CSWTCH_455[device_id_ - 31]);
    }
  }

  AdrenoMetricsLabel general("GPU General", "Basic GPU metrics.");
  general.add_metric(std::make_unique<A7vClocksPerSecond>(
      device_id_, effective_gpu_max_frequency));
  general.add_metric(std::make_unique<A7vPercentBusy>(
      device_id_, effective_gpu_max_frequency));
  general.add_metric(std::make_unique<A7vGPUPercentUtilization>(
      device_id_, effective_gpu_max_frequency));
  general.add_metric(std::make_unique<A7vPercentCPOverhead>(
      device_id_, effective_gpu_max_frequency));
  general.add_metric(std::make_unique<A7vGpuPercentBusBusy>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(general));

  AdrenoMetricsLabel stalls(
      "GPU Stalls", "GPU metrics that measure stalls within the pipeline.");
  stalls.add_metric(std::make_unique<A7vPercentVertexFetchStall>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A7vPercentTextureFetchStall>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A7vL1TextureCacheMissPerPixel>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A7vPercentTextureL1Miss>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A7vPercentTextureL2Miss>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A7vPercentStalledonSystemMemory>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(stalls));

  AdrenoMetricsLabel primitive(
      "GPU Primitive Processing",
      "Metrics relating to primitive counts, rejection, etc.");
  primitive.add_metric(std::make_unique<A7vPreclippedPolygonsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A7vPercentPrimsTriviallyRejected>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A7vPercentPrimsClipped>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A7vAverageVerticesPerPolygon>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A7vReusedVerticesPerSecond>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A7vAveragePolygonArea>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(primitive));

  AdrenoMetricsLabel shader("GPU Shader Processing",
                            "Metrics related to GPU shader processing.");
  shader.add_metric(std::make_unique<A7vPercentShadersBusy>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vPercentShadersStalled>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vVerticesShadedPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vFragmentsShadedPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vVertexInstructionsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vFragmentInstructionsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vFragmentALUInstructionsPerSec_Full>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vFragmentALUInstructionsPerSec_Half>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(
      std::make_unique<A7vFragmentInterpolationInstructionsPerSecond>(
          device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vFragmentEFUInstructionsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vTexturesPerVertex>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vTexturesPerFragment>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vALUPerVertex>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vALUPerFragment>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vEFUPerFragment>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vEFUPerVertex>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vInterpolationInstructionsPerFragment>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vPercentTimeShadingFragments>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vPercentTimeShadingVertices>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vPercentTimeCompute>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vPercentShaderALUCapacityUtilized>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vPercentTimeALUsWorking>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vPercentTimeEFUsWorking>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vPercentNearestFiltered>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vPercentLinearFiltered>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vPercentAnisotropicFiltered>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vPercentNonBaseLevelTextures>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7vPercentTexturePipesBusy>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(shader));

  AdrenoMetricsLabel memory("GPU Memory Stats",
                            "GPU memory access related metrics.");
  memory.add_metric(std::make_unique<A7vReadTotalBW>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A7vWriteTotalBW>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A7vTextureMemoryReadBW>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A7vUBWCTextureMemoryReadBW>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A7vVertexMemoryRead>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A7vSPMemoryRead>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A7vAvgBytesPerFragment>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A7vAvgBytesPerVertex>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A7vVisStreamWrites>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A7vAvgMemoryLatencyCycles>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(memory));

  AdrenoMetricsLabel preemption("GPU Preemption",
                                "GPU preemption related metrics.");
  preemption.add_metric(std::make_unique<A7vPreemptionsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  preemption.add_metric(std::make_unique<A7vAvgPreemptionDelay>(
      device_id_, effective_gpu_max_frequency));
  preemption.add_metric(std::make_unique<A7vAvgPreemptionSaveTime>(
      device_id_, effective_gpu_max_frequency));
  preemption.add_metric(std::make_unique<A7vAvgPreemptionRestoreTime>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(preemption));
}

A7xMetrics::A7xMetrics(int device_id, double gpu_max_frequency)
    : AxxBase(device_id, gpu_max_frequency) {
  const double effective_gpu_max_frequency = gpu_max_frequency_;
  const bool has_ray_tracing_metrics =
      device_id_ >= 0 && device_id_ <= 43 &&
      ((1ULL << device_id_) & 0xC6E00000000ULL) != 0;
  const bool has_bvh_fetch_stall = has_ray_tracing_metrics;
  const bool uses_compact_memory_layout = (device_id_ & ~0x4) == 34;

  AdrenoMetricsLabel general("GPU General", "Basic GPU metrics.");
  general.add_metric(std::make_unique<A7xClocksPerSecond>(
      device_id_, effective_gpu_max_frequency));
  general.add_metric(std::make_unique<A7xPercentBusy>(
      device_id_, effective_gpu_max_frequency));
  general.add_metric(std::make_unique<A7xGPUPercentUtilization>(
      device_id_, effective_gpu_max_frequency));
  general.add_metric(std::make_unique<A7xPercentCPOverhead>(
      device_id_, effective_gpu_max_frequency));
  general.add_metric(std::make_unique<A7xGPUPercentBusBusy>(
      device_id_, effective_gpu_max_frequency));
  general.add_metric(std::make_unique<A7xGPUExecutionTime>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(general));

  AdrenoMetricsLabel stalls(
      "GPU Stalls", "GPU metrics that measure stalls within the pipeline.");
  if (has_bvh_fetch_stall) {
    stalls.add_metric(std::make_unique<A7xPercentBVHFetchStall>(
        device_id_, effective_gpu_max_frequency));
  }
  stalls.add_metric(std::make_unique<A7xPercentVertexFetchStall>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A7xPercentTextureFetchStall>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A7xL1TextureCacheMissPerPixel>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A7xPercentTextureL1Miss>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A7xPercentTextureL2Miss>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A7xPercentStalledonSystemMemory>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A7xPercentICacheMiss>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(stalls));

  AdrenoMetricsLabel primitive(
      "GPU Primitive Processing",
      "Metrics relating to primitive counts, rejection, etc.");
  primitive.add_metric(std::make_unique<A7xPreclippedPolygonsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A7xPercentPrimsTriviallyRejected>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A7xPercentPrimsClipped>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A7xAverageVerticesPerPolygon>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A7xReusedVerticesPerSecond>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A7xAveragePolygonArea>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A7xPercentLRZBusy>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A7xLRZPixelsKilled>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A7xLRZPrimsKilled>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(primitive));

  AdrenoMetricsLabel shader("GPU Shader Processing",
                            "Metrics related to GPU shader processing.");
  if (has_ray_tracing_metrics) {
    shader.add_metric(std::make_unique<A7xPercentRTUBusy>(
        device_id_, effective_gpu_max_frequency));
    shader.add_metric(std::make_unique<A7xRTURayBoxIntersectionsPerInstruction>(
        device_id_, effective_gpu_max_frequency));
    shader.add_metric(
        std::make_unique<A7xRTURayTriangleIntersectionsPerInstruction>(
            device_id_, effective_gpu_max_frequency));
    shader.add_metric(std::make_unique<A7xAvgBVHFetchLatencyCycles>(
        device_id_, effective_gpu_max_frequency));
  }
  shader.add_metric(std::make_unique<A7xPercentShadersBusy>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xPercentShadersStalled>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xVerticesShadedPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xFragmentsShadedPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xVertexInstructionsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xFragmentInstructionsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xFragmentALUInstructionsPerSec_Full>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xFragmentALUInstructionsPerSec_Half>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(
      std::make_unique<A7xFragmentInterpolationInstructionsPerSecond>(
          device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xFragmentEFUInstructionsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xTexturesPerVertex>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xTexturesPerFragment>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xALUPerVertex>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xALUPerFragment>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xEFUPerFragment>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xEFUPerVertex>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xInterpolationInstructionsPerFragment>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xPercentTimeShadingFragments>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xPercentTimeShadingVertices>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xPercentTimeCompute>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xPercentShaderALUCapacityUtilized>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xPercentKernelALUCapacityUtilized>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xPercentTimeALUsWorking>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xPercentTimeEFUsWorking>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xPercentNearestFiltered>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xPercentLinearFiltered>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xPercentAnisotropicFiltered>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xPercentNonBaseLevelTextures>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xPercentTexturePipesBusy>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A7xPercentWaveContextOccupancy>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(shader));

  AdrenoMetricsLabel memory("GPU Memory Stats",
                            "GPU memory access related metrics.");
  memory.add_metric(std::make_unique<A7xReadTotalBW>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A7xWriteTotalBW>(
      device_id_, effective_gpu_max_frequency));
  if (!uses_compact_memory_layout) {
    memory.add_metric(std::make_unique<A7xTextureMemoryReadBW>(
        device_id_, effective_gpu_max_frequency));
    memory.add_metric(std::make_unique<A7xUBWCTextureMemoryReadBW>(
        device_id_, effective_gpu_max_frequency));
  }
  memory.add_metric(std::make_unique<A7xVertexMemoryRead>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A7xSPMemoryRead>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A7xAvgBytesPerFragment>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A7xAvgBytesPerVertex>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A7xVisStreamWrites>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A7xAvgMemoryLatencyCycles>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(memory));

  AdrenoMetricsLabel preemption("GPU Preemption",
                                "GPU preemption related metrics.");
  preemption.add_metric(std::make_unique<A7xPreemptionsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  preemption.add_metric(std::make_unique<A7xAvgPreemptionDelay>(
      device_id_, effective_gpu_max_frequency));
  preemption.add_metric(std::make_unique<A7xAvgPreemptionSaveTime>(
      device_id_, effective_gpu_max_frequency));
  preemption.add_metric(std::make_unique<A7xAvgPreemptionRestoreTime>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(preemption));

  AdrenoMetricsLabel compute("GPU Compute", "GPU compute related metrics.");
  compute.add_metric(std::make_unique<A7xPercentComputeKernelLoadCycles>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A7xPercentGlobalBufferReadL2Hit>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A7xPercentGlobalBufferWriteL2Hit>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A7xPercentImageReadL2Hit>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A7xLocalMemoryAtomicInstructions>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A7xGlobalMemoryAtomicInstructions>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A7xLocalMemoryLoadInstructions>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A7xGlobalMemoryLoadInstructions>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A7xLocalMemoryStoreInstructions>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A7xGlobalMemoryStoreInstructions>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A7xAvgLoadStoreInstructionsPerCycle>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A7xLoadStoreUtilization>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A7xPercentL1Hit>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A7xBytesDataWriteRequested>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A7xBytesDataActuallyWritten>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A7xGlobalBufferDataReadRequestBW>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A7xGlobalImageDataReadRequestBW>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A7xGlobalBufferDataReadBW>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A7xGlobalImageUncompressedDataReadBW>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A7xGlobalImageCompressedDataReadBW>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(compute));
}

unsigned int CSWTCH_444_0[] = {0x3E95BA80, 0x3E95BA80, 0x401332C0, 0x448B9B80,
                               0x448B9B80, 0x4A817C80, 0x58CF9880, 0x35D2AFC0,
                               0x2E318FC0, 0x35A4E900, 0x3E95BA80, 0x3AC52A80,
                               0x3AC52A80, 0x46A1AA40, 0x43F30500, 0};

A8xMetrics::A8xMetrics(int device_id, double gpu_max_frequency)
    : AxxBase(device_id, gpu_max_frequency) {

  double effective_gpu_max_frequency = gpu_max_frequency_;

  if (effective_gpu_max_frequency <= 0.0) {
    if ((unsigned int)(device_id_ - 44) > 0xE)
      effective_gpu_max_frequency = 0.0;
    else
      effective_gpu_max_frequency =
          static_cast<double>(CSWTCH_444_0[device_id_ - 44]);
  }

  AdrenoMetricsLabel general("GPU General", "Basic GPU metrics.");
  general.add_metric(std::make_unique<A8xClocksPerSecond>(
      device_id_, effective_gpu_max_frequency));
  general.add_metric(std::make_unique<A8xPercentBusy>(
      device_id_, effective_gpu_max_frequency));
  general.add_metric(std::make_unique<A8xGPUPercentUtilization>(
      device_id_, effective_gpu_max_frequency));
  general.add_metric(std::make_unique<A8xPercentCPOverhead>(
      device_id_, effective_gpu_max_frequency));
  general.add_metric(std::make_unique<A8xGpuPercentBusBusy>(
      device_id_, effective_gpu_max_frequency));
  general.add_metric(std::make_unique<A8xGPUExecutionTimeNs>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(general));

  AdrenoMetricsLabel stalls(
      "GPU Stalls", "GPU metrics that measure stalls within the pipeline.");
  stalls.add_metric(std::make_unique<A8xPercentVertexFetchStall>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A8xPercentTextureFetchStall>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A8xL1TextureCacheMissPerPixel>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A8xPercentTextureL1Miss>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A8xPercentTextureL2Miss>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A8xPercentStalledonSystemMemory>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A8xPercentICacheMiss>(
      device_id_, effective_gpu_max_frequency));
  stalls.add_metric(std::make_unique<A8xPercentBVHFetchStall>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(stalls));

  AdrenoMetricsLabel primitive(
      "GPU Primitive Processing",
      "Metrics relating to primitive counts, rejection, etc.");
  primitive.add_metric(std::make_unique<A8xPreclippedPolygonsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A8xPercentPrimsTriviallyRejected>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A8xPercentPrimsClipped>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A8xAverageVerticesPerPolygon>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A8xReusedVerticesPerSecond>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A8xAveragePolygonArea>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A8xPercentLRZBusy>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A8xLRZPixelsKilled>(
      device_id_, effective_gpu_max_frequency));
  primitive.add_metric(std::make_unique<A8xLRZPrimsKilled>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(primitive));

  AdrenoMetricsLabel shader("GPU Shader Processing",
                            "Metrics related to GPU shader processing.");
  shader.add_metric(std::make_unique<A8xPercentShadersBusy>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xPercentShadersStalled>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xVerticesShadedPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xFragmentsShadedPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xVertexInstructionsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xFragmentInstructionsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xFragmentALUInstructionsPerSec_Full>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xFragmentALUInstructionsPerSec_Half>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(
      std::make_unique<A8xFragmentInterpolationInstructionsPerSecond>(
          device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xFragmentEFUInstructionsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xTexturesPerVertex>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xTexturesPerFragment>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xALUPerVertex>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xALUPerFragment>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xEFUPerFragment>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xEFUPerVertex>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xInterpolationInstructionsPerFragment>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xPercentTimeShadingFragments>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xPercentTimeShadingVertices>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xPercentTimeCompute>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xPercentShaderALUCapacityUtilized>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xPercentKernelALUCapacityUtilized>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xPercentTimeALUsWorking>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xPercentTimeEFUsWorking>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xPercentNearestFiltered>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xPercentLinearFiltered>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xPercentAnisotropicFiltered>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xPercentNonBaseLevelTextures>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xPercentTexturePipesBusy>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xPercentWaveContextOccupancy>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xPercentRTUBusy>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xRTURayBoxIntersectionsPerInstruction>(
      device_id_, effective_gpu_max_frequency));
  shader.add_metric(
      std::make_unique<A8xRTURayTriangleIntersectionsPerInstruction>(
          device_id_, effective_gpu_max_frequency));
  shader.add_metric(std::make_unique<A8xAvgBVHFetchLatencyCycles>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(shader));

  AdrenoMetricsLabel memory("GPU Memory Stats",
                            "GPU memory access related metrics.");
  memory.add_metric(std::make_unique<A8xReadTotalBW>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A8xWriteTotalBW>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A8xTextureMemoryReadBW>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A8xUBWCTextureMemoryReadBW>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A8xVertexMemoryRead>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A8xSPMemoryRead>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A8xAvgBytesPerFragment>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A8xAvgBytesPerVertex>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A8xVisStreamWrites>(
      device_id_, effective_gpu_max_frequency));
  memory.add_metric(std::make_unique<A8xAvgMemoryLatencyCycles>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(memory));

  AdrenoMetricsLabel preemption("GPU Preemption",
                                "GPU preemption related metrics.");
  preemption.add_metric(std::make_unique<A8xPreemptionsPerSecond>(
      device_id_, effective_gpu_max_frequency));
  preemption.add_metric(std::make_unique<A8xAvgPreemptionDelay>(
      device_id_, effective_gpu_max_frequency));
  preemption.add_metric(std::make_unique<A8xAvgPreemptionSaveTime>(
      device_id_, effective_gpu_max_frequency));
  preemption.add_metric(std::make_unique<A8xAvgPreemptionRestoreTime>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(preemption));

  AdrenoMetricsLabel compute("GPU Compute", "GPU compute related metrics.");
  compute.add_metric(std::make_unique<A8xPercentComputeKernelLoadCycles>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A8xPercentGlobalBufferReadL2Hit>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A8xPercentGlobalBufferWriteL2Hit>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A8xPercentImageReadL2Hit>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A8xLocalMemoryAtomicInstructions>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A8xGlobalMemoryAtomicInstructions>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A8xLocalMemoryLoadInstructions>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A8xGlobalMemoryLoadInstructions>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A8xLocalMemoryStoreInstructions>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A8xGlobalMemoryStoreInstructions>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A8xAvgLoadStoreInstructionsPerCycle>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A8xLoadStoreUtilization>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A8xPercentL1Hit>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A8xBytesDataWriteRequested>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A8xBytesDataActuallyWritten>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A8xGlobalBufferDataReadRequestBW>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A8xGlobalImageDataReadRequestBW>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A8xGlobalBufferDataReadBW>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A8xGlobalImageUncompressedDataReadBW>(
      device_id_, effective_gpu_max_frequency));
  compute.add_metric(std::make_unique<A8xGlobalImageCompressedDataReadBW>(
      device_id_, effective_gpu_max_frequency));
  labels_.push_back(std::move(compute));
}

std::unique_ptr<AxxBase>
AdrenoMetricsFactory::create(AdrenoFamily family, int device_id,
                             double gpu_max_frequency) {
  switch (family) {
  case AdrenoFamily::a6x:
    return std::make_unique<A6xMetrics>(device_id, gpu_max_frequency);
  case AdrenoFamily::a7v:
    return std::make_unique<A7vMetrics>(device_id, gpu_max_frequency);
  case AdrenoFamily::a7x:
    return std::make_unique<A7xMetrics>(device_id, gpu_max_frequency);
  case AdrenoFamily::a8x:
    return std::make_unique<A8xMetrics>(device_id, gpu_max_frequency);
  default:
    return nullptr;
  }
}

std::unique_ptr<AxxBase>
AdrenoMetricsFactory::create_by_device_name(const std::string &name,
                                            double gpu_max_frequency) {
  const int id = device_id(name);
  return create(device_family(id), id, gpu_max_frequency);
}
