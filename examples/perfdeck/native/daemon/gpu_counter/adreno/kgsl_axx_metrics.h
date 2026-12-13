#ifndef HAPPY_ANDROID_DAEMON_KGSL_AXX_METRICS_H
#define HAPPY_ANDROID_DAEMON_KGSL_AXX_METRICS_H

#include "kgsl_axx_metric_base.h"

// ------------------------------------A6x------------------------------------

// ---- GPU General

class A6xClocksPerSecond : public A6xMetric {
public:
  A6xClocksPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentBusy : public A6xMetric {
public:
  A6xPercentBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xGPUPercentUtilization : public A6xMetric {
public:
  A6xGPUPercentUtilization(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentCPOverhead : public A6xMetric {
public:
  A6xPercentCPOverhead(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xGpuPercentBusBusy : public A6xMetric {
public:
  A6xGpuPercentBusBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Stalls

class A6xPercentVertexFetchStall : public A6xMetric {
public:
  A6xPercentVertexFetchStall(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentTextureFetchStall : public A6xMetric {
public:
  A6xPercentTextureFetchStall(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xL1TextureCacheMissPerPixel : public A6xMetric {
public:
  A6xL1TextureCacheMissPerPixel(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentTextureL1Miss : public A6xMetric {
public:
  A6xPercentTextureL1Miss(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentTextureL2Miss : public A6xMetric {
public:
  A6xPercentTextureL2Miss(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentStalledonSystemMemory : public A6xMetric {
public:
  A6xPercentStalledonSystemMemory(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentICacheMiss : public A6xMetric {
public:
  A6xPercentICacheMiss(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Primitive Processing

class A6xPreclippedPolygonsPerSecond : public A6xMetric {
public:
  A6xPreclippedPolygonsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentPrimsTriviallyRejected : public A6xMetric {
public:
  A6xPercentPrimsTriviallyRejected(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentPrimsClipped : public A6xMetric {
public:
  A6xPercentPrimsClipped(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xAverageVerticesPerPolygon : public A6xMetric {
public:
  A6xAverageVerticesPerPolygon(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xReusedVerticesPerSecond : public A6xMetric {
public:
  A6xReusedVerticesPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xAveragePolygonArea : public A6xMetric {
public:
  A6xAveragePolygonArea(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentWaveContextOccupancy : public A6xMetric {
public:
  A6xPercentWaveContextOccupancy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- Shader Processing

class A6xPercentShadersBusy : public A6xMetric {
public:
  A6xPercentShadersBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentShadersStalled : public A6xMetric {
public:
  A6xPercentShadersStalled(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xVerticesShadedPerSecond : public A6xMetric {
public:
  A6xVerticesShadedPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xFragmentsShadedPerSecond : public A6xMetric {
public:
  A6xFragmentsShadedPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xVertexInstructionsPerSecond : public A6xMetric {
public:
  A6xVertexInstructionsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xFragmentInstructionsPerSecond : public A6xMetric {
public:
  A6xFragmentInstructionsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xFragmentALUInstructionsPerSec_Full : public A6xMetric {
public:
  A6xFragmentALUInstructionsPerSec_Full(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xFragmentALUInstructionsPerSec_Half : public A6xMetric {
public:
  A6xFragmentALUInstructionsPerSec_Half(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xFragmentInterpolationInstructionsPerSecond : public A6xMetric {
public:
  A6xFragmentInterpolationInstructionsPerSecond(int device_id,
                                                double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xFragmentEFUInstructionsPerSecond : public A6xMetric {
public:
  A6xFragmentEFUInstructionsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xTexturesPerVertex : public A6xMetric {
public:
  A6xTexturesPerVertex(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xTexturesPerFragment : public A6xMetric {
public:
  A6xTexturesPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xALUPerVertex : public A6xMetric {
public:
  A6xALUPerVertex(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};
class A6xALUPerFragment : public A6xMetric {
public:
  A6xALUPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xEFUPerFragment : public A6xMetric {
public:
  A6xEFUPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xEFUPerVertex : public A6xMetric {
public:
  A6xEFUPerVertex(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xInterpolationInstructionsPerFragment : public A6xMetric {
public:
  A6xInterpolationInstructionsPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentTimeShadingFragments : public A6xMetric {
public:
  A6xPercentTimeShadingFragments(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentTimeShadingVertices : public A6xMetric {
public:
  A6xPercentTimeShadingVertices(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentTimeCompute : public A6xMetric {
public:
  A6xPercentTimeCompute(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentShaderALUCapacityUtilized : public A6xMetric {
public:
  A6xPercentShaderALUCapacityUtilized(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentKernelALUCapacityUtilized : public A6xMetric {
public:
  A6xPercentKernelALUCapacityUtilized(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentTimeALUsWorking : public A6xMetric {
public:
  A6xPercentTimeALUsWorking(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentTimeEFUsWorking : public A6xMetric {
public:
  A6xPercentTimeEFUsWorking(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentNearestFiltered : public A6xMetric {
public:
  A6xPercentNearestFiltered(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentLinearFiltered : public A6xMetric {
public:
  A6xPercentLinearFiltered(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentAnisotropicFiltered : public A6xMetric {
public:
  A6xPercentAnisotropicFiltered(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentNonBaseLevelTextures : public A6xMetric {
public:
  A6xPercentNonBaseLevelTextures(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentTexturePipesBusy : public A6xMetric {
public:
  A6xPercentTexturePipesBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

//---- GPU Memory Stats

class A6xReadTotalBW : public A6xMetric {
public:
  A6xReadTotalBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xWriteTotalBW : public A6xMetric {
public:
  A6xWriteTotalBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xTextureMemoryReadBW_BytesPerSecond : public A6xMetric {
public:
  A6xTextureMemoryReadBW_BytesPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xUBWCTextureMemoryReadBW_BytesPerSecond : public A6xMetric {
public:
  A6xUBWCTextureMemoryReadBW_BytesPerSecond(int device_id,
                                            double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xVertexMemoryRead_BytesPerSecond : public A6xMetric {
public:
  A6xVertexMemoryRead_BytesPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xSPMemoryRead_BytesPerSecond : public A6xMetric {
public:
  A6xSPMemoryRead_BytesPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xAvgBytesPerFragment : public A6xMetric {
public:
  A6xAvgBytesPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xAvgBytesPerVertex : public A6xMetric {
public:
  A6xAvgBytesPerVertex(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xVisStreamWrites_BytesPersec : public A6xMetric {
public:
  A6xVisStreamWrites_BytesPersec(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xAvgMemoryLatencyCycles : public A6xMetric {
public:
  A6xAvgMemoryLatencyCycles(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Preemption

class A6xPreemptionsPerSecond : public A6xMetric {
public:
  A6xPreemptionsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xAvgPreemptionDelay : public A6xMetric {
public:
  A6xAvgPreemptionDelay(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xAvgPreemptionSaveTime : public A6xMetric {
public:
  A6xAvgPreemptionSaveTime(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xAvgPreemptionRestoreTime : public A6xMetric {
public:
  A6xAvgPreemptionRestoreTime(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Compute

class A6xPercentComputeKernelLoadCycles : public A6xMetric {
public:
  A6xPercentComputeKernelLoadCycles(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentGlobalBufferReadL2Hit : public A6xMetric {
public:
  A6xPercentGlobalBufferReadL2Hit(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentGlobalBufferWriteL2Hit : public A6xMetric {
public:
  A6xPercentGlobalBufferWriteL2Hit(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentImageReadL2Hit : public A6xMetric {
public:
  A6xPercentImageReadL2Hit(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xLocalMemoryAtomicInstructions : public A6xMetric {
public:
  A6xLocalMemoryAtomicInstructions(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xGlobalMemoryAtomicInstructions : public A6xMetric {
public:
  A6xGlobalMemoryAtomicInstructions(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xLocalMemoryLoadInstructions : public A6xMetric {
public:
  A6xLocalMemoryLoadInstructions(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xGlobalMemoryLoadInstructions : public A6xMetric {
public:
  A6xGlobalMemoryLoadInstructions(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xLocalMemoryStoreInstructions : public A6xMetric {
public:
  A6xLocalMemoryStoreInstructions(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xGlobalMemoryStoreInstructions : public A6xMetric {
public:
  A6xGlobalMemoryStoreInstructions(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xAvgLoadStoreInstructionsPerCycle : public A6xMetric {
public:
  A6xAvgLoadStoreInstructionsPerCycle(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xLoadStoreUtilization : public A6xMetric {
public:
  A6xLoadStoreUtilization(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xPercentL1Hit : public A6xMetric {
public:
  A6xPercentL1Hit(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xBytesDataWriteRequested : public A6xMetric {
public:
  A6xBytesDataWriteRequested(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xBytesDataActuallyWritten : public A6xMetric {
public:
  A6xBytesDataActuallyWritten(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xGlobalBufferDataReadRequestBW : public A6xMetric {
public:
  A6xGlobalBufferDataReadRequestBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xGlobalImageDataReadRequestBW : public A6xMetric {
public:
  A6xGlobalImageDataReadRequestBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xGlobalBufferDataReadBW : public A6xMetric {
public:
  A6xGlobalBufferDataReadBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xGlobalImageUncompressedDataReadBW : public A6xMetric {
public:
  A6xGlobalImageUncompressedDataReadBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A6xGlobalImageCompressedDataReadBW : public A6xMetric {
public:
  A6xGlobalImageCompressedDataReadBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ------------------------------------A7v------------------------------------

// ---- GPU General

class A7vClocksPerSecond : public A7vMetric {
public:
  A7vClocksPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentBusy : public A7vMetric {
public:
  A7vPercentBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vGPUPercentUtilization : public A7vMetric {
public:
  A7vGPUPercentUtilization(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentCPOverhead : public A7vMetric {
public:
  A7vPercentCPOverhead(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vGpuPercentBusBusy : public A7vMetric {
public:
  A7vGpuPercentBusBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Stalls

class A7vPercentVertexFetchStall : public A7vMetric {
public:
  A7vPercentVertexFetchStall(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentTextureFetchStall : public A7vMetric {
public:
  A7vPercentTextureFetchStall(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vL1TextureCacheMissPerPixel : public A7vMetric {
public:
  A7vL1TextureCacheMissPerPixel(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentTextureL1Miss : public A7vMetric {
public:
  A7vPercentTextureL1Miss(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentTextureL2Miss : public A7vMetric {
public:
  A7vPercentTextureL2Miss(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentStalledonSystemMemory : public A7vMetric {
public:
  A7vPercentStalledonSystemMemory(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Primitive Processing

class A7vPreclippedPolygonsPerSecond : public A7vMetric {
public:
  A7vPreclippedPolygonsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentPrimsTriviallyRejected : public A7vMetric {
public:
  A7vPercentPrimsTriviallyRejected(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentPrimsClipped : public A7vMetric {
public:
  A7vPercentPrimsClipped(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vAverageVerticesPerPolygon : public A7vMetric {
public:
  A7vAverageVerticesPerPolygon(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vReusedVerticesPerSecond : public A7vMetric {
public:
  A7vReusedVerticesPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vAveragePolygonArea : public A7vMetric {
public:
  A7vAveragePolygonArea(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Shader Processing

class A7vPercentShadersBusy : public A7vMetric {
public:
  A7vPercentShadersBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentShadersStalled : public A7vMetric {
public:
  A7vPercentShadersStalled(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vVerticesShadedPerSecond : public A7vMetric {
public:
  A7vVerticesShadedPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vFragmentsShadedPerSecond : public A7vMetric {
public:
  A7vFragmentsShadedPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vVertexInstructionsPerSecond : public A7vMetric {
public:
  A7vVertexInstructionsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vFragmentInstructionsPerSecond : public A7vMetric {
public:
  A7vFragmentInstructionsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vFragmentALUInstructionsPerSec_Full : public A7vMetric {
public:
  A7vFragmentALUInstructionsPerSec_Full(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vFragmentALUInstructionsPerSec_Half : public A7vMetric {
public:
  A7vFragmentALUInstructionsPerSec_Half(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vFragmentInterpolationInstructionsPerSecond : public A7vMetric {
public:
  A7vFragmentInterpolationInstructionsPerSecond(int device_id,
                                                double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vFragmentEFUInstructionsPerSecond : public A7vMetric {
public:
  A7vFragmentEFUInstructionsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vTexturesPerVertex : public A7vMetric {
public:
  A7vTexturesPerVertex(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vTexturesPerFragment : public A7vMetric {
public:
  A7vTexturesPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vALUPerVertex : public A7vMetric {
public:
  A7vALUPerVertex(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vALUPerFragment : public A7vMetric {
public:
  A7vALUPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vEFUPerFragment : public A7vMetric {
public:
  A7vEFUPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vEFUPerVertex : public A7vMetric {
public:
  A7vEFUPerVertex(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vInterpolationInstructionsPerFragment : public A7vMetric {
public:
  A7vInterpolationInstructionsPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentTimeShadingFragments : public A7vMetric {
public:
  A7vPercentTimeShadingFragments(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentTimeShadingVertices : public A7vMetric {
public:
  A7vPercentTimeShadingVertices(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentTimeCompute : public A7vMetric {
public:
  A7vPercentTimeCompute(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentShaderALUCapacityUtilized : public A7vMetric {
public:
  A7vPercentShaderALUCapacityUtilized(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentTimeALUsWorking : public A7vMetric {
public:
  A7vPercentTimeALUsWorking(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentTimeEFUsWorking : public A7vMetric {
public:
  A7vPercentTimeEFUsWorking(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentNearestFiltered : public A7vMetric {
public:
  A7vPercentNearestFiltered(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentLinearFiltered : public A7vMetric {
public:
  A7vPercentLinearFiltered(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentAnisotropicFiltered : public A7vMetric {
public:
  A7vPercentAnisotropicFiltered(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentNonBaseLevelTextures : public A7vMetric {
public:
  A7vPercentNonBaseLevelTextures(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vPercentTexturePipesBusy : public A7vMetric {
public:
  A7vPercentTexturePipesBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Memory Stats

class A7vReadTotalBW : public A7vMetric {
public:
  A7vReadTotalBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vWriteTotalBW : public A7vMetric {
public:
  A7vWriteTotalBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vTextureMemoryReadBW : public A7vMetric {
public:
  A7vTextureMemoryReadBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vUBWCTextureMemoryReadBW : public A7vMetric {
public:
  A7vUBWCTextureMemoryReadBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vVertexMemoryRead : public A7vMetric {
public:
  A7vVertexMemoryRead(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vSPMemoryRead : public A7vMetric {
public:
  A7vSPMemoryRead(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vAvgBytesPerFragment : public A7vMetric {
public:
  A7vAvgBytesPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vAvgBytesPerVertex : public A7vMetric {
public:
  A7vAvgBytesPerVertex(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vVisStreamWrites : public A7vMetric {
public:
  A7vVisStreamWrites(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vAvgMemoryLatencyCycles : public A7vMetric {
public:
  A7vAvgMemoryLatencyCycles(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Preemption

class A7vPreemptionsPerSecond : public A7vMetric {
public:
  A7vPreemptionsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vAvgPreemptionDelay : public A7vMetric {
public:
  A7vAvgPreemptionDelay(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vAvgPreemptionSaveTime : public A7vMetric {
public:
  A7vAvgPreemptionSaveTime(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7vAvgPreemptionRestoreTime : public A7vMetric {
public:
  A7vAvgPreemptionRestoreTime(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ------------------------------------A7x------------------------------------

// ---- GPU General

class A7xClocksPerSecond : public A7xMetric {
public:
  A7xClocksPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentBusy : public A7xMetric {
public:
  A7xPercentBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xGPUPercentUtilization : public A7xMetric {
public:
  A7xGPUPercentUtilization(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentCPOverhead : public A7xMetric {
public:
  A7xPercentCPOverhead(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xGPUPercentBusBusy : public A7xMetric {
public:
  A7xGPUPercentBusBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xGPUExecutionTime : public A7xMetric {
public:
  A7xGPUExecutionTime(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Stalls

class A7xPercentBVHFetchStall : public A7xMetric {
public:
  A7xPercentBVHFetchStall(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentVertexFetchStall : public A7xMetric {
public:
  A7xPercentVertexFetchStall(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentTextureFetchStall : public A7xMetric {
public:
  A7xPercentTextureFetchStall(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xL1TextureCacheMissPerPixel : public A7xMetric {
public:
  A7xL1TextureCacheMissPerPixel(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentTextureL1Miss : public A7xMetric {
public:
  A7xPercentTextureL1Miss(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentTextureL2Miss : public A7xMetric {
public:
  A7xPercentTextureL2Miss(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentStalledonSystemMemory : public A7xMetric {
public:
  A7xPercentStalledonSystemMemory(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentICacheMiss : public A7xMetric {
public:
  A7xPercentICacheMiss(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Primitive Processing

class A7xPreclippedPolygonsPerSecond : public A7xMetric {
public:
  A7xPreclippedPolygonsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentPrimsTriviallyRejected : public A7xMetric {
public:
  A7xPercentPrimsTriviallyRejected(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentPrimsClipped : public A7xMetric {
public:
  A7xPercentPrimsClipped(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xAverageVerticesPerPolygon : public A7xMetric {
public:
  A7xAverageVerticesPerPolygon(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xReusedVerticesPerSecond : public A7xMetric {
public:
  A7xReusedVerticesPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xAveragePolygonArea : public A7xMetric {
public:
  A7xAveragePolygonArea(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentLRZBusy : public A7xMetric {
public:
  A7xPercentLRZBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xLRZPixelsKilled : public A7xMetric {
public:
  A7xLRZPixelsKilled(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xLRZPrimsKilled : public A7xMetric {
public:
  A7xLRZPrimsKilled(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Shader Processing

class A7xPercentRTUBusy : public A7xMetric {
public:
  A7xPercentRTUBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xRTURayBoxIntersectionsPerInstruction : public A7xMetric {
public:
  A7xRTURayBoxIntersectionsPerInstruction(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xRTURayTriangleIntersectionsPerInstruction : public A7xMetric {
public:
  A7xRTURayTriangleIntersectionsPerInstruction(int device_id,
                                               double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xAvgBVHFetchLatencyCycles : public A7xMetric {
public:
  A7xAvgBVHFetchLatencyCycles(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentShadersBusy : public A7xMetric {
public:
  A7xPercentShadersBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentShadersStalled : public A7xMetric {
public:
  A7xPercentShadersStalled(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xVerticesShadedPerSecond : public A7xMetric {
public:
  A7xVerticesShadedPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xFragmentsShadedPerSecond : public A7xMetric {
public:
  A7xFragmentsShadedPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xVertexInstructionsPerSecond : public A7xMetric {
public:
  A7xVertexInstructionsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xFragmentInstructionsPerSecond : public A7xMetric {
public:
  A7xFragmentInstructionsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xFragmentALUInstructionsPerSec_Full : public A7xMetric {
public:
  A7xFragmentALUInstructionsPerSec_Full(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xFragmentALUInstructionsPerSec_Half : public A7xMetric {
public:
  A7xFragmentALUInstructionsPerSec_Half(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xFragmentInterpolationInstructionsPerSecond : public A7xMetric {
public:
  A7xFragmentInterpolationInstructionsPerSecond(int device_id,
                                                double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xFragmentEFUInstructionsPerSecond : public A7xMetric {
public:
  A7xFragmentEFUInstructionsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xTexturesPerVertex : public A7xMetric {
public:
  A7xTexturesPerVertex(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xTexturesPerFragment : public A7xMetric {
public:
  A7xTexturesPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xALUPerVertex : public A7xMetric {
public:
  A7xALUPerVertex(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xALUPerFragment : public A7xMetric {
public:
  A7xALUPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xEFUPerFragment : public A7xMetric {
public:
  A7xEFUPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xEFUPerVertex : public A7xMetric {
public:
  A7xEFUPerVertex(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xInterpolationInstructionsPerFragment : public A7xMetric {
public:
  A7xInterpolationInstructionsPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentTimeShadingFragments : public A7xMetric {
public:
  A7xPercentTimeShadingFragments(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentTimeShadingVertices : public A7xMetric {
public:
  A7xPercentTimeShadingVertices(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentTimeCompute : public A7xMetric {
public:
  A7xPercentTimeCompute(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentShaderALUCapacityUtilized : public A7xMetric {
public:
  A7xPercentShaderALUCapacityUtilized(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentKernelALUCapacityUtilized : public A7xMetric {
public:
  A7xPercentKernelALUCapacityUtilized(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentTimeALUsWorking : public A7xMetric {
public:
  A7xPercentTimeALUsWorking(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentTimeEFUsWorking : public A7xMetric {
public:
  A7xPercentTimeEFUsWorking(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentNearestFiltered : public A7xMetric {
public:
  A7xPercentNearestFiltered(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentLinearFiltered : public A7xMetric {
public:
  A7xPercentLinearFiltered(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentAnisotropicFiltered : public A7xMetric {
public:
  A7xPercentAnisotropicFiltered(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentNonBaseLevelTextures : public A7xMetric {
public:
  A7xPercentNonBaseLevelTextures(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentTexturePipesBusy : public A7xMetric {
public:
  A7xPercentTexturePipesBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentWaveContextOccupancy : public A7xMetric {
public:
  A7xPercentWaveContextOccupancy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Memory Stats

class A7xReadTotalBW : public A7xMetric {
public:
  A7xReadTotalBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xWriteTotalBW : public A7xMetric {
public:
  A7xWriteTotalBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xTextureMemoryReadBW : public A7xMetric {
public:
  A7xTextureMemoryReadBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xSPMemoryRead : public A7xMetric {
public:
  A7xSPMemoryRead(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xAvgBytesPerFragment : public A7xMetric {
public:
  A7xAvgBytesPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xAvgBytesPerVertex : public A7xMetric {
public:
  A7xAvgBytesPerVertex(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xVisStreamWrites : public A7xMetric {
public:
  A7xVisStreamWrites(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xUBWCTextureMemoryReadBW : public A7xMetric {
public:
  A7xUBWCTextureMemoryReadBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xVertexMemoryRead : public A7xMetric {
public:
  A7xVertexMemoryRead(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xAvgMemoryLatencyCycles : public A7xMetric {
public:
  A7xAvgMemoryLatencyCycles(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Preemption

class A7xPreemptionsPerSecond : public A7xMetric {
public:
  A7xPreemptionsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xAvgPreemptionDelay : public A7xMetric {
public:
  A7xAvgPreemptionDelay(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xAvgPreemptionSaveTime : public A7xMetric {
public:
  A7xAvgPreemptionSaveTime(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xAvgPreemptionRestoreTime : public A7xMetric {
public:
  A7xAvgPreemptionRestoreTime(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Compute

class A7xPercentComputeKernelLoadCycles : public A7xMetric {
public:
  A7xPercentComputeKernelLoadCycles(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentGlobalBufferReadL2Hit : public A7xMetric {
public:
  A7xPercentGlobalBufferReadL2Hit(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentGlobalBufferWriteL2Hit : public A7xMetric {
public:
  A7xPercentGlobalBufferWriteL2Hit(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentImageReadL2Hit : public A7xMetric {
public:
  A7xPercentImageReadL2Hit(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xLocalMemoryAtomicInstructions : public A7xMetric {
public:
  A7xLocalMemoryAtomicInstructions(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xGlobalMemoryAtomicInstructions : public A7xMetric {
public:
  A7xGlobalMemoryAtomicInstructions(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xLocalMemoryLoadInstructions : public A7xMetric {
public:
  A7xLocalMemoryLoadInstructions(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xGlobalMemoryLoadInstructions : public A7xMetric {
public:
  A7xGlobalMemoryLoadInstructions(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xLocalMemoryStoreInstructions : public A7xMetric {
public:
  A7xLocalMemoryStoreInstructions(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xGlobalMemoryStoreInstructions : public A7xMetric {
public:
  A7xGlobalMemoryStoreInstructions(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xAvgLoadStoreInstructionsPerCycle : public A7xMetric {
public:
  A7xAvgLoadStoreInstructionsPerCycle(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xLoadStoreUtilization : public A7xMetric {
public:
  A7xLoadStoreUtilization(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xPercentL1Hit : public A7xMetric {
public:
  A7xPercentL1Hit(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xBytesDataWriteRequested : public A7xMetric {
public:
  A7xBytesDataWriteRequested(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xBytesDataActuallyWritten : public A7xMetric {
public:
  A7xBytesDataActuallyWritten(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xGlobalBufferDataReadRequestBW : public A7xMetric {
public:
  A7xGlobalBufferDataReadRequestBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xGlobalImageDataReadRequestBW : public A7xMetric {
public:
  A7xGlobalImageDataReadRequestBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xGlobalBufferDataReadBW : public A7xMetric {
public:
  A7xGlobalBufferDataReadBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xGlobalImageUncompressedDataReadBW : public A7xMetric {
public:
  A7xGlobalImageUncompressedDataReadBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A7xGlobalImageCompressedDataReadBW : public A7xMetric {
public:
  A7xGlobalImageCompressedDataReadBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ------------------------------------A8x------------------------------------

// ---- GPU General
class A8xClocksPerSecond : public A8xMetric {
public:
  A8xClocksPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentBusy : public A8xMetric {
public:
  A8xPercentBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xGPUPercentUtilization : public A8xMetric {
public:
  A8xGPUPercentUtilization(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentCPOverhead : public A8xMetric {
public:
  A8xPercentCPOverhead(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xGpuPercentBusBusy : public A8xMetric {
public:
  A8xGpuPercentBusBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xGPUExecutionTimeNs : public A8xMetric {
public:
  A8xGPUExecutionTimeNs(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Stalls

class A8xPercentVertexFetchStall : public A8xMetric {
public:
  A8xPercentVertexFetchStall(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentTextureFetchStall : public A8xMetric {
public:
  A8xPercentTextureFetchStall(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xL1TextureCacheMissPerPixel : public A8xMetric {
public:
  A8xL1TextureCacheMissPerPixel(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentTextureL1Miss : public A8xMetric {
public:
  A8xPercentTextureL1Miss(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentTextureL2Miss : public A8xMetric {
public:
  A8xPercentTextureL2Miss(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentStalledonSystemMemory : public A8xMetric {
public:
  A8xPercentStalledonSystemMemory(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentICacheMiss : public A8xMetric {
public:
  A8xPercentICacheMiss(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentBVHFetchStall : public A8xMetric {
public:
  A8xPercentBVHFetchStall(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Primitive Processing

class A8xPreclippedPolygonsPerSecond : public A8xMetric {
public:
  A8xPreclippedPolygonsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentPrimsTriviallyRejected : public A8xMetric {
public:
  A8xPercentPrimsTriviallyRejected(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentPrimsClipped : public A8xMetric {
public:
  A8xPercentPrimsClipped(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xAverageVerticesPerPolygon : public A8xMetric {
public:
  A8xAverageVerticesPerPolygon(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xReusedVerticesPerSecond : public A8xMetric {
public:
  A8xReusedVerticesPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xAveragePolygonArea : public A8xMetric {
public:
  A8xAveragePolygonArea(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentLRZBusy : public A8xMetric {
public:
  A8xPercentLRZBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xLRZPixelsKilled : public A8xMetric {
public:
  A8xLRZPixelsKilled(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xLRZPrimsKilled : public A8xMetric {
public:
  A8xLRZPrimsKilled(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Shader Processing

class A8xPercentShadersBusy : public A8xMetric {
public:
  A8xPercentShadersBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentShadersStalled : public A8xMetric {
public:
  A8xPercentShadersStalled(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xVerticesShadedPerSecond : public A8xMetric {
public:
  A8xVerticesShadedPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xFragmentsShadedPerSecond : public A8xMetric {
public:
  A8xFragmentsShadedPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xVertexInstructionsPerSecond : public A8xMetric {
public:
  A8xVertexInstructionsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xFragmentInstructionsPerSecond : public A8xMetric {
public:
  A8xFragmentInstructionsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xFragmentALUInstructionsPerSec_Full : public A8xMetric {
public:
  A8xFragmentALUInstructionsPerSec_Full(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xFragmentALUInstructionsPerSec_Half : public A8xMetric {
public:
  A8xFragmentALUInstructionsPerSec_Half(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xFragmentInterpolationInstructionsPerSecond : public A8xMetric {
public:
  A8xFragmentInterpolationInstructionsPerSecond(int device_id,
                                                double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xFragmentEFUInstructionsPerSecond : public A8xMetric {
public:
  A8xFragmentEFUInstructionsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xTexturesPerVertex : public A8xMetric {
public:
  A8xTexturesPerVertex(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xTexturesPerFragment : public A8xMetric {
public:
  A8xTexturesPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xALUPerVertex : public A8xMetric {
public:
  A8xALUPerVertex(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xALUPerFragment : public A8xMetric {
public:
  A8xALUPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xEFUPerFragment : public A8xMetric {
public:
  A8xEFUPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xEFUPerVertex : public A8xMetric {
public:
  A8xEFUPerVertex(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xInterpolationInstructionsPerFragment : public A8xMetric {
public:
  A8xInterpolationInstructionsPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentTimeShadingFragments : public A8xMetric {
public:
  A8xPercentTimeShadingFragments(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentTimeShadingVertices : public A8xMetric {
public:
  A8xPercentTimeShadingVertices(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentTimeCompute : public A8xMetric {
public:
  A8xPercentTimeCompute(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentShaderALUCapacityUtilized : public A8xMetric {
public:
  A8xPercentShaderALUCapacityUtilized(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentKernelALUCapacityUtilized : public A8xMetric {
public:
  A8xPercentKernelALUCapacityUtilized(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentTimeALUsWorking : public A8xMetric {
public:
  A8xPercentTimeALUsWorking(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentTimeEFUsWorking : public A8xMetric {
public:
  A8xPercentTimeEFUsWorking(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentNearestFiltered : public A8xMetric {
public:
  A8xPercentNearestFiltered(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentLinearFiltered : public A8xMetric {
public:
  A8xPercentLinearFiltered(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentAnisotropicFiltered : public A8xMetric {
public:
  A8xPercentAnisotropicFiltered(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentNonBaseLevelTextures : public A8xMetric {
public:
  A8xPercentNonBaseLevelTextures(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentTexturePipesBusy : public A8xMetric {
public:
  A8xPercentTexturePipesBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentWaveContextOccupancy : public A8xMetric {
public:
  A8xPercentWaveContextOccupancy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentRTUBusy : public A8xMetric {
public:
  A8xPercentRTUBusy(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xRTURayBoxIntersectionsPerInstruction : public A8xMetric {
public:
  A8xRTURayBoxIntersectionsPerInstruction(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xRTURayTriangleIntersectionsPerInstruction : public A8xMetric {
public:
  A8xRTURayTriangleIntersectionsPerInstruction(int device_id,
                                               double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xAvgBVHFetchLatencyCycles : public A8xMetric {
public:
  A8xAvgBVHFetchLatencyCycles(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Memory Stats

class A8xReadTotalBW : public A8xMetric {
public:
  A8xReadTotalBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xWriteTotalBW : public A8xMetric {
public:
  A8xWriteTotalBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xTextureMemoryReadBW : public A8xMetric {
public:
  A8xTextureMemoryReadBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xUBWCTextureMemoryReadBW : public A8xMetric {
public:
  A8xUBWCTextureMemoryReadBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xVertexMemoryRead : public A8xMetric {
public:
  A8xVertexMemoryRead(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xSPMemoryRead : public A8xMetric {
public:
  A8xSPMemoryRead(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xAvgBytesPerFragment : public A8xMetric {
public:
  A8xAvgBytesPerFragment(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xAvgBytesPerVertex : public A8xMetric {
public:
  A8xAvgBytesPerVertex(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xVisStreamWrites : public A8xMetric {
public:
  A8xVisStreamWrites(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xAvgMemoryLatencyCycles : public A8xMetric {
public:
  A8xAvgMemoryLatencyCycles(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Preemption

class A8xPreemptionsPerSecond : public A8xMetric {
public:
  A8xPreemptionsPerSecond(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xAvgPreemptionDelay : public A8xMetric {
public:
  A8xAvgPreemptionDelay(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xAvgPreemptionSaveTime : public A8xMetric {
public:
  A8xAvgPreemptionSaveTime(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xAvgPreemptionRestoreTime : public A8xMetric {
public:
  A8xAvgPreemptionRestoreTime(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

// ---- GPU Compute

class A8xPercentComputeKernelLoadCycles : public A8xMetric {
public:
  A8xPercentComputeKernelLoadCycles(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentGlobalBufferReadL2Hit : public A8xMetric {
public:
  A8xPercentGlobalBufferReadL2Hit(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentGlobalBufferWriteL2Hit : public A8xMetric {
public:
  A8xPercentGlobalBufferWriteL2Hit(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentImageReadL2Hit : public A8xMetric {
public:
  A8xPercentImageReadL2Hit(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xLocalMemoryAtomicInstructions : public A8xMetric {
public:
  A8xLocalMemoryAtomicInstructions(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xGlobalMemoryAtomicInstructions : public A8xMetric {
public:
  A8xGlobalMemoryAtomicInstructions(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xLocalMemoryLoadInstructions : public A8xMetric {
public:
  A8xLocalMemoryLoadInstructions(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xGlobalMemoryLoadInstructions : public A8xMetric {
public:
  A8xGlobalMemoryLoadInstructions(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xLocalMemoryStoreInstructions : public A8xMetric {
public:
  A8xLocalMemoryStoreInstructions(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xGlobalMemoryStoreInstructions : public A8xMetric {
public:
  A8xGlobalMemoryStoreInstructions(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xAvgLoadStoreInstructionsPerCycle : public A8xMetric {
public:
  A8xAvgLoadStoreInstructionsPerCycle(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xLoadStoreUtilization : public A8xMetric {
public:
  A8xLoadStoreUtilization(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xPercentL1Hit : public A8xMetric {
public:
  A8xPercentL1Hit(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xBytesDataWriteRequested : public A8xMetric {
public:
  A8xBytesDataWriteRequested(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xBytesDataActuallyWritten : public A8xMetric {
public:
  A8xBytesDataActuallyWritten(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xGlobalBufferDataReadRequestBW : public A8xMetric {
public:
  A8xGlobalBufferDataReadRequestBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xGlobalImageDataReadRequestBW : public A8xMetric {
public:
  A8xGlobalImageDataReadRequestBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xGlobalBufferDataReadBW : public A8xMetric {
public:
  A8xGlobalBufferDataReadBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xGlobalImageUncompressedDataReadBW : public A8xMetric {
public:
  A8xGlobalImageUncompressedDataReadBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

class A8xGlobalImageCompressedDataReadBW : public A8xMetric {
public:
  A8xGlobalImageCompressedDataReadBW(int device_id, double max_frequency);
  bool get_computed_value(double &value, double timespan) override;
};

#endif // HAPPY_ANDROID_DAEMON_KGSL_AXX_METRICS_H
