#include "kgsl_axx_metrics.h"
#include "../../log.h"
#include "adreno_counter_registry.h"

A6xPercentBusy::A6xPercentBusy(int device_id, double max_frequency)
    : A6xMetric(
          "% Busy",
          "Percentage utilization of the GPU at the current clock rate.\n"
          "This metric can provide you with a sense of how much time the GPU "
          "could be performing more work but is not. For a ty"
          "pical game / fullscreen application scenario you would want this "
          "value to be 100%.",
          "%", device_id, max_frequency) {
  add_required_countable("RBBM", 6);
  add_required_countable("CP", 0);
}

bool A6xPercentBusy::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("RBBM", 6, v3) || !read_countable("CP", 0, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A6xClocksPerSecond::A6xClocksPerSecond(int device_id, double max_frequency)
    : A6xMetric("Clocks / Second", "Number of GPU clocks per second.", "Hz",
                device_id, max_frequency) {
  add_required_countable("CP", 0);
}

bool A6xClocksPerSecond::get_computed_value(double &value, double timespan) {
  double v1;
  if (!read_countable("CP", 0, v1)) {
    return false;
  }
  value = v1 / timespan;
  return true;
}

A6xGPUPercentUtilization::A6xGPUPercentUtilization(int device_id,
                                                   double max_frequency)
    : A6xMetric("GPU % Utilization",
                "Percentage utilization of the GPU based on the maximum clock "
                "rate.\n"
                "Note the actual maximum clock rate for this GPU could not be "
                "queried, "
                "so a default value for the GPU will be use"
                "d. This may result in slightly inaccurate metric values.",
                "%", device_id, max_frequency) {
  add_required_countable("RBBM", 6);
}

bool A6xGPUPercentUtilization::get_computed_value(double &value,
                                                  double timespan) {
  double v3;
  if (!read_countable("RBBM", 6, v3)) {
    return false;
  }
  value = percent(v3 / (timespan * max_frequency_));
  return true;
}

A6xPercentCPOverhead::A6xPercentCPOverhead(int device_id, double max_frequency)
    : A6xMetric("% CP Overhead",
                "Percentage of time that CP is busy and the GPU is idle.", "%",
                device_id, max_frequency) {
  add_required_countable("CP", 0);
  add_required_countable("CP", 1);
}

bool A6xPercentCPOverhead::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("CP", 0, v3) || !read_countable("CP", 1, v4)) {
    return false;
  }
  value = percent(v4 / v3);
  return true;
}

double CSWTCH_249[] = {1.0, 2.0, 1.0, 1.0, 2.0, 2.0, 2.0, 2.0, 2.0, 2.0,
                       2.0, 2.0, 2.0, 2.0, 2.0, 2.0, 2.0, 2.0, 2.0, 2.0};

A6xGpuPercentBusBusy::A6xGpuPercentBusBusy(int device_id, double max_frequency)
    : A6xMetric("GPU % Bus Busy",
                "Approximate Percentage of time the GPU's bus to system "
                "memoryis busy.",
                "%", device_id, max_frequency) {
  add_required_countable("RBBM", 6);
  add_required_countable("UCHE", 1);
  add_required_countable(4);
}

bool A6xGpuPercentBusBusy::get_computed_value(double &value, double timespan) {
  double v3, v4, v5;
  if (!read_countable("RBBM", 6, v3) || !read_countable("UCHE", 1, v4) ||
      !read_countable(4, v5)) {
    return false;
  }
  double v6 = 0.0;
  if (device_id_ - 1 <= 0x1C) {
    v6 = CSWTCH_249[device_id_ - 1];
  }
  double v7 = (v5 + v4) / v6 / v3;
  if (v7 <= 1.0) {
    value = percent(v7);
  } else {
    value = 100.0;
  }
  return true;
}

A6xPercentVertexFetchStall::A6xPercentVertexFetchStall(int device_id,
                                                       double max_frequency)
    : A6xMetric(
          "% Vertex Fetch Stall",
          "Percentage of clock cycles where the GPU cannot make any more "
          "requests for vertex data.\n"
          "A high value for this metric implies the GPU cannot get vertex "
          "data from memory fast enough, and rendering performan"
          "ce may be negatively affected.",
          "%", device_id, max_frequency) {
  add_required_countable("PC", 2);
  add_required_countable("RBBM", 6);
}

bool A6xPercentVertexFetchStall::get_computed_value(double &value,
                                                    double timespan) {
  double v3, v4;
  if (!read_countable("PC", 2, v3) || !read_countable("RBBM", 6, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A6xPercentTextureFetchStall::A6xPercentTextureFetchStall(int device_id,
                                                         double max_frequency)
    : A6xMetric("% Texture Fetch Stall",
                "Percentage of clock cycles where the shader processors cannot "
                "make any more requests for texture data.\n"
                "A high value for this metric implies the shaders cannot get "
                "texture data from the texture pipe (L1, L2 cache or memo"
                "ry) fast enough, and rendering performance may be negatively "
                "affected.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 4);
  add_required_countable("RBBM", 6);
}

bool A6xPercentTextureFetchStall::get_computed_value(double &value,
                                                     double timespan) {
  double v3, v4;
  if (!read_countable("SP", 4, v3) || !read_countable("RBBM", 6, v4)) {
    return false;
  }
  double v5 = v3 / numTexturePipes();
  value = percent(v5 / v4);
  return true;
}

A6xL1TextureCacheMissPerPixel::A6xL1TextureCacheMissPerPixel(
    int device_id, double max_frequency)
    : A6xMetric(
          "L1 Texture Cache Miss Per Pixel",
          "Average number of Texture L1 cache misses per pixel.\n"
          "Lower values for this metric imply better memory coherency. If "
          "this value is high, consider using compressed texture"
          "s, reducing texture usage, etc.",
          "/px", device_id, max_frequency) {
  add_required_countable("TP", 7);
  add_required_countable(5);
}

bool A6xL1TextureCacheMissPerPixel::get_computed_value(double &value,
                                                       double timespan) {
  double v3, v4;
  if (!read_countable("TP", 7, v3) || !read_countable(5, v4)) {
    return false;
  }
  value = v3 / v4;
  return true;
}

A6xPercentTextureL1Miss::A6xPercentTextureL1Miss(int device_id,
                                                 double max_frequency)
    : A6xMetric(
          "% Texture L1 Miss",
          "Number of L1 texture cache misses divided by L1 texture cache "
          "requests.\n"
          "This metric does not consider how many texture requests are made "
          "per time period (like the '% GPU L1 Texture cache m"
          "iss' metric), but is simple miss to request ratio.",
          "%", device_id, max_frequency) {
  add_required_countable("TP", 7);
  add_required_countable("TP", 6);
}

bool A6xPercentTextureL1Miss::get_computed_value(double &value,
                                                 double timespan) {
  double v3, v4;
  if (!read_countable("TP", 7, v3) || !read_countable("TP", 6, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A6xPercentTextureL2Miss::A6xPercentTextureL2Miss(int device_id,
                                                 double max_frequency)
    : A6xMetric(
          "% Texture L2 Miss",
          "Number of L2 texture cache misses divided by L2 texture cache "
          "requests.\n"
          "This metric does not consider how many texture requests are made "
          "per time period, but is simple miss to request ratio.",
          "%", device_id, max_frequency) {
  add_required_countable("UCHE", 4);
  add_required_countable("UCHE", 9);
}

bool A6xPercentTextureL2Miss::get_computed_value(double &value,
                                                 double timespan) {
  double v3, v4;
  if (!read_countable("UCHE", 4, v3) || !read_countable("UCHE", 9, v4)) {
    return false;
  }
  value = percent(v3 * 32.0 / (v4 * 16.0));
  return true;
}

A6xPercentStalledonSystemMemory::A6xPercentStalledonSystemMemory(
    int device_id, double max_frequency)
    : A6xMetric("% Stalled on System Memory",
                "Percentage of cycles the L2 cache is stalled waiting "
                "for data from system memory.",
                "%", device_id, max_frequency) {
  add_required_countable("UCHE", 1);
  add_required_countable("RBBM", 6);
}

bool A6xPercentStalledonSystemMemory::get_computed_value(double &value,
                                                         double timespan) {
  double v3, v4;
  if (!read_countable("UCHE", 1, v3) || !read_countable("RBBM", 6, v4)) {
    return false;
  }
  double v5 = 0.0;
  if ((unsigned int)(device_id_ - 1) <= 0x1C) {
    v5 = CSWTCH_249[device_id_ - 1];
  }
  value = percent(v3 / v5 / v4);
  return true;
}

A6xPercentICacheMiss::A6xPercentICacheMiss(int device_id, double max_frequency)
    : A6xMetric("% Instruction Cache Miss",
                "Number of L1 instruction cache misses divided by L1 "
                "instruction cache requests.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 51);
  add_required_countable("SP", 52);
}

bool A6xPercentICacheMiss::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("SP", 51, v3) || !read_countable("SP", 52, v4)) {
    return false;
  }
  value = percent(v4 / v3);
  return true;
}

A6xPreclippedPolygonsPerSecond::A6xPreclippedPolygonsPerSecond(
    int device_id, double max_frequency)
    : A6xMetric("Pre-clipped Polygons/Second",
                "Number of polygons submitted to the GPU, per second, before "
                "any hardware clipping.",
                "/s", device_id, max_frequency) {
  add_required_countable("TSE", 6);
}

bool A6xPreclippedPolygonsPerSecond::get_computed_value(double &value,
                                                        double timespan) {
  double v3;
  if (!read_countable("TSE", 6, v3)) {
    return false;
  }
  value = v3 / timespan;
  return true;
}

A6xPercentPrimsTriviallyRejected::A6xPercentPrimsTriviallyRejected(
    int device_id, double max_frequency)
    : A6xMetric("% Prims Trivially Rejected",
                "Percentage of primitives that are trivially rejected.\n"
                "A primitive can be trivially rejected if it is outside the "
                "visible region of the render surface.  These primitives a"
                "re ignored by the rasterizer.",
                "%", device_id, max_frequency) {
  add_required_countable("TSE", 8);
  add_required_countable("TSE", 6);
}

bool A6xPercentPrimsTriviallyRejected::get_computed_value(double &value,
                                                          double timespan) {
  double v3, v4;
  if (!read_countable("TSE", 8, v3) || !read_countable("TSE", 6, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A6xPercentPrimsClipped::A6xPercentPrimsClipped(int device_id,
                                               double max_frequency)
    : A6xMetric(
          "% Prims Clipped",
          "Percentage of primitives clipped by the GPU (where new primitives "
          "are generated).\n"
          "For a primitive to be clipped, it has to have a visible portion "
          "inside the viewport but extend outside the 'guardban"
          "d' - an area that surrounds the viewport and significantly "
          "reduces the number of primitives the hardware has to clip.",
          "%", device_id, max_frequency) {
  add_required_countable("TSE", 9);
  add_required_countable("TSE", 6);
}

bool A6xPercentPrimsClipped::get_computed_value(double &value,
                                                double timespan) {
  double v3, v4;
  if (!read_countable("TSE", 9, v3) || !read_countable("TSE", 6, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A6xAverageVerticesPerPolygon::A6xAverageVerticesPerPolygon(int device_id,
                                                           double max_frequency)
    : A6xMetric(
          "Average Vertices / Polygon",
          "Average number of vertices per polygon.\nThis will be around 3 "
          "for triangles, and close to 1 for triangle strips.",
          "", device_id, max_frequency) {
  add_required_countable("PC", 26);
  add_required_countable("TSE", 6);
}

bool A6xAverageVerticesPerPolygon::get_computed_value(double &value,
                                                      double timespan) {
  double v3, v4;
  if (!read_countable("PC", 26, v3) || !read_countable("TSE", 6, v4)) {
    return false;
  }
  value = v3 / v4;
  return true;
}

A6xReusedVerticesPerSecond::A6xReusedVerticesPerSecond(int device_id,
                                                       double max_frequency)
    : A6xMetric("Reused Vertices / Second",
                "Number of vertices used from the post-transform vertex "
                "buffer cache. A vertex may be used in multiple primitives; "
                "a high value for this metric (compared to number of "
                "vertices shaded) indicates good re-use of transformed "
                "vertices, reducing vertex shader workload.",
                "/s", device_id, max_frequency) {
  add_required_countable("PC", 20);
}

bool A6xReusedVerticesPerSecond::get_computed_value(double &value,
                                                    double timespan) {
  double v3;
  if (!read_countable("PC", 20, v3)) {
    return false;
  }
  value = v3 / timespan;
  return true;
}

A6xAveragePolygonArea::A6xAveragePolygonArea(int device_id,
                                             double max_frequency)
    : A6xMetric("Average Polygon Area",
                "Average number of pixels per polygon.\n"
                "Adreno's binning architecture will count a primitive "
                "for each 'bin' it covers, so this metric may not "
                "exactly match expectations.",
                "", device_id, max_frequency) {
  add_required_countable("TSE", 14);
  add_required_countable(5);
}

bool A6xAveragePolygonArea::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("TSE", 14, v3) || !read_countable(5, v4)) {
    return false;
  }
  value = v4 / v3;
  return true;
}

A6xPercentWaveContextOccupancy::A6xPercentWaveContextOccupancy(
    int device_id, double max_frequency)
    : A6xMetric("% Wave Context Occupancy",
                "Average percentage of wave context occupancy per cycle.", "%",
                device_id, max_frequency) {
  add_required_countable("SP", 8);
  add_required_countable("SP", 9);
}

bool A6xPercentWaveContextOccupancy::get_computed_value(double &value,
                                                        double timespan) {
  double v3, v4;
  if (!read_countable("SP", 8, v3) || !read_countable("SP", 9, v4)) {
    return false;
  }
  value = percent(v3 / v4 * 0.0625);
  return true;
}

A6xPercentShadersBusy::A6xPercentShadersBusy(int device_id,
                                             double max_frequency)
    : A6xMetric("% Shaders Busy",
                "Percentage of time that all Shader cores are busy.", "%",
                device_id, max_frequency) {
  add_required_countable("SP", 0);
  add_required_countable("TP", 0);
  add_required_countable("RBBM", 6);
}

bool A6xPercentShadersBusy::get_computed_value(double &value, double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0, v3) || !read_countable("TP", 0, v4) ||
      !read_countable("RBBM", 6, v5)) {
    return false;
  }
  double v6 = v3 / numShaderPipes();
  double v7 = numTexturePipes();
  if (v6 <= v4 / v7) {
    v6 = v4 / v7;
  }
  value = percent(v6 / v5);
  return true;
}

A6xPercentShadersStalled::A6xPercentShadersStalled(int device_id,
                                                   double max_frequency)
    : A6xMetric("% Shaders Stalled",
                "Percentage of time that all shader cores are idle "
                "with at least one active wave.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 7);
  add_required_countable("RBBM", 6);
}

bool A6xPercentShadersStalled::get_computed_value(double &value,
                                                  double timespan) {
  double v3, v4;
  if (!read_countable("SP", 7, v3) || !read_countable("RBBM", 6, v4)) {
    return false;
  }
  double v5 = v3 / numShaderPipes();
  value = percent(v5 / v4);
  return true;
}

A6xVerticesShadedPerSecond::A6xVerticesShadedPerSecond(int device_id,
                                                       double max_frequency)
    : A6xMetric(
          "Vertices Shaded / Second",
          "Number of vertices submitted to the shader engine, per second.",
          "/s", device_id, max_frequency) {
  add_required_countable("PC", 26);
}

bool A6xVerticesShadedPerSecond::get_computed_value(double &value,
                                                    double timespan) {
  double v3;
  if (!read_countable("PC", 26, v3)) {
    return false;
  }
  value = v3 / timespan;
  return true;
}

A6xFragmentsShadedPerSecond::A6xFragmentsShadedPerSecond(int device_id,
                                                         double max_frequency)
    : A6xMetric(
          "Fragments Shaded / Second",
          "Number of fragments submitted to the shader engine, per second.",
          "/s", device_id, max_frequency) {
  add_required_countable(5);
}

bool A6xFragmentsShadedPerSecond::get_computed_value(double &value,
                                                     double timespan) {
  double v3;
  if (!read_countable(5, v3)) {
    return false;
  }
  value = v3 / timespan;
  return true;
}

A6xVertexInstructionsPerSecond::A6xVertexInstructionsPerSecond(
    int device_id, double max_frequency)
    : A6xMetric(
          "Vertex Instructions / Second",
          "Total number of scalar vertex shader instructions issued, per "
          "second. Includes full precision ALU vertex instructions and EFU "
          "vertex instructions. Does not include medium precision "
          "instructions (since they are not used for vertex shaders). Does "
          "not include vertex fetch or texture fetch instructions.",
          "/s", device_id, max_frequency) {
  add_required_countable("SP", 34);
  add_required_countable("SP", 35);
}

bool A6xVertexInstructionsPerSecond::get_computed_value(double &value,
                                                        double timespan) {
  double v3, v4;
  if (!read_countable("SP", 34, v3) || !read_countable("SP", 35, v4)) {
    return false;
  }
  value = (v3 + v4) * 4.0 / timespan;
  return true;
}

A6xFragmentInstructionsPerSecond::A6xFragmentInstructionsPerSecond(
    int device_id, double max_frequency)
    : A6xMetric(
          "Fragment Instructions / Second",
          "Total number of fragment shader instructions issued, per second. "
          "Reported as full precision scalar ALU instructions - 2 medium "
          "precision instructions equal 1 full precision instruction. Also "
          "includes interpolation instructions (which are executed on the "
          "ALU hardware) and EFU (Elementary Function Unit) instructions. "
          "Does not include texture fetch instructions.",
          "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x27);
  add_required_countable("SP", 0x28);
  add_required_countable("SP", 0x29);
}

bool A6xFragmentInstructionsPerSecond::get_computed_value(double &value,
                                                          double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0x27, v3) || !read_countable("SP", 0x28, v4) ||
      !read_countable("SP", 0x29, v5)) {
    return false;
  }
  value = (v5 + v5 + (v3 + v4) * 4.0) / timespan;
  return true;
}

A6xFragmentALUInstructionsPerSec_Full::A6xFragmentALUInstructionsPerSec_Full(
    int device_id, double max_frequency)
    : A6xMetric("Fragment ALU Instructions / Sec (Full)",
                "Total number of full precision fragment shader instructions "
                "issued, per second. Does not include medium precision "
                "instructions or texture fetch instructions.",
                "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x28);
}

bool A6xFragmentALUInstructionsPerSec_Full::get_computed_value(
    double &value, double timespan) {
  double v3;
  if (!read_countable("SP", 0x28, v3)) {
    return false;
  }
  value = v3 * 4.0 / timespan;
  return true;
}

A6xFragmentALUInstructionsPerSec_Half::A6xFragmentALUInstructionsPerSec_Half(
    int device_id, double max_frequency)
    : A6xMetric("Fragment ALU Instructions / Sec (Half)",
                "Total number of half precision Scalar fragment shader "
                "instructions issued, per second. Does not include full "
                "precision instructions or texture fetch instructions.",
                "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x29);
}

bool A6xFragmentALUInstructionsPerSec_Half::get_computed_value(
    double &value, double timespan) {
  double v3;
  if (!read_countable("SP", 0x29, v3)) {
    return false;
  }
  value = v3 * 4.0 / timespan;
  return true;
}

A6xFragmentInterpolationInstructionsPerSecond::
    A6xFragmentInterpolationInstructionsPerSecond(int device_id,
                                                  double max_frequency)
    : A6xMetric("Fragment Interpolation Instructions / Second",
                "Total number of Scalar fragment shader Interpolation "
                "instructions issued, per second.",
                "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x2A);
}

bool A6xFragmentInterpolationInstructionsPerSecond::get_computed_value(
    double &value, double timespan) {
  double v3;
  if (!read_countable("SP", 0x2A, v3)) {
    return false;
  }
  value = v3 * 4.0 / timespan;
  return true;
}

A6xFragmentEFUInstructionsPerSecond::A6xFragmentEFUInstructionsPerSecond(
    int device_id, double max_frequency)
    : A6xMetric("Fragment EFU Instructions / Second",
                "Total number of Scalar fragment shader Elementary Function "
                "Unit (EFU) instructions issued, per second. These include "
                "math functions like sin, cos, pow, etc.",
                "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x27);
}

bool A6xFragmentEFUInstructionsPerSecond::get_computed_value(double &value,
                                                             double timespan) {
  double v3;
  if (!read_countable("SP", 0x27, v3)) {
    return false;
  }
  value = v3 * 4.0 / timespan;
  return true;
}

A6xTexturesPerVertex::A6xTexturesPerVertex(int device_id, double max_frequency)
    : A6xMetric("Textures / Vertex",
                "Average number of textures referenced per vertex.", "",
                device_id, max_frequency) {
  add_required_countable("PC", 26);
  add_required_countable("SP", 33);
}

bool A6xTexturesPerVertex::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("PC", 26, v3) || !read_countable("SP", 33, v4)) {
    return false;
  }
  value = v4 * 4.0 / v3;
  return true;
}

A6xTexturesPerFragment::A6xTexturesPerFragment(int device_id,
                                               double max_frequency)
    : A6xMetric("Textures / Fragment",
                "Average number of textures referenced per fragment.", "",
                device_id, max_frequency) {
  add_required_countable("SP", 0x21);
  add_required_countable("TP", 0xA);
  add_required_countable(5);
}

bool A6xTexturesPerFragment::get_computed_value(double &value,
                                                double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0x21, v3) || !read_countable("TP", 0xA, v4) ||
      !read_countable(5, v5)) {
    return false;
  }
  value = (v4 - v3 * 4.0) / v5;
  return true;
}

A6xALUPerVertex::A6xALUPerVertex(int device_id, double max_frequency)
    : A6xMetric(
          "ALU / Vertex",
          "Average number of vertex scalar shader ALU instructions issued "
          "per shaded vertex. Does not include fragment shader instructions.",
          "", device_id, max_frequency) {
  add_required_countable("PC", 0x1A);
  add_required_countable("SP", 0x23);
}

bool A6xALUPerVertex::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("PC", 0x1A, v3) || !read_countable("SP", 0x23, v4)) {
    return false;
  }
  value = v4 * 4.0 / v3;
  return true;
}

A6xALUPerFragment::A6xALUPerFragment(int device_id, double max_frequency)
    : A6xMetric("ALU / Fragment",
                "Average number of scalar fragment shader ALU instructions "
                "issued per shaded fragment, expressed as full precision "
                "ALUs (2 mediump = 1 fullp). Includes interpolation "
                "instruction. Does not include vertex shader instructions.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x28);
  add_required_countable("SP", 0x29);
  add_required_countable(0);
}

bool A6xALUPerFragment::get_computed_value(double &value, double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0x28, v3) || !read_countable("SP", 0x29, v4) ||
      !read_countable(0, v5)) {
    return false;
  }
  value = (v3 + v4 * 0.5) / v5;
  return true;
}

A6xEFUPerFragment::A6xEFUPerFragment(int device_id, double max_frequency)
    : A6xMetric("EFU / Fragment",
                "Average number of scalar fragment shader EFU "
                "instructions issued per shaded fragment.\n"
                "Does not include Vertex EFU instructions",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x27);
  add_required_countable(0);
}

bool A6xEFUPerFragment::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x27, v3) || !read_countable(0, v4)) {
    return false;
  }
  value = v3 / v4;
  return true;
}

A6xEFUPerVertex::A6xEFUPerVertex(int device_id, double max_frequency)
    : A6xMetric("EFU / Vertex",
                "Average number of scalar vertex shader EFU "
                "instructions issued per shaded vertex.\n"
                "Does not include fragment EFU instructions",
                "", device_id, max_frequency) {
  add_required_countable("PC", 26);
  add_required_countable("SP", 34);
}

bool A6xEFUPerVertex::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("PC", 26, v3) || !read_countable("SP", 34, v4)) {
    return false;
  }
  value = v4 * 4.0 / v3;
  return true;
}

A6xInterpolationInstructionsPerFragment::
    A6xInterpolationInstructionsPerFragment(int device_id, double max_frequency)
    : A6xMetric("Interpolation Instructions / Fragment",
                "Average number of barycentric interpolation scalar "
                "instructions issued per shaded fragment.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x2A);
  add_required_countable(0);
}

bool A6xInterpolationInstructionsPerFragment::get_computed_value(
    double &value, double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x2A, v3) || !read_countable(0, v4)) {
    return false;
  }
  value = v3 / v4;
  return true;
}

A6xPercentTimeShadingFragments::A6xPercentTimeShadingFragments(
    int device_id, double max_frequency)
    : A6xMetric("% Time Shading Fragments",
                "Amount of time spent shading fragments compared to the "
                "total time spent shading everything.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x4A);
  add_required_countable("SP", 0x4C);
  add_required_countable("SP", 0x4E);
}

bool A6xPercentTimeShadingFragments::get_computed_value(double &value,
                                                        double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0x4A, v3) || !read_countable("SP", 0x4C, v4) ||
      !read_countable("SP", 0x4E, v5)) {
    return false;
  }
  value = percent((v3 - v5) / (v4 + v3));
  return true;
}

A6xPercentTimeShadingVertices::A6xPercentTimeShadingVertices(
    int device_id, double max_frequency)
    : A6xMetric("% Time Shading Vertices",
                "Amount of time spent shading vertices compared to the total "
                "time spent shading everything.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x4A);
  add_required_countable("SP", 0x4C);
  add_required_countable("SP", 0x4E);
}

bool A6xPercentTimeShadingVertices::get_computed_value(double &value,
                                                       double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0x4A, v3) || !read_countable("SP", 0x4C, v4) ||
      !read_countable("SP", 0x4E, v5)) {
    return false;
  }
  value = percent(v4 / (v3 + v4));
  return true;
}

A6xPercentTimeCompute::A6xPercentTimeCompute(int device_id,
                                             double max_frequency)
    : A6xMetric("% Time Compute",
                "Amount of time spent in compute work compared to the total "
                "time spent shading everything.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x4A);
  add_required_countable("SP", 0x4C);
  add_required_countable("SP", 0x4E);
}

bool A6xPercentTimeCompute::get_computed_value(double &value, double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0x4A, v3) || !read_countable("SP", 0x4C, v4) ||
      !read_countable("SP", 0x4E, v5)) {
    return false;
  }
  value = percent(v5 / (v4 + v3));
  return true;
}

A6xPercentShaderALUCapacityUtilized::A6xPercentShaderALUCapacityUtilized(
    int device_id, double max_frequency)
    : A6xMetric(
          "% Shader ALU Capacity Utilized",
          "Percent of maximum shader capacity (ALU operations) utilized. For "
          "each cycle that the shaders are working, the average percentage "
          "of the total shader ALU capacity that is utilized for that cycle.",
          "%", device_id, max_frequency) {
  add_required_countable("SP", 0);
  add_required_countable("SP", 0x23);
  add_required_countable("SP", 0x28);
  add_required_countable("SP", 0x29);
}

bool A6xPercentShaderALUCapacityUtilized::get_computed_value(double &value,
                                                             double timespan) {
  // ida 逆向的代码不可读
  double d9, d10, d8, d0;
  if (!read_countable("SP", 0, d9) || !read_countable("SP", 0x23, d10) ||
      !read_countable("SP", 0x28, d8) || !read_countable("SP", 0x29, d0)) {
    return false;
  }
  // 数学运算
  d8 = d8 + d10;        // FADD D8, D8, D10
  double d2 = d0 * 4.0; // FMUL D2, D0, D1 (D1=4.0)
  d2 = d2 * 0.5;        // FMUL D2, D2, D3 (D3=0.5) => d0 * 2.0
  d2 = d8 * 4.0 + d2;   // FMADD D2, D8, D1, D2
  // 获取硬件参数
  double d3 = numShaderPipes();
  double d0_2 = numAluPerShaderPipe();
  // 最终计算
  double d1 = d0_2 * d3;            // FMUL D1, D0, D3
  d1 = d1 * d9;                     // FMUL D1, D1, D9
  double denominator = d1 / d3;     // FDIV D0, D1, D3
  double result = d2 / denominator; // FDIV D0, D2, D0

  value = percent(result);
  return true;
}

A6xPercentKernelALUCapacityUtilized::A6xPercentKernelALUCapacityUtilized(
    int device_id, double max_frequency)
    : A6xMetric(
          "% Kernel ALU Capacity Utilized",
          "Percent of maximum kernel capacity (ALU operations) utilized. For "
          "each cycle that the ALUs are working, the average percentage of "
          "the total ALU capacity that is utilized for that cycle.",
          "%", device_id, max_frequency) {
  add_required_countable("SP", 0);
  add_required_countable("SP", 0x28);
  add_required_countable("SP", 0x29);
}

bool A6xPercentKernelALUCapacityUtilized::get_computed_value(double &value,
                                                             double timespan) {
  double d8, d9, d0;
  if (!read_countable("SP", 0, d8) || !read_countable("SP", 0x28, d9) ||
      !read_countable("SP", 0x29, d0)) {
    return false;
  }

  // 数学运算: SP[0x28]*4.0 + SP[0x29]*2.0
  double numerator = d9 * 4.0 + d0 * 2.0;
  double denominator = numAluPerShaderPipe() * d8;

  double utilization = numerator / denominator;
  value = percent(utilization);
  return true;
}

A6xPercentTimeALUsWorking::A6xPercentTimeALUsWorking(int device_id,
                                                     double max_frequency)
    : A6xMetric("% Time ALUs Working",
                "Percentage of time the ALUs are working while the "
                "Shaders are busy.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0);
  add_required_countable("SP", 1);
}

bool A6xPercentTimeALUsWorking::get_computed_value(double &value,
                                                   double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0, v3) || !read_countable("SP", 1, v4)) {
    return false;
  }
  if (device_id_ == 17) {
    value = percent(v4 / 3.0 / v3);
    return true;
  }
  if ((unsigned int)device_id_ <= 0x11) {
    if (device_id_ == 1 || (unsigned int)(device_id_ - 3) <= 1) {
      value = percent(v4 / v3);
      return true;
    }
    value = percent(v4 * 0.5 / v3);
    return true;
  }
  if (device_id_ == 28) {
    value = percent(v4 / 3.0 / v3);
    return true;
  }
  value = percent(v4 * 0.5 / v3);
  return true;
}

A6xPercentTimeEFUsWorking::A6xPercentTimeEFUsWorking(int device_id,
                                                     double max_frequency)
    : A6xMetric("% Time EFUs Working",
                "Percentage of time the EFUs are working while the "
                "Shaders are busy.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0);
  add_required_countable("SP", 2);
}

bool A6xPercentTimeEFUsWorking::get_computed_value(double &value,
                                                   double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0, v3) || !read_countable("SP", 2, v4)) {
    return false;
  }
  double v5 = numEfuBlocksPerShaderPipe();
  value = percent(v4 / v3 / v5);
  return true;
}

A6xPercentNearestFiltered::A6xPercentNearestFiltered(int device_id,
                                                     double max_frequency)
    : A6xMetric(
          "% Nearest Filtered",
          "Percent of texels filtered using the 'Nearest' sampling method.",
          "%", device_id, max_frequency) {
  add_required_countable("TP", 25);
  add_required_countable("TP", 10);
}

bool A6xPercentNearestFiltered::get_computed_value(double &value,
                                                   double timespan) {
  double v3, v4;
  if (!read_countable("TP", 25, v3) || !read_countable("TP", 10, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A6xPercentLinearFiltered::A6xPercentLinearFiltered(int device_id,
                                                   double max_frequency)
    : A6xMetric(
          "% Linear Filtered",
          "Percent of texels filtered using the 'Linear' sampling method.", "%",
          device_id, max_frequency) {
  add_required_countable("TP", 26);
  add_required_countable("TP", 10);
}

bool A6xPercentLinearFiltered::get_computed_value(double &value,
                                                  double timespan) {
  double v3, v4;
  if (!read_countable("TP", 26, v3) || !read_countable("TP", 10, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A6xPercentAnisotropicFiltered::A6xPercentAnisotropicFiltered(
    int device_id, double max_frequency)
    : A6xMetric("% Anisotropic Filtered",
                "Percent of texels filtered using the 'Anisotropic' sampling "
                "method.",
                "%", device_id, max_frequency) {
  add_required_countable("TP", 28);
  add_required_countable("TP", 10);
}

bool A6xPercentAnisotropicFiltered::get_computed_value(double &value,
                                                       double timespan) {
  double v3, v4;
  if (!read_countable("TP", 28, v3) || !read_countable("TP", 10, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A6xPercentNonBaseLevelTextures::A6xPercentNonBaseLevelTextures(
    int device_id, double max_frequency)
    : A6xMetric("% Non-Base Level Textures",
                "Percent of texels coming from a non-base MIP level.", "%",
                device_id, max_frequency) {
  add_required_countable("TP", 10);
  add_required_countable("TP", 29);
}

bool A6xPercentNonBaseLevelTextures::get_computed_value(double &value,
                                                        double timespan) {
  double v3, v4;
  if (!read_countable("TP", 10, v3) || !read_countable("TP", 29, v4)) {
    return false;
  }
  value = percent((v3 - v4) / v3);
  return true;
}

A6xPercentTexturePipesBusy::A6xPercentTexturePipesBusy(int device_id,
                                                       double max_frequency)
    : A6xMetric("% Texture Pipes Busy",
                "Percentage of time that any texture pipe is busy.", "%",
                device_id, max_frequency) {
  add_required_countable("TP", 0);
  add_required_countable("RBBM", 6);
}

bool A6xPercentTexturePipesBusy::get_computed_value(double &value,
                                                    double timespan) {
  double v3, v4;
  if (!read_countable("TP", 0, v3) || !read_countable("RBBM", 6, v4)) {
    return false;
  }
  double v5 = v3 / numTexturePipes();
  value = percent(v5 / v4);
  return true;
}

A6xReadTotalBW::A6xReadTotalBW(int device_id, double max_frequency)
    : A6xMetric(
          "Read Total (Bytes/sec)",
          "Total number of bytes read by the GPU from memory, per second.",
          "bytes/s", device_id, max_frequency) {
  add_required_countable(2);
}

bool A6xReadTotalBW::get_computed_value(double &value, double timespan) {
  double countable = 0.0;
  if (!read_countable(2, countable)) {
    value = 0.0;
    return false;
  }
  double bytes_per_beat = 32.0;
  if (device_id_ - 1 >= 0x1D) {
    bytes_per_beat = 0.0;
  }
  value = countable * bytes_per_beat / timespan;
  return true;
}

A6xWriteTotalBW::A6xWriteTotalBW(int device_id, double max_frequency)
    : A6xMetric(
          "Write Total (Bytes/sec)",
          "Total number of bytes written by the GPU to memory, per second.",
          "bytes/s", device_id, max_frequency) {
  add_required_countable(3);
}

bool A6xWriteTotalBW::get_computed_value(double &value, double timespan) {
  double countable = 0.0;
  if (!read_countable(3, countable)) {
    value = 0.0;
    return false;
  }
  double bytes_per_beat = 32.0;
  if (device_id_ - 1 >= 0x1D) {
    bytes_per_beat = 0.0;
  }
  value = countable * bytes_per_beat / timespan;
  return true;
}

A6xTextureMemoryReadBW_BytesPerSecond::A6xTextureMemoryReadBW_BytesPerSecond(
    int device_id, double max_frequency)
    : A6xMetric("Texture Memory Read BW (Bytes/Second)",
                "Bytes of texture data read from memory per second. Includes "
                "bytes of platform compressed texture data read from memory.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 4);
  add_required_countable("CMP", 7);
}

bool A6xTextureMemoryReadBW_BytesPerSecond::get_computed_value(
    double &value, double timespan) {
  double v4, v5;
  if (!read_countable("UCHE", 4, v4) || !read_countable("CMP", 7, v5)) {
    return false;
  }
  value = (v4 + v5) / timespan * 32.0;
  return true;
}

A6xUBWCTextureMemoryReadBW_BytesPerSecond::
    A6xUBWCTextureMemoryReadBW_BytesPerSecond(int device_id,
                                              double max_frequency)
    : A6xMetric("UBWC Texture Memory Read BW (Bytes/Second)",
                "Bytes of UBWC compressed texture data read from memory per "
                "second.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("CMP", 7);
}

bool A6xUBWCTextureMemoryReadBW_BytesPerSecond::get_computed_value(
    double &value, double timespan) {
  double v3;
  if (!read_countable("CMP", 7, v3)) {
    return false;
  }
  value = v3 / timespan * 32.0;
  return true;
}

A6xVertexMemoryRead_BytesPerSecond::A6xVertexMemoryRead_BytesPerSecond(
    int device_id, double max_frequency)
    : A6xMetric("Vertex Memory Read (Bytes/Second)",
                "Bytes of vertex data read from memory per second.", "bytes/s",
                device_id, max_frequency) {
  add_required_countable("UCHE", 5);
}

bool A6xVertexMemoryRead_BytesPerSecond::get_computed_value(double &value,
                                                            double timespan) {
  double v3;
  if (!read_countable("UCHE", 5, v3)) {
    return false;
  }
  value = v3 / timespan * 32.0;
  return true;
}

A6xSPMemoryRead_BytesPerSecond::A6xSPMemoryRead_BytesPerSecond(
    int device_id, double max_frequency)
    : A6xMetric("SP Memory Read (Bytes/Second)",
                "Bytes of data read from memory by the Shader Processors, "
                "per second.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 8);
}

bool A6xSPMemoryRead_BytesPerSecond::get_computed_value(double &value,
                                                        double timespan) {
  double v3;
  if (!read_countable("UCHE", 8, v3)) {
    return false;
  }
  value = v3 / timespan * 32.0;
  return true;
}

A6xAvgBytesPerFragment::A6xAvgBytesPerFragment(int device_id,
                                               double max_frequency)
    : A6xMetric("Avg Bytes / Fragment",
                "Average number of bytes transferred from main memory "
                "for each fragment.",
                "", device_id, max_frequency) {
  add_required_countable("UCHE", 4);
  add_required_countable(5);
}

bool A6xAvgBytesPerFragment::get_computed_value(double &value,
                                                double timespan) {
  double v3, v4;
  if (!read_countable("UCHE", 4, v3) || !read_countable(5, v4)) {
    return false;
  }
  value = v3 * 32.0 / v4;
  return true;
}

A6xAvgBytesPerVertex::A6xAvgBytesPerVertex(int device_id, double max_frequency)
    : A6xMetric("Avg Bytes / Vertex",
                "Average number of bytes transferred from main memory "
                "for each vertex.",
                "", device_id, max_frequency) {
  add_required_countable("UCHE", 5);
  add_required_countable("PC", 26);
}

bool A6xAvgBytesPerVertex::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("UCHE", 5, v3) || !read_countable("PC", 26, v4)) {
    return false;
  }
  value = v3 * 32.0 / v4;
  return true;
}

A6xVisStreamWrites_BytesPersec::A6xVisStreamWrites_BytesPersec(
    int device_id, double max_frequency)
    : A6xMetric("VisStream Writes (Bytes/sec)",
                "Total number of bytes written by the Visibility Stream "
                "Compressors to memory, per second.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 17);
}

bool A6xVisStreamWrites_BytesPersec::get_computed_value(double &value,
                                                        double timespan) {
  double v3;
  if (!read_countable("UCHE", 17, v3)) {
    return false;
  }
  value = v3 / timespan * 16.0;
  return true;
}

A6xAvgMemoryLatencyCycles::A6xAvgMemoryLatencyCycles(int device_id,
                                                     double max_frequency)
    : A6xMetric("Avg Memory Latency Cycles",
                "Average number of GPU cycles taken to fetch memory into the "
                "L2 cache from system memory.",
                "cycles", device_id, max_frequency) {
  add_required_countable("UCHE", 2);
  add_required_countable("UCHE", 3);
  add_required_countable("UCHE", 34);
  add_required_countable("UCHE", 35);
}

bool A6xAvgMemoryLatencyCycles::get_computed_value(double &value,
                                                   double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("UCHE", 2, v3) || !read_countable("UCHE", 3, v4) ||
      !read_countable("UCHE", 34, v5) || !read_countable("UCHE", 35, v6)) {
    return false;
  }
  value = (v3 + v6) / (v4 + v5);
  return true;
}

A6xPreemptionsPerSecond::A6xPreemptionsPerSecond(int device_id,
                                                 double max_frequency)
    : A6xMetric("Preemptions / Second",
                "The number of GPU preemptions that occurred, per second.",
                "/s", device_id, max_frequency) {
  add_required_countable("CP", 3);
}

bool A6xPreemptionsPerSecond::get_computed_value(double &value,
                                                 double timespan) {
  double v3;
  if (!read_countable("CP", 3, v3)) {
    return false;
  }
  value = v3 * 0.5 / timespan;
  return true;
}

A6xAvgPreemptionDelay::A6xAvgPreemptionDelay(int device_id,
                                             double max_frequency)
    : A6xMetric("Avg Preemption Delay",
                "Average time (us) from the preemption request to preemption "
                "start.",
                "us", device_id, max_frequency) {
  add_required_countable("CP", 4);
  add_required_countable("CP", 3);
  add_required_countable("CP", 0);
  add_required_countable("ALWAYSON", 0);
}

bool A6xAvgPreemptionDelay::get_computed_value(double &value, double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("CP", 4, v3) || !read_countable("CP", 3, v4) ||
      !read_countable("CP", 0, v5) || !read_countable("ALWAYSON", 0, v6)) {
    return false;
  }
  if (v4 <= 0.0) {
    value = 0.0;
    return true;
  }
  value = (v3 + v3) / v4 / (v5 / 1000.0 / (v6 / 19200.0));
  return true;
}

A6xAvgPreemptionSaveTime::A6xAvgPreemptionSaveTime(int device_id,
                                                   double max_frequency)
    : A6xMetric("Avg Preemption Save Time",
                "Average time (us) to save state for preemption.", "us",
                device_id, max_frequency) {
  add_required_countable("CP", 5);
  add_required_countable("CP", 3);
  add_required_countable("CP", 0);
  add_required_countable("ALWAYSON", 0);
}

bool A6xAvgPreemptionSaveTime::get_computed_value(double &value,
                                                  double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("CP", 5, v3) || !read_countable("CP", 3, v4) ||
      !read_countable("CP", 0, v5) || !read_countable("ALWAYSON", 0, v6)) {
    return false;
  }
  if (v4 <= 0.0) {
    value = 0.0;
    return true;
  }
  value = (v3 + v3) / v4 / (v5 / 1000.0 / (v6 / 19200.0));
  return true;
}

A6xAvgPreemptionRestoreTime::A6xAvgPreemptionRestoreTime(int device_id,
                                                         double max_frequency)
    : A6xMetric("Avg Preemption Restore Time",
                "Average time (us) to restore preemption state.", "us",
                device_id, max_frequency) {
  add_required_countable("CP", 6);
  add_required_countable("CP", 3);
  add_required_countable("CP", 0);
  add_required_countable("ALWAYSON", 0);
}

bool A6xAvgPreemptionRestoreTime::get_computed_value(double &value,
                                                     double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("CP", 6, v3) || !read_countable("CP", 3, v4) ||
      !read_countable("CP", 0, v5) || !read_countable("ALWAYSON", 0, v6)) {
    return false;
  }
  if (v4 <= 0.0) {
    value = 0.0;
    return true;
  }
  value = (v3 + v3) / v4 / (v5 / 1000.0 / (v6 / 19200.0));
  return true;
}

A6xPercentComputeKernelLoadCycles::A6xPercentComputeKernelLoadCycles(
    int device_id, double max_frequency)
    : A6xMetric("% Kernel Load Cycles",
                "Percentage of cycles used for a compute kernel loading; "
                "excludes execution cycles.",
                "%", device_id, max_frequency) {
  add_required_countable("CP", 0);
  add_required_countable("SP", 0);
  add_required_countable("RBBM", 6);
}

bool A6xPercentComputeKernelLoadCycles::get_computed_value(double &value,
                                                           double timespan) {
  double v3, v4, v5;
  if (!read_countable("CP", 0, v3) || !read_countable("SP", 0, v4) ||
      !read_countable("RBBM", 6, v5)) {
    return false;
  }
  double v6 = numShaderPipes();
  value = percent((v5 - v4 / v6) / v3);
  return true;
}

A6xPercentGlobalBufferReadL2Hit::A6xPercentGlobalBufferReadL2Hit(
    int device_id, double max_frequency)
    : A6xMetric("% Global Buffer Read L2 Hit", "", "%", device_id,
                max_frequency) {
  add_required_countable("UCHE", 8);
  add_required_countable("UCHE", 0xD);
}

bool A6xPercentGlobalBufferReadL2Hit::get_computed_value(double &value,
                                                         double timespan) {
  double v3, v4;
  if (!read_countable("UCHE", 8, v3) || !read_countable("UCHE", 0xD, v4)) {
    return false;
  }
  if (v3 >= v4 * 2) {
    value = 0.0;
    return true;
  }
  value = percent(1.0 - v3 / (v4 * 2));
  return true;
}

A6xPercentGlobalBufferWriteL2Hit::A6xPercentGlobalBufferWriteL2Hit(
    int device_id, double max_frequency)
    : A6xMetric("% Global Buffer Write L2 Hit", "", "%", device_id,
                max_frequency) {
  add_required_countable("UCHE", 0x12);
  add_required_countable("UCHE", 0xF);
}

bool A6xPercentGlobalBufferWriteL2Hit::get_computed_value(double &value,
                                                          double timespan) {
  double v3, v4;
  if (!read_countable("UCHE", 0x12, v3) || !read_countable("UCHE", 0xF, v4)) {
    return false;
  }
  if (v3 >= v4) {
    value = 0.0;
    return true;
  }
  value = percent(1.0 - v3 / v4);
  return true;
}

A6xPercentImageReadL2Hit::A6xPercentImageReadL2Hit(int device_id,
                                                   double max_frequency)
    : A6xMetric(
          "% Image Read L2 Hit",
          "Percentage of total image read requests that were fulfilled by L2 "
          "cache hit which is populated by looking at the num"
          "ber of read requests that were forwarded to VBIF to read from the "
          "system memory.",
          "%", device_id, max_frequency) {
  add_required_countable("UCHE", 4);
  add_required_countable("UCHE", 9);
}

bool A6xPercentImageReadL2Hit::get_computed_value(double &value,
                                                  double timespan) {
  double v3, v4;
  if (!read_countable("UCHE", 4, v3) || !read_countable("UCHE", 9, v4)) {
    return false;
  }
  if (v3 >= v4 * 2) {
    value = 0.0;
    return true;
  }
  value = percent(1.0 - v3 / (v4 * 2));
  return true;
}

A6xLocalMemoryAtomicInstructions::A6xLocalMemoryAtomicInstructions(
    int device_id, double max_frequency)
    : A6xMetric("Local Memory Atomic Instructions",
                "Number of Local Memory Atomic Instructions executed "
                "by SP during a given sample period.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x1D);
}

bool A6xLocalMemoryAtomicInstructions::get_computed_value(double &value,
                                                          double timespan) {
  double v2;
  if (!read_countable("SP", 0x1D, v2)) {
    return false;
  }
  value = v2 * 4.0;
  return true;
}

A6xGlobalMemoryAtomicInstructions::A6xGlobalMemoryAtomicInstructions(
    int device_id, double max_frequency)
    : A6xMetric("Global Memory Atomic Instructions",
                "Number of Global Memory Atomic Instructions executed "
                "by SP during a given sample period.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x20);
}

bool A6xGlobalMemoryAtomicInstructions::get_computed_value(double &value,
                                                           double timespan) {
  double v2;
  if (!read_countable("SP", 0x20, v2)) {
    return false;
  }
  value = v2 * 4.0;
  return true;
}

A6xLocalMemoryLoadInstructions::A6xLocalMemoryLoadInstructions(
    int device_id, double max_frequency)
    : A6xMetric("Local Memory Load Instructions",
                "Number of Local Memory Load Instructions executed by "
                "SP during a given sample period.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x1B);
}

bool A6xLocalMemoryLoadInstructions::get_computed_value(double &value,
                                                        double timespan) {
  double v2;
  if (!read_countable("SP", 0x1B, v2)) {
    return false;
  }
  value = v2 * 4.0;
  return true;
}

A6xGlobalMemoryLoadInstructions::A6xGlobalMemoryLoadInstructions(
    int device_id, double max_frequency)
    : A6xMetric("Global Memory Load Instructions",
                "Number of Global Memory Load Instructions executed "
                "by SP during a given sample period.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x1E);
}

bool A6xGlobalMemoryLoadInstructions::get_computed_value(double &value,
                                                         double timespan) {
  double v2;
  if (!read_countable("SP", 0x1E, v2)) {
    return false;
  }
  value = v2 * 4.0;
  return true;
}

A6xLocalMemoryStoreInstructions::A6xLocalMemoryStoreInstructions(
    int device_id, double max_frequency)
    : A6xMetric("Local Memory Store Instructions",
                "Number of Local Memory Store Instructions executed "
                "by SP during a given sample period.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x1C);
}

bool A6xLocalMemoryStoreInstructions::get_computed_value(double &value,
                                                         double timespan) {
  double v2;
  if (!read_countable("SP", 0x1C, v2)) {
    return false;
  }
  value = v2 * 4.0;
  return true;
}

A6xGlobalMemoryStoreInstructions::A6xGlobalMemoryStoreInstructions(
    int device_id, double max_frequency)
    : A6xMetric("Global Memory Store Instructions",
                "Number of Global Memory Store Instructions executed "
                "by SP during a given sample period.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x1F);
}

bool A6xGlobalMemoryStoreInstructions::get_computed_value(double &value,
                                                          double timespan) {
  double v2;
  if (!read_countable("SP", 0x1F, v2)) {
    return false;
  }
  value = v2 * 4.0;
  return true;
}

A6xAvgLoadStoreInstructionsPerCycle::A6xAvgLoadStoreInstructionsPerCycle(
    int device_id, double max_frequency)
    : A6xMetric("Avg Load-Store Instructions Per Cycle",
                "Number of average Load-Store instructions per cycle.", "",
                device_id, max_frequency) {
  add_required_countable("SP", 0x1B);
  add_required_countable("SP", 0x1C);
  add_required_countable("SP", 0x1E);
  add_required_countable("SP", 0x1F);
  add_required_countable("SP", 0);
}

bool A6xAvgLoadStoreInstructionsPerCycle::get_computed_value(double &value,
                                                             double timespan) {
  double v3, v4, v5, v6, v7;
  if (!read_countable("SP", 0x1B, v3) || !read_countable("SP", 0x1C, v4) ||
      !read_countable("SP", 0x1E, v5) || !read_countable("SP", 0x1F, v6) ||
      !read_countable("SP", 0, v7)) {
    return false;
  }
  value = (v3 + v4 + v5 + v6) * 4.0 / v7;
  return true;
}

A6xLoadStoreUtilization::A6xLoadStoreUtilization(int device_id,
                                                 double max_frequency)
    : A6xMetric("Load-Store Utilization",
                "Percentage of the Load-Store unit is utilized "
                "compared to theoretical Load/Store throughput.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x3F);
  add_required_countable("SP", 0);
}

bool A6xLoadStoreUtilization::get_computed_value(double &value,
                                                 double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x3F, v3) || !read_countable("SP", 0, v4)) {
    return false;
  }
  if (device_id_ == 17) {
    value = percent(v3 / v4 / 3.0);
    return true;
  }
  if ((unsigned int)device_id_ <= 0x11) {
    if (device_id_ == 1 || (unsigned int)(device_id_ - 3) <= 1) {
      value = percent(v3 / v4);
      return true;
    }
    value = percent(v3 / v4 * 0.5);
    return true;
  }
  if (device_id_ == 28) {
    value = percent(v3 / v4 / 3.0);
    return true;
  }
  value = percent(v3 / v4 * 0.5);
  return true;
}

A6xPercentL1Hit::A6xPercentL1Hit(int device_id, double max_frequency)
    : A6xMetric("% L1 Hit",
                "Percentage of L1 texture cache requests that were hits.", "%",
                device_id, max_frequency) {
  add_required_countable("TP", 6);
  add_required_countable("TP", 7);
}

bool A6xPercentL1Hit::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("TP", 6, v3) || !read_countable("TP", 7, v4)) {
    return false;
  }
  value = percent((v3 - v4) / v3);
  return true;
}

A6xBytesDataWriteRequested::A6xBytesDataWriteRequested(int device_id,
                                                       double max_frequency)
    : A6xMetric("Bytes Data Write Requested",
                "Number of bytes requested to be written by the GPU.", "bytes",
                device_id, max_frequency) {
  add_required_countable("UCHE", 0xF);
}

bool A6xBytesDataWriteRequested::get_computed_value(double &value,
                                                    double timespan) {
  double v2;
  if (!read_countable("UCHE", 0xF, v2)) {
    return false;
  }
  value = v2 * 16.0;
  return true;
}

A6xBytesDataActuallyWritten::A6xBytesDataActuallyWritten(int device_id,
                                                         double max_frequency)
    : A6xMetric("Bytes Data Actually Written",
                "Number of bytes requested to be written by the GPU", "bytes",
                device_id, max_frequency) {
  add_required_countable("UCHE", 0x12);
}

bool A6xBytesDataActuallyWritten::get_computed_value(double &value,
                                                     double timespan) {
  double v2;
  if (!read_countable("UCHE", 0x12, v2)) {
    return false;
  }
  value = v2 * 64.0;
  return true;
}

A6xGlobalBufferDataReadRequestBW::A6xGlobalBufferDataReadRequestBW(
    int device_id, double max_frequency)
    : A6xMetric("Global Buffer Data Read Request BW (Bytes/sec)",
                "Number of bytes of global buffer read requests, made by a "
                "compute kernel to the L2 cache, per second.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 0xD);
}

bool A6xGlobalBufferDataReadRequestBW::get_computed_value(double &value,
                                                          double timespan) {
  double v2;
  if (!read_countable("UCHE", 0xD, v2)) {
    return false;
  }
  value = v2 * 16.0 / timespan;
  return true;
}

A6xGlobalImageDataReadRequestBW::A6xGlobalImageDataReadRequestBW(
    int device_id, double max_frequency)
    : A6xMetric("Global Image Data Read Request BW (Bytes/sec)",
                "Number of bytes of image buffer read requests, made by a "
                "compute kernel to the L2 cache, per second.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 9);
}

bool A6xGlobalImageDataReadRequestBW::get_computed_value(double &value,
                                                         double timespan) {
  double v2;
  if (!read_countable("UCHE", 9, v2)) {
    return false;
  }
  value = v2 * 16.0 / timespan;
  return true;
}

A6xGlobalBufferDataReadBW::A6xGlobalBufferDataReadBW(int device_id,
                                                     double max_frequency)
    : A6xMetric("Global Buffer Data Read BW (Bytes/sec)",
                "Number of bytes of global buffer data read in by the GPU, "
                "per second from the system memory (when the data is not "
                "found in L2 cache).",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 8);
}

bool A6xGlobalBufferDataReadBW::get_computed_value(double &value,
                                                   double timespan) {
  double v2;
  if (!read_countable("UCHE", 8, v2)) {
    return false;
  }
  value = v2 * 32.0 / timespan;
  return true;
}

A6xGlobalImageUncompressedDataReadBW::A6xGlobalImageUncompressedDataReadBW(
    int device_id, double max_frequency)
    : A6xMetric("Global Image Uncompressed Data Read BW (Bytes/sec)",
                "Number of bytes of global Image data (uncompressed) read in "
                "by the GPU per second from the system memory (when the data "
                "is not found in L2 cache).",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 4);
}

bool A6xGlobalImageUncompressedDataReadBW::get_computed_value(double &value,
                                                              double timespan) {
  double v2;
  if (!read_countable("UCHE", 4, v2)) {
    return false;
  }
  value = v2 * 32.0 / timespan;
  return true;
}

A6xGlobalImageCompressedDataReadBW::A6xGlobalImageCompressedDataReadBW(
    int device_id, double max_frequency)
    : A6xMetric("Global Image Compressed Data Read BW (Bytes/sec)",
                "Number of bytes of global Image data (compressed) read in "
                "by the GPU per second from the system memory (when the data "
                "is not found in L2 cache).",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("CMP", 7);
}

bool A6xGlobalImageCompressedDataReadBW::get_computed_value(double &value,
                                                            double timespan) {
  double v2;
  if (!read_countable("CMP", 7, v2)) {
    return false;
  }
  value = v2 * 32.0 / timespan;
  return true;
}

// ------------------------------------A7v------------------------------------

A7vClocksPerSecond::A7vClocksPerSecond(int device_id, double max_frequency)
    : A7vMetric("Clocks / Second", "Number of GPU clocks per second.", "Hz",
                device_id, max_frequency) {
  add_required_countable("CP", 0);
}

bool A7vClocksPerSecond::get_computed_value(double &value, double timespan) {
  double v1;
  if (!read_countable("CP", 0, v1)) {
    return false;
  }
  value = v1 / timespan;
  return true;
}

A7vPercentBusy::A7vPercentBusy(int device_id, double max_frequency)
    : A7vMetric("% Busy",
                "Percentage utilization of the GPU at the current clock "
                "rate.",
                "%", device_id, max_frequency) {
  add_required_countable("RBBM", 6);
  add_required_countable("CP", 0);
}

bool A7vPercentBusy::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("RBBM", 6, v3) || !read_countable("CP", 0, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A7vGPUPercentUtilization::A7vGPUPercentUtilization(int device_id,
                                                   double max_frequency)
    : A7vMetric(
          "GPU % Utilization",
          "Percentage utilization of the GPU based on the maximum clock "
          "rate. Note the actual maximum clock rate for this GPU could not "
          "be queried, so a default value for the GPU will be used. This may "
          "result in slightly inaccurate metric values.",
          "%", device_id, max_frequency) {
  add_required_countable("RBBM", 6);
}

bool A7vGPUPercentUtilization::get_computed_value(double &value,
                                                  double timespan) {
  double v3;
  if (!read_countable("RBBM", 6, v3)) {
    return false;
  }
  value = percent(v3 / (timespan * max_frequency_));
  return true;
}

A7vPercentCPOverhead::A7vPercentCPOverhead(int device_id, double max_frequency)
    : A7vMetric("% CP Overhead",
                "Percentage of time that CP is busy and the GPU is idle.", "%",
                device_id, max_frequency) {
  add_required_countable("CP", 0);
  add_required_countable("CP", 1);
}

bool A7vPercentCPOverhead::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("CP", 0, v3) || !read_countable("CP", 1, v4)) {
    return false;
  }
  value = percent(v4 / v3);
  return true;
}

A7vGpuPercentBusBusy::A7vGpuPercentBusBusy(int device_id, double max_frequency)
    : A7vMetric("GPU % Bus Busy",
                "Approximate Percentage of time the GPU's bus to system "
                "memoryis busy.",
                "%", device_id, max_frequency) {
  add_required_countable("RBBM", 6);
  add_required_countable("CMP", 21);
  add_required_countable("FCHE", 0);
  add_required_countable("GBIF", 34);
  add_required_countable("GBIF", 35);
  add_required_countable("GBIF", 46);
  add_required_countable("GBIF", 47);
}

bool A7vGpuPercentBusBusy::get_computed_value(double &value, double timespan) {
  double v3, v4, v5, v6, v7, v8, v9;
  if (!read_countable("RBBM", 6, v3) || !read_countable("CMP", 21, v4) ||
      !read_countable("FCHE", 0, v5) || !read_countable("GBIF", 34, v6) ||
      !read_countable("GBIF", 35, v7) || !read_countable("GBIF", 46, v8) ||
      !read_countable("GBIF", 47, v9)) {
    return false;
  }
  double v10 = v4 + v5 + v6 + v7 + v8 + v9;
  if (device_id_ != 30) {
    v10 = v10 / 0.0;
  }
  if (v10 / v3 <= 1.0) {
    value = percent(v10 / v3);
  } else {
    value = 100.0;
  }
  return true;
}

A7vPercentVertexFetchStall::A7vPercentVertexFetchStall(int device_id,
                                                       double max_frequency)
    : A7vMetric("% Vertex Fetch Stall",
                "Percentage of clock cycles where the GPU cannot make "
                "any more requests for vertex data.",
                "%", device_id, max_frequency) {
  add_required_countable("PC", 2);
  add_required_countable("RBBM", 6);
}

bool A7vPercentVertexFetchStall::get_computed_value(double &value,
                                                    double timespan) {
  double v3, v4;
  if (!read_countable("PC", 2, v3) || !read_countable("RBBM", 6, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A7vPercentTextureFetchStall::A7vPercentTextureFetchStall(int device_id,
                                                         double max_frequency)
    : A7vMetric("% Texture Fetch Stall",
                "Percentage of clock cycles where shader processors "
                "cannot make any more requests for texture data.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 4);
  add_required_countable("RBBM", 6);
}

bool A7vPercentTextureFetchStall::get_computed_value(double &value,
                                                     double timespan) {
  double v3, v4;
  if (!read_countable("SP", 4, v3) || !read_countable("RBBM", 6, v4)) {
    return false;
  }
  if (device_id_ != 30) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A7vL1TextureCacheMissPerPixel::A7vL1TextureCacheMissPerPixel(
    int device_id, double max_frequency)
    : A7vMetric("L1 Texture Cache Miss Per Pixel",
                "Average number of Texture L1 cache misses per pixel.", "/px",
                device_id, max_frequency) {
  add_required_countable("HLSQ", 19);
  add_required_countable("TP", 7);
}

bool A7vL1TextureCacheMissPerPixel::get_computed_value(double &value,
                                                       double timespan) {

  double v3, v4;
  if (!read_countable("HLSQ", 19, v3) || !read_countable("TP", 7, v4)) {
    return false;
  }
  value = v4 / v3;
  return true;
}

A7vPercentTextureL1Miss::A7vPercentTextureL1Miss(int device_id,
                                                 double max_frequency)
    : A7vMetric("% Texture L1 Miss",
                "Number of L1 texture cache misses divided by L1 "
                "texture cache requests.",
                "%", device_id, max_frequency) {
  add_required_countable("TP", 7);
  add_required_countable("TP", 6);
}

bool A7vPercentTextureL1Miss::get_computed_value(double &value,
                                                 double timespan) {
  double v3, v4;
  if (!read_countable("TP", 7, v3) || !read_countable("TP", 6, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A7vPercentTextureL2Miss::A7vPercentTextureL2Miss(int device_id,
                                                 double max_frequency)
    : A7vMetric("% Texture L2 Miss",
                "Number of L2 texture cache misses divided by L2 "
                "texture cache requests.",
                "%", device_id, max_frequency) {
  add_required_countable("MHUB", 12);
  add_required_countable("GLC", 6);
}

bool A7vPercentTextureL2Miss::get_computed_value(double &value,
                                                 double timespan) {
  double v3, v4;
  if (!read_countable("MHUB", 12, v3) || !read_countable("GLC", 6, v4)) {
    return false;
  }
  value = percent(v3 * 32.0 / (v4 * 16.0));
  return true;
}

A7vPercentStalledonSystemMemory::A7vPercentStalledonSystemMemory(
    int device_id, double max_frequency)
    : A7vMetric("% Stalled on System Memory",
                "Percentage of cycles the L2 cache is stalled waiting for "
                "data from system memory.",
                "%", device_id, max_frequency) {
  add_required_countable("CMP", 21);
  add_required_countable("FCHE", 0);
  add_required_countable("RBBM", 6);
}

bool A7vPercentStalledonSystemMemory::get_computed_value(double &value,
                                                         double timespan) {
  double v3, v4, v5;
  if (!read_countable("CMP", 21, v3) || !read_countable("FCHE", 0, v4) ||
      !read_countable("RBBM", 6, v5)) {
    return false;
  }
  double v6 = v3 + v4;
  if (device_id_ != 30) {
    return false;
  }
  value = percent(v6 / v5);
  return true;
}

A7vPreclippedPolygonsPerSecond::A7vPreclippedPolygonsPerSecond(
    int device_id, double max_frequency)
    : A7vMetric("Pre-clipped Polygons/Second",
                "Number of polygons submitted to the GPU, per second, "
                "before any hardware clipping.",
                "/s", device_id, max_frequency) {
  add_required_countable("TSE", 6);
}

bool A7vPreclippedPolygonsPerSecond::get_computed_value(double &value,
                                                        double timespan) {
  double v3;
  if (!read_countable("TSE", 6, v3)) {
    return false;
  }
  value = v3 / timespan;
  return true;
}

A7vPercentPrimsTriviallyRejected::A7vPercentPrimsTriviallyRejected(
    int device_id, double max_frequency)
    : A7vMetric("% Prims Trivially Rejected",
                "Percentage of primitives that are trivially rejected.", "%",
                device_id, max_frequency) {
  add_required_countable("TSE", 8);
  add_required_countable("TSE", 6);
}

bool A7vPercentPrimsTriviallyRejected::get_computed_value(double &value,
                                                          double timespan) {
  double v3, v4;
  if (!read_countable("TSE", 8, v3) || !read_countable("TSE", 6, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A7vPercentPrimsClipped::A7vPercentPrimsClipped(int device_id,
                                               double max_frequency)
    : A7vMetric("% Prims Clipped",
                "Percentage of primitives clipped by the GPU (where "
                "new primitives are "
                "generated)",
                "%", device_id, max_frequency) {
  add_required_countable("TSE", 9);
  add_required_countable("TSE", 6);
}

bool A7vPercentPrimsClipped::get_computed_value(double &value,
                                                double timespan) {
  double v3, v4;
  if (!read_countable("TSE", 9, v3) || !read_countable("TSE", 6, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A7vAverageVerticesPerPolygon::A7vAverageVerticesPerPolygon(int device_id,
                                                           double max_frequency)
    : A7vMetric("Average Vertices / Polygon",
                "Average number of vertices per polygon.\nThis will "
                "be around 3 for triangles, and close to 1 for "
                "triangle strips.",
                "", device_id, max_frequency) {
  add_required_countable("PC", 26);
  add_required_countable("TSE", 6);
}

bool A7vAverageVerticesPerPolygon::get_computed_value(double &value,
                                                      double timespan) {
  double v3, v4;
  if (!read_countable("PC", 26, v3) || !read_countable("TSE", 6, v4)) {
    return false;
  }
  value = v3 / v4;
  return true;
}

A7vReusedVerticesPerSecond::A7vReusedVerticesPerSecond(int device_id,
                                                       double max_frequency)
    : A7vMetric("Reused Vertices / Second",
                "Number of vertices used from the post-transform "
                "vertex buffer cache.\n"
                "A vertex may be used in multiple primitives; a high "
                "value for this "
                "metric (compared to number of vertices shaded) in"
                "dicates good re-use of transformed vertices, "
                "reducing vertex shader "
                "workload.",
                "/s", device_id, max_frequency) {
  add_required_countable("PC", 20);
}

bool A7vReusedVerticesPerSecond::get_computed_value(double &value,
                                                    double timespan) {
  double v3;
  if (!read_countable("PC", 20, v3)) {
    return false;
  }
  value = v3 / timespan;
  return true;
}

A7vAveragePolygonArea::A7vAveragePolygonArea(int device_id,
                                             double max_frequency)
    : A7vMetric("Average Polygon Area",
                "Average number of pixels per polygon.\n"
                "Adreno's binning architecture will count a primitive for each "
                "'bin' it "
                "covers, so this metric may not exactly match expectations.",
                "", device_id, max_frequency) {
  add_required_countable("HLSQ", 19);
  add_required_countable("TSE", 14);
}

bool A7vAveragePolygonArea::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("HLSQ", 19, v3) || !read_countable("TSE", 14, v4)) {
    return false;
  }
  value = v3 / v4;
  return true;
}

A7vPercentShadersBusy::A7vPercentShadersBusy(int device_id,
                                             double max_frequency)
    : A7vMetric("% Shaders Busy",
                "Percentage of time that all Shader cores are busy.", "%",
                device_id, max_frequency) {
  add_required_countable("SP", 0);
  add_required_countable("TP", 0);
  add_required_countable("RBBM", 6);
}

bool A7vPercentShadersBusy::get_computed_value(double &value, double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0, v3) || !read_countable("TP", 0, v4) ||
      !read_countable("RBBM", 6, v5)) {
    return false;
  }
  if (device_id_ != 30) {
    return false;
  }
  if (v4 >= v3) {
    v3 = v4;
  }
  value = percent(v3 / v5);
  return true;
}

A7vPercentShadersStalled::A7vPercentShadersStalled(int device_id,
                                                   double max_frequency)
    : A7vMetric("% Shaders Stalled",
                "Percentage of time all shader cores are idle with "
                "at least one active wave.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 7);
  add_required_countable("RBBM", 6);
}

bool A7vPercentShadersStalled::get_computed_value(double &value,
                                                  double timespan) {
  double v3, v4;
  if (!read_countable("SP", 7, v3) || !read_countable("RBBM", 6, v4)) {
    return false;
  }
  if (device_id_ != 30) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A7vVerticesShadedPerSecond::A7vVerticesShadedPerSecond(int device_id,
                                                       double max_frequency)
    : A7vMetric(
          "Vertices Shaded / Second",
          "Number of vertices submitted to the shader engine, per second.",
          "/s", device_id, max_frequency) {
  add_required_countable("PC", 26);
}

bool A7vVerticesShadedPerSecond::get_computed_value(double &value,
                                                    double timespan) {
  double v3;
  if (!read_countable("PC", 26, v3)) {
    return false;
  }
  value = v3 / timespan;
  return true;
}

A7vFragmentsShadedPerSecond::A7vFragmentsShadedPerSecond(int device_id,
                                                         double max_frequency)
    : A7vMetric(
          "Fragments Shaded / Second",
          "Number of fragments submitted to the shader engine, per second.",
          "/s", device_id, max_frequency) {
  add_required_countable("HLSQ", 19);
}

bool A7vFragmentsShadedPerSecond::get_computed_value(double &value,
                                                     double timespan) {
  double v3;
  if (!read_countable("HLSQ", 19, v3)) {
    return false;
  }
  value = v3 / timespan;
  return true;
}

A7vVertexInstructionsPerSecond::A7vVertexInstructionsPerSecond(
    int device_id, double max_frequency)
    : A7vMetric(
          "Vertex Instructions / Second",
          "Total number of scalar vertex shader instructions issued, per "
          "second. Includes full precision ALU vertex instructions and EFU "
          "vertex instructions. Does not include medium precision "
          "instructions (since they are not used for vertex shaders). Does "
          "not include vertex fetch or texture fetch instructions.",
          "/s", device_id, max_frequency) {
  add_required_countable("SP", 34);
  add_required_countable("SP", 35);
}

bool A7vVertexInstructionsPerSecond::get_computed_value(double &value,
                                                        double timespan) {
  double v3, v4;
  if (!read_countable("SP", 34, v3) || !read_countable("SP", 35, v4)) {
    return false;
  }
  value = (v3 + v4) * 4.0 / timespan;
  return true;
}

A7vFragmentInstructionsPerSecond::A7vFragmentInstructionsPerSecond(
    int device_id, double max_frequency)
    : A7vMetric(
          "Fragment Instructions / Second",
          "Total number of fragment shader instructions issued, per second. "
          "Reported as full precision scalar ALU instructions - 2 medium "
          "precision instructions equal 1 full precision instruction. Also "
          "includes interpolation instructions (which are executed on the "
          "ALU hardware) and EFU (Elementary Function Unit) instructions. "
          "Does not include texture fetch instructions.",
          "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x27);
  add_required_countable("SP", 0x28);
  add_required_countable("SP", 0x29);
}

bool A7vFragmentInstructionsPerSecond::get_computed_value(double &value,
                                                          double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0x27, v3) || !read_countable("SP", 0x28, v4) ||
      !read_countable("SP", 0x29, v5)) {
    return false;
  }
  value = (v5 + v5 + (v3 + v4) * 4.0) / timespan;
  return true;
}

A7vFragmentALUInstructionsPerSec_Full::A7vFragmentALUInstructionsPerSec_Full(
    int device_id, double max_frequency)
    : A7vMetric("Fragment ALU Instructions / Sec (Full)",
                "Total number of full precision fragment shader "
                "instructions issued, per second.\n"
                "Does not include medium precision instructions or "
                "texture fetch instructions.",
                "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x28);
}

bool A7vFragmentALUInstructionsPerSec_Full::get_computed_value(
    double &value, double timespan) {
  double v3;
  if (!read_countable("SP", 0x28, v3)) {
    return false;
  }
  value = v3 * 4.0 / timespan;
  return true;
}

A7vFragmentALUInstructionsPerSec_Half::A7vFragmentALUInstructionsPerSec_Half(
    int device_id, double max_frequency)
    : A7vMetric("Fragment ALU Instructions / Sec (Half)",
                "Total number of half precision Scalar fragment shader "
                "instructions issued, per second.\n"
                "Does not include full precision instructions or texture "
                "fetch instructions.",
                "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x29);
}

bool A7vFragmentALUInstructionsPerSec_Half::get_computed_value(
    double &value, double timespan) {
  double v3;
  if (!read_countable("SP", 0x29, v3)) {
    return false;
  }
  value = v3 * 4.0 / timespan;
  return true;
}

A7vFragmentInterpolationInstructionsPerSecond::
    A7vFragmentInterpolationInstructionsPerSecond(int device_id,
                                                  double max_frequency)
    : A7vMetric("Fragment Interpolation Instructions / Second",
                "Total number of Scalar fragment shader Interpolation "
                "instructions issued, per second.",
                "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x2A);
}

bool A7vFragmentInterpolationInstructionsPerSecond::get_computed_value(
    double &value, double timespan) {
  double v3;
  if (!read_countable("SP", 0x2A, v3)) {
    return false;
  }
  value = v3 * 4.0 / timespan;
  return true;
}

A7vFragmentEFUInstructionsPerSecond::A7vFragmentEFUInstructionsPerSecond(
    int device_id, double max_frequency)
    : A7vMetric("Fragment EFU Instructions / Second",
                "Total number of Scalar fragment shader Elementary "
                "Function Unit (EFU) instructions issued, per second.\n"
                "These include math functions like sin, cos, pow, etc.",
                "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x27);
}

bool A7vFragmentEFUInstructionsPerSecond::get_computed_value(double &value,
                                                             double timespan) {
  double v3;
  if (!read_countable("SP", 0x27, v3)) {
    return false;
  }
  value = v3 * 4.0 / timespan;
  return true;
}

A7vTexturesPerVertex::A7vTexturesPerVertex(int device_id, double max_frequency)
    : A7vMetric("Textures / Vertex",
                "Average number of textures referenced per vertex.", "",
                device_id, max_frequency) {
  add_required_countable("PC", 26);
  add_required_countable("SP", 33);
}

bool A7vTexturesPerVertex::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("PC", 26, v3) || !read_countable("SP", 33, v4)) {
    return false;
  }
  value = v4 * 4.0 / v3;
  return true;
}

A7vTexturesPerFragment::A7vTexturesPerFragment(int device_id,
                                               double max_frequency)
    : A7vMetric("Textures / Fragment",
                "Average number of textures referenced per fragment.", "",
                device_id, max_frequency) {
  add_required_countable("SP", 0x21);
  add_required_countable("TP", 0xA);
  add_required_countable("HLSQ", 0x13);
}

bool A7vTexturesPerFragment::get_computed_value(double &value,
                                                double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0x21, v3) || !read_countable("TP", 0xA, v4) ||
      !read_countable("HLSQ", 0x13, v5)) {
    return false;
  }
  value = (v4 - v3 * 4.0) / v5;
  return true;
}

A7vALUPerVertex::A7vALUPerVertex(int device_id, double max_frequency)
    : A7vMetric("ALU / Vertex",
                "Average number of vertex scalar shader ALU instructions "
                "issued per shaded vertex.\n"
                "Does not include fragment shader instructions.",
                "", device_id, max_frequency) {
  add_required_countable("PC", 0x1A);
  add_required_countable("SP", 0x23);
}

bool A7vALUPerVertex::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("PC", 0x1A, v3) || !read_countable("SP", 0x23, v4)) {
    return false;
  }
  value = v4 * 4.0 / v3;
  return true;
}

A7vALUPerFragment::A7vALUPerFragment(int device_id, double max_frequency)
    : A7vMetric("ALU / Fragment",
                "Average number of scalar fragment shader ALU instructions "
                "issued per shaded fragment, expressed as full precision "
                "ALUs (2 mediump = 1 fullp). Includes interpolation "
                "instruction. Does not include vertex shader instructions.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x28);
  add_required_countable("SP", 0x29);
  add_required_countable("HLSQ", 8);
}

bool A7vALUPerFragment::get_computed_value(double &value, double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0x28, v3) || !read_countable("SP", 0x29, v4) ||
      !read_countable("HLSQ", 8, v5)) {
    return false;
  }
  value = (v3 + v4 * 0.5) / v5;
  return true;
}

A7vEFUPerFragment::A7vEFUPerFragment(int device_id, double max_frequency)
    : A7vMetric("EFU / Fragment",
                "Average number of scalar fragment shader EFU "
                "instructions issued per shaded fragment.\n"
                "Does not include Vertex EFU instructions",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x27);
  add_required_countable("HLSQ", 8);
}

bool A7vEFUPerFragment::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x27, v3) || !read_countable("HLSQ", 8, v4)) {
    return false;
  }
  value = v3 / v4;
  return true;
}

A7vEFUPerVertex::A7vEFUPerVertex(int device_id, double max_frequency)
    : A7vMetric("EFU / Vertex",
                "Average number of scalar vertex shader EFU instructions "
                "issued per shaded vertex.\n"
                "Does not include fragment EFU instructions",
                "", device_id, max_frequency) {
  add_required_countable("PC", 26);
  add_required_countable("SP", 34);
}

bool A7vEFUPerVertex::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("PC", 26, v3) || !read_countable("SP", 34, v4)) {
    return false;
  }
  value = v4 * 4.0 / v3;
  return true;
}

A7vInterpolationInstructionsPerFragment::
    A7vInterpolationInstructionsPerFragment(int device_id, double max_frequency)
    : A7vMetric("Interpolation Instructions / Fragment",
                "Average number of barycentric interpolation scalar "
                "instructions issued per shaded fragment.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x2A);
  add_required_countable("HLSQ", 8);
}

bool A7vInterpolationInstructionsPerFragment::get_computed_value(
    double &value, double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x2A, v3) || !read_countable("HLSQ", 8, v4)) {
    return false;
  }
  value = v3 / v4;
  return true;
}

A7vPercentTimeShadingFragments::A7vPercentTimeShadingFragments(
    int device_id, double max_frequency)
    : A7vMetric("% Time Shading Fragments",
                "Amount of time spent shading fragments compared to the "
                "total time spent shading everything.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x4A);
  add_required_countable("SP", 0x4C);
  add_required_countable("SP", 0x4E);
}

bool A7vPercentTimeShadingFragments::get_computed_value(double &value,
                                                        double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0x4A, v3) || !read_countable("SP", 0x4C, v4) ||
      !read_countable("SP", 0x4E, v5)) {
    return false;
  }
  value = percent((v3 - v5) / (v4 + v3));
  return true;
}

A7vPercentTimeShadingVertices::A7vPercentTimeShadingVertices(
    int device_id, double max_frequency)
    : A7vMetric("% Time Shading Vertices",
                "Amount of time spent shading vertices compared to the total "
                "time spent shading everything.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x4A);
  add_required_countable("SP", 0x4C);
  add_required_countable("SP", 0x4E);
}

bool A7vPercentTimeShadingVertices::get_computed_value(double &value,
                                                       double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0x4A, v3) || !read_countable("SP", 0x4C, v4) ||
      !read_countable("SP", 0x4E, v5)) {
    return false;
  }
  value = percent(v4 / (v3 + v4));
  return true;
}

A7vPercentTimeCompute::A7vPercentTimeCompute(int device_id,
                                             double max_frequency)
    : A7vMetric("% Time Compute",
                "Amount of time spent in compute work compared to the total "
                "time spent shading everything.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x4A);
  add_required_countable("SP", 0x4C);
  add_required_countable("SP", 0x4E);
}

bool A7vPercentTimeCompute::get_computed_value(double &value, double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0x4A, v3) || !read_countable("SP", 0x4C, v4) ||
      !read_countable("SP", 0x4E, v5)) {
    return false;
  }
  value = percent(v5 / (v4 + v3));
  return true;
}

A7vPercentShaderALUCapacityUtilized::A7vPercentShaderALUCapacityUtilized(
    int device_id, double max_frequency)
    : A7vMetric(
          "% Shader ALU Capacity Utilized",
          "Percent of maximum shader capacity (ALU operations) utilized. For "
          "each cycle that the shaders are working, the average percentage "
          "of the total shader ALU capacity that is utilized for that cycle.",
          "%", device_id, max_frequency) {
  add_required_countable("SP", 0);
  add_required_countable("SP", 0x23);
  add_required_countable("SP", 0x28);
  add_required_countable("SP", 0x29);
}

bool A7vPercentShaderALUCapacityUtilized::get_computed_value(double &value,
                                                             double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("SP", 0, v3) || !read_countable("SP", 0x23, v4) ||
      !read_countable("SP", 0x28, v5) || !read_countable("SP", 0x29, v6)) {
    return false;
  }
  double v7 = v5 * 4.0 + v4 * 4.0 + v6 * 2.0;
  if (device_id_ != 30) {
    return false;
  } else {
    v7 = v7 / (16.0 * v3);
  }
  value = percent(v7);
  return true;
}

A7vPercentTimeALUsWorking::A7vPercentTimeALUsWorking(int device_id,
                                                     double max_frequency)
    : A7vMetric("% Time ALUs Working",
                "Percentage of time the ALUs are working while the "
                "Shaders are busy.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0);
  add_required_countable("SP", 1);
}

bool A7vPercentTimeALUsWorking::get_computed_value(double &value,
                                                   double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0, v3) || !read_countable("SP", 1, v4)) {
    return false;
  }
  value = percent(v4 / v3);
  return true;
}

A7vPercentTimeEFUsWorking::A7vPercentTimeEFUsWorking(int device_id,
                                                     double max_frequency)
    : A7vMetric("% Time EFUs Working",
                "Percentage of time the EFUs are working while the "
                "Shaders are busy.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0);
  add_required_countable("SP", 2);
}

bool A7vPercentTimeEFUsWorking::get_computed_value(double &value,
                                                   double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0, v3) || !read_countable("SP", 2, v4)) {
    return false;
  }
  value = percent(v4 / v3);
  return true;
}

A7vPercentNearestFiltered::A7vPercentNearestFiltered(int device_id,
                                                     double max_frequency)
    : A7vMetric(
          "% Nearest Filtered",
          "Percent of texels filtered using the 'Nearest' sampling method.",
          "%", device_id, max_frequency) {
  add_required_countable("TP", 25);
  add_required_countable("TP", 10);
}

bool A7vPercentNearestFiltered::get_computed_value(double &value,
                                                   double timespan) {
  double v3, v4;
  if (!read_countable("TP", 25, v3) || !read_countable("TP", 10, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A7vPercentLinearFiltered::A7vPercentLinearFiltered(int device_id,
                                                   double max_frequency)
    : A7vMetric(
          "% Linear Filtered",
          "Percent of texels filtered using the 'Linear' sampling method.", "%",
          device_id, max_frequency) {
  add_required_countable("TP", 26);
  add_required_countable("TP", 10);
}

bool A7vPercentLinearFiltered::get_computed_value(double &value,
                                                  double timespan) {
  double v3, v4;
  if (!read_countable("TP", 26, v3) || !read_countable("TP", 10, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A7vPercentAnisotropicFiltered::A7vPercentAnisotropicFiltered(
    int device_id, double max_frequency)
    : A7vMetric("% Anisotropic Filtered",
                "Percent of texels filtered using the 'Anisotropic' "
                "sampling method.",
                "%", device_id, max_frequency) {
  add_required_countable("TP", 28);
  add_required_countable("TP", 10);
}

bool A7vPercentAnisotropicFiltered::get_computed_value(double &value,
                                                       double timespan) {
  double v3, v4;
  if (!read_countable("TP", 28, v3) || !read_countable("TP", 10, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A7vPercentNonBaseLevelTextures::A7vPercentNonBaseLevelTextures(
    int device_id, double max_frequency)
    : A7vMetric("% Non-Base Level Textures",
                "Percent of texels coming from a non-base MIP level.", "%",
                device_id, max_frequency) {
  add_required_countable("TP", 10);
  add_required_countable("TP", 29);
}

bool A7vPercentNonBaseLevelTextures::get_computed_value(double &value,
                                                        double timespan) {
  double v3, v4;
  if (!read_countable("TP", 10, v3) || !read_countable("TP", 29, v4)) {
    return false;
  }
  value = percent((v3 - v4) / v3);
  return true;
}

A7vPercentTexturePipesBusy::A7vPercentTexturePipesBusy(int device_id,
                                                       double max_frequency)
    : A7vMetric("% Texture Pipes Busy",
                "Percentage of time any texture pipe is busy.", "%", device_id,
                max_frequency) {
  add_required_countable("TP", 0);
  add_required_countable("RBBM", 6);
}

bool A7vPercentTexturePipesBusy::get_computed_value(double &value,
                                                    double timespan) {
  double v3, v4;
  if (!read_countable("TP", 0, v3) || !read_countable("RBBM", 6, v4)) {
    return false;
  }
  if (device_id_ != 30) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A7vReadTotalBW::A7vReadTotalBW(int device_id, double max_frequency)
    : A7vMetric(
          "Read Total (Bytes/sec)",
          "Total number of bytes read by the GPU from memory, per second.",
          "bytes/s", device_id, max_frequency) {
  add_required_countable("GBIF", 34);
  add_required_countable("GBIF", 35);
}

bool A7vReadTotalBW::get_computed_value(double &value, double timespan) {
  double read_beats_lo = 0.0;
  double read_beats_hi = 0.0;
  if (!read_countable("GBIF", 34, read_beats_lo) ||
      !read_countable("GBIF", 35, read_beats_hi)) {
    value = 0.0;
    return false;
  }

  double bytes_per_beat = 16.0;
  if (device_id_ != 30) {
    bytes_per_beat = 0.0;
  }

  value = (read_beats_lo + read_beats_hi) * bytes_per_beat / timespan;
  return true;
}

A7vWriteTotalBW::A7vWriteTotalBW(int device_id, double max_frequency)
    : A7vMetric(
          "Write Total (Bytes/sec)",
          "Total number of bytes written by the GPU to memory, per second.",
          "bytes/s", device_id, max_frequency) {
  add_required_countable("GBIF", 46);
  add_required_countable("GBIF", 47);
}

bool A7vWriteTotalBW::get_computed_value(double &value, double timespan) {
  double write_beats_lo = 0.0;
  double write_beats_hi = 0.0;
  if (!read_countable("GBIF", 46, write_beats_lo) ||
      !read_countable("GBIF", 47, write_beats_hi)) {
    value = 0.0;
    return false;
  }

  double bytes_per_beat = 16.0;
  if (device_id_ != 30) {
    bytes_per_beat = 0.0;
  }

  value = (write_beats_lo + write_beats_hi) * bytes_per_beat / timespan;
  return true;
}

A7vTextureMemoryReadBW::A7vTextureMemoryReadBW(int device_id,
                                               double max_frequency)
    : A7vMetric("Texture Memory Read BW (Bytes/Second)",
                "Bytes of texture data read from memory per second.\n"
                "Includes bytes of platform compressed texture data "
                "read from memory.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("MHUB", 12);
  add_required_countable("MHUB", 5);
}

bool A7vTextureMemoryReadBW::get_computed_value(double &value,
                                                double timespan) {
  double v4, v5;
  if (!read_countable("MHUB", 12, v4) || !read_countable("MHUB", 5, v5)) {
    return false;
  }
  value = (v4 + v5) / timespan * 32.0;
  return true;
}

A7vUBWCTextureMemoryReadBW::A7vUBWCTextureMemoryReadBW(int device_id,
                                                       double max_frequency)
    : A7vMetric("UBWC Texture Memory Read BW (Bytes/Second)",
                "Bytes of UBWC compressed texture data read from memory "
                "per second.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("MHUB", 5);
}

bool A7vUBWCTextureMemoryReadBW::get_computed_value(double &value,
                                                    double timespan) {
  double v3;
  if (!read_countable("MHUB", 5, v3)) {
    return false;
  }
  value = v3 / timespan * 32.0;
  return true;
}

A7vVertexMemoryRead::A7vVertexMemoryRead(int device_id, double max_frequency)
    : A7vMetric("Vertex Memory Read (Bytes/Second)",
                "Bytes of vertex data read from memory per second.", "bytes/s",
                device_id, max_frequency) {
  add_required_countable("MHUB", 13);
}

bool A7vVertexMemoryRead::get_computed_value(double &value, double timespan) {
  double v3;
  if (!read_countable("MHUB", 13, v3)) {
    return false;
  }
  value = v3 / timespan * 32.0;
  return true;
}

A7vSPMemoryRead::A7vSPMemoryRead(int device_id, double max_frequency)
    : A7vMetric("SP Memory Read (Bytes/Second)",
                "Bytes of data read from memory by the Shader "
                "Processors, per second.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("MHUB", 16);
}

bool A7vSPMemoryRead::get_computed_value(double &value, double timespan) {
  double v3;
  if (!read_countable("MHUB", 16, v3)) {
    return false;
  }
  value = v3 / timespan * 32.0;
  return true;
}

A7vAvgBytesPerFragment::A7vAvgBytesPerFragment(int device_id,
                                               double max_frequency)
    : A7vMetric("Avg Bytes / Fragment",
                "Average number of bytes transferred from main memory "
                "for each fragment.",
                "", device_id, max_frequency) {
  add_required_countable("MHUB", 12);
  add_required_countable("HLSQ", 19);
}

bool A7vAvgBytesPerFragment::get_computed_value(double &value,
                                                double timespan) {
  double v3, v4;
  if (!read_countable("MHUB", 12, v3) || !read_countable("HLSQ", 19, v4)) {
    return false;
  }
  value = v3 * 32.0 / v4;
  return true;
}

A7vAvgBytesPerVertex::A7vAvgBytesPerVertex(int device_id, double max_frequency)
    : A7vMetric("Avg Bytes / Vertex",
                "Average number of bytes transferred from main memory "
                "for each vertex.",
                "", device_id, max_frequency) {
  add_required_countable("MHUB", 13);
  add_required_countable("PC", 26);
}

bool A7vAvgBytesPerVertex::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("MHUB", 13, v3) || !read_countable("PC", 26, v4)) {
    return false;
  }
  value = v3 * 32.0 / v4;
  return true;
}

A7vVisStreamWrites::A7vVisStreamWrites(int device_id, double max_frequency)
    : A7vMetric("VisStream Writes (Bytes/sec)",
                "Total number of bytes written by the Visibility Stream "
                "Compressors to memory, per second.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("GLC", 15);
}

bool A7vVisStreamWrites::get_computed_value(double &value, double timespan) {
  double v3;
  if (!read_countable("GLC", 15, v3)) {
    return false;
  }
  value = v3 / timespan * 16.0;
  return true;
}

A7vAvgMemoryLatencyCycles::A7vAvgMemoryLatencyCycles(int device_id,
                                                     double max_frequency)
    : A7vMetric("Avg Memory Latency Cycles",
                "Average number of GPU cycles taken to fetch memory into "
                "the L2 cache from system memory.",
                "cycles", device_id, max_frequency) {
  add_required_countable("MHUB", 2);
  add_required_countable("MHUB", 3);
}

bool A7vAvgMemoryLatencyCycles::get_computed_value(double &value,
                                                   double timespan) {
  double v3, v4;
  if (!read_countable("MHUB", 2, v3) || !read_countable("MHUB", 3, v4)) {
    return false;
  }
  value = v3 / v4;
  return true;
}

A7vPreemptionsPerSecond::A7vPreemptionsPerSecond(int device_id,
                                                 double max_frequency)
    : A7vMetric("Preemptions / second",
                "The number of GPU preemptions that occurred, per second.", "",
                device_id, max_frequency) {
  add_required_countable("CP", 3);
}

bool A7vPreemptionsPerSecond::get_computed_value(double &value,
                                                 double timespan) {
  double v3;
  if (!read_countable("CP", 3, v3)) {
    return false;
  }
  value = v3 * 0.5 / timespan;
  return true;
}

A7vAvgPreemptionDelay::A7vAvgPreemptionDelay(int device_id,
                                             double max_frequency)
    : A7vMetric("Avg Preemption Delay",
                "Average time (us) from the preemption request to preemption "
                "start.",
                "us", device_id, max_frequency) {
  add_required_countable("CP", 4);
  add_required_countable("CP", 3);
  add_required_countable("CP", 0);
  add_required_countable("ALWAYSON", 0);
}

bool A7vAvgPreemptionDelay::get_computed_value(double &value, double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("CP", 4, v3) || !read_countable("CP", 3, v4) ||
      !read_countable("CP", 0, v5) || !read_countable("ALWAYSON", 0, v6)) {
    return false;
  }
  if (v4 <= 0.0) {
    value = 0.0;
    return true;
  }
  value = (v3 + v3) / v4 / (v5 / 1000.0 / (v6 / 19200.0));
  return true;
}

A7vAvgPreemptionSaveTime::A7vAvgPreemptionSaveTime(int device_id,
                                                   double max_frequency)
    : A7vMetric("Avg Preemption Save Time",
                "Average time (us) to save state for preemption.", "us",
                device_id, max_frequency) {
  add_required_countable("CP", 5);
  add_required_countable("CP", 3);
  add_required_countable("CP", 0);
  add_required_countable("ALWAYSON", 0);
}

bool A7vAvgPreemptionSaveTime::get_computed_value(double &value,
                                                  double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("CP", 5, v3) || !read_countable("CP", 3, v4) ||
      !read_countable("CP", 0, v5) || !read_countable("ALWAYSON", 0, v6)) {
    return false;
  }
  if (v4 <= 0.0) {
    value = 0.0;
    return true;
  }
  value = (v3 + v3) / v4 / (v5 / 1000.0 / (v6 / 19200.0));
  return true;
}

A7vAvgPreemptionRestoreTime::A7vAvgPreemptionRestoreTime(int device_id,
                                                         double max_frequency)
    : A7vMetric("Avg Preemption Restore Time",
                "Average time (us) to restore preemption state.", "us",
                device_id, max_frequency) {
  add_required_countable("CP", 6);
  add_required_countable("CP", 3);
  add_required_countable("CP", 0);
  add_required_countable("ALWAYSON", 0);
}

bool A7vAvgPreemptionRestoreTime::get_computed_value(double &value,
                                                     double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("CP", 6, v3) || !read_countable("CP", 3, v4) ||
      !read_countable("CP", 0, v5) || !read_countable("ALWAYSON", 0, v6)) {
    return false;
  }
  if (v4 <= 0.0) {
    value = 0.0;
    return true;
  }
  value = (v3 + v3) / v4 / (v5 / 1000.0 / (v6 / 19200.0));
  return true;
}

// ------------------------------------A7x------------------------------------

A7xClocksPerSecond::A7xClocksPerSecond(int device_id, double max_frequency)
    : A7xMetric("Clocks / Second", "Number of GPU clocks per second.", "Hz",
                device_id, max_frequency) {
  add_required_countable("CP", 0);
}

bool A7xClocksPerSecond::get_computed_value(double &value, double timespan) {
  double v3;
  if (!read_countable("CP", 0, v3)) {
    return false;
  }
  value = v3 / timespan;
  return true;
}

A7xPercentBusy::A7xPercentBusy(int device_id, double max_frequency)
    : A7xMetric(
          "% Busy",
          "Percentage utilization of the GPU at the current clock rate.\n"
          "This metric can provide you with a sense of how much time the GPU "
          "could "
          "be performing more work but is not. For a ty"
          "pical game / fullscreen application scenario you would want this "
          "value "
          "to be 100%.",
          "%", device_id, max_frequency) {
  add_required_countable("RBBM", 6);
  add_required_countable("CP", 0);
}

bool A7xPercentBusy::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("RBBM", 6, v3) || !read_countable("CP", 0, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A7xGPUPercentUtilization::A7xGPUPercentUtilization(int device_id,
                                                   double max_frequency)
    : A7xMetric("GPU % Utilization",
                "Percentage utilization of the GPU based on the maximum clock "
                "rate.\n"
                "Note the actual maximum clock rate for this GPU could not be "
                "queried, "
                "so a default value for the GPU will be use"
                "d. This may result in slightly inaccurate metric values.",
                "%", device_id, max_frequency) {
  add_required_countable("RBBM", 6);
}

bool A7xGPUPercentUtilization::get_computed_value(double &value,
                                                  double timespan) {
  double v4;
  if (!read_countable("RBBM", 6, v4)) {
    return false;
  }
  value = percent(v4 / (timespan * max_frequency_));
  return true;
}

A7xPercentCPOverhead::A7xPercentCPOverhead(int device_id, double max_frequency)
    : A7xMetric("% CP Overhead",
                "Percentage of time that CP is busy and the GPU is idle.", "%",
                device_id, max_frequency) {
  add_required_countable("CP", 0);
  add_required_countable("CP", 1);
}

bool A7xPercentCPOverhead::get_computed_value(double &value, double timespan) {

  double v3, v4;
  if (!read_countable("CP", 0, v3) || !read_countable("CP", 1, v4)) {
    return false;
  }
  value = percent(v4 / v3);
  return true;
}

double CSWTCH_444[] = {2.0, 2.0, 2.0, 4.0, 2.0, 2.0, 2.0,
                       4.0, 2.0, 2.0, 2.0, 4.0, 4.0};

A7xGPUPercentBusBusy::A7xGPUPercentBusBusy(int device_id, double max_frequency)
    : A7xMetric("GPU % Bus Busy",
                "Approximate Percentage of time the GPU's bus to "
                "system memoryis busy.",
                "%", device_id, max_frequency) {
  add_required_countable("RBBM", 6);
  add_required_countable("UCHE", 1);
  add_required_countable(4);
}

bool A7xGPUPercentBusBusy::get_computed_value(double &value, double timespan) {
  double v3, v4, v5;
  if (!read_countable("RBBM", 6, v3) || !read_countable("UCHE", 1, v4) ||
      !read_countable(4, v5)) {
    return false;
  }
  double v7 = 0.0;
  if (device_id_ - 31 <= 0xC) {
    v7 = CSWTCH_444[device_id_ - 31];
  }
  double v8 = (v4 + v5) / v7 / v3;
  if (v8 <= 1.0) {
    value = percent(v8);
  } else {
    value = 100.0;
  }
  return true;
}

A7xGPUExecutionTime::A7xGPUExecutionTime(int device_id, double max_frequency)
    : A7xMetric("GPU Execution Time (ns)",
                "Time spent executing on the GPU, in nanoseconds.", "ns",
                device_id, max_frequency) {
  add_required_countable("ALWAYSON", 0);
}

bool A7xGPUExecutionTime::get_computed_value(double &value, double timespan) {
  double v2;
  if (!read_countable("ALWAYSON", 0, v2)) {
    return false;
  }
  value = v2 * 10000.0 / 192.0;
  return true;
}

A7xPercentBVHFetchStall::A7xPercentBVHFetchStall(int device_id,
                                                 double max_frequency)
    : A7xMetric("% BVH Fetch Stall",
                "Percentage of clock cycles where the RTU could not make any "
                "more requests for BVH fetch from scheduler. High value for "
                "this metric implies the RTU cannot fetch BVH nodes fast "
                "enough and performance may be negatively affected.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x96);
  add_required_countable("RBBM", 6);
}

bool A7xPercentBVHFetchStall::get_computed_value(double &value,
                                                 double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x96, v3) || !read_countable("RBBM", 6, v4)) {
    return false;
  }
  double v5 = v3 / numTexturePipes();
  value = percent(v5 / v4);
  return true;
}

A7xPercentVertexFetchStall::A7xPercentVertexFetchStall(int device_id,
                                                       double max_frequency)
    : A7xMetric("% Vertex Fetch Stall",
                "Percentage of clock cycles where the GPU cannot make "
                "any more requests "
                "for vertex data.\n"
                "A high value for this metric implies the GPU cannot "
                "get vertex data "
                "from memory fast enough, and rendering performan"
                "ce may be negatively affected.",
                "%", device_id, max_frequency) {
  add_required_countable("PC", 2);
  add_required_countable("BV_PC", 2);
  add_required_countable("RBBM", 6);
}

bool A7xPercentVertexFetchStall::get_computed_value(double &value,
                                                    double timespan) {
  double v3, v4, v5;
  if (!read_countable("PC", 2, v3) || !read_countable("BV_PC", 2, v4) ||
      !read_countable("RBBM", 6, v5)) {
    return false;
  }
  value = percent((v3 + v4) / v5);
  return true;
}

A7xPercentTextureFetchStall::A7xPercentTextureFetchStall(int device_id,
                                                         double max_frequency)
    : A7xMetric("% Texture Fetch Stall",
                "Percentage of clock cycles where the shader "
                "processors cannot make any "
                "more requests for texture data.\n"
                "A high value for this metric implies the shaders "
                "cannot get texture "
                "data from the texture pipe (L1, L2 cache or memo"
                "ry) fast enough, and rendering performance may be "
                "negatively affected.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 4);
  add_required_countable("BV_SP", 4);
  add_required_countable("RBBM", 6);
}

bool A7xPercentTextureFetchStall::get_computed_value(double &value,
                                                     double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 4, v3) || !read_countable("BV_SP", 4, v4) ||
      !read_countable("RBBM", 6, v5)) {
    return false;
  }
  double v6 = (v3 + v4) / numTexturePipes();
  value = percent(v6 / v5);
  return true;
}

A7xL1TextureCacheMissPerPixel::A7xL1TextureCacheMissPerPixel(
    int device_id, double max_frequency)
    : A7xMetric(
          "L1 Texture Cache Miss Per Pixel",
          "Average number of Texture L1 cache misses per pixel.\n"
          "Lower values for this metric imply better memory coherency. If "
          "this "
          "value is high, consider using compressed texture"
          "s, reducing texture usage, etc.",
          "/px", device_id, max_frequency) {
  add_required_countable("TP", 7);
  add_required_countable("BV_TP", 7);
  add_required_countable(5);
}

bool A7xL1TextureCacheMissPerPixel::get_computed_value(double &value,
                                                       double timespan) {
  double v3, v4, v5;
  if (!read_countable("TP", 7, v3) || !read_countable("BV_TP", 7, v4) ||
      !read_countable(5, v5)) {
    return false;
  }
  value = (v3 + v4) / v5;
  return true;
}

A7xPercentTextureL1Miss::A7xPercentTextureL1Miss(int device_id,
                                                 double max_frequency)
    : A7xMetric(
          "% Texture L1 Miss",
          "Number of L1 texture cache misses divided by L1 texture cache "
          "requests. This metric does not consider how many texture requests "
          "are made per time period (like the '% GPU L1 Texture cache miss' "
          "metric), but is simple miss to request ratio.",
          "%", device_id, max_frequency) {
  add_required_countable("TP", 7);
  add_required_countable("BV_TP", 7);
  add_required_countable("TP", 6);
  add_required_countable("BV_TP", 6);
}

bool A7xPercentTextureL1Miss::get_computed_value(double &value,
                                                 double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("TP", 7, v3) || !read_countable("BV_TP", 7, v4) ||
      !read_countable("TP", 6, v5) || !read_countable("BV_TP", 6, v6)) {
    return false;
  }
  value = percent((v3 + v4) / (v5 + v6));
  return true;
}

A7xPercentTextureL2Miss::A7xPercentTextureL2Miss(int device_id,
                                                 double max_frequency)
    : A7xMetric(
          "% Texture L2 Miss",
          "Number of L2 texture cache misses divided by L2 texture cache "
          "requests.\n"
          "This metric does not consider how many texture requests are made "
          "per "
          "time period, but is simple miss to request ratio.",
          "%", device_id, max_frequency) {
  add_required_countable("UCHE", 4);
  add_required_countable("UCHE", 9);
}

bool A7xPercentTextureL2Miss::get_computed_value(double &value,
                                                 double timespan) {
  double v3, v4;
  if (!read_countable("UCHE", 4, v3) || !read_countable("UCHE", 9, v4)) {
    return false;
  }
  value = percent(v3 * 32.0 / (v4 * 16.0));
  return true;
}

A7xPercentStalledonSystemMemory::A7xPercentStalledonSystemMemory(
    int device_id, double max_frequency)
    : A7xMetric("% Stalled on System Memory",
                "Percentage of cycles the L2 cache is stalled waiting "
                "for data from system memory.",
                "%", device_id, max_frequency) {
  add_required_countable("UCHE", 1);
  add_required_countable("RBBM", 6);
}

bool A7xPercentStalledonSystemMemory::get_computed_value(double &value,
                                                         double timespan) {
  double v3, v4;
  if (!read_countable("UCHE", 1, v3) || !read_countable("RBBM", 6, v4)) {
    return false;
  }
  double v5 = 0.0;
  if ((unsigned int)(device_id_ - 31) <= 0xC) {
    v5 = CSWTCH_444[device_id_ - 31];
  }
  value = percent(v3 / v5 / v4);
  return true;
}

A7xPercentICacheMiss::A7xPercentICacheMiss(int device_id, double max_frequency)
    : A7xMetric("% Instruction Cache Miss",
                "Number of L1 instruction cache misses divided by L1 "
                "instruction cache requests.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x33);
  add_required_countable("BV_SP", 0x33);
  add_required_countable("SP", 0x34);
  add_required_countable("BV_SP", 0x34);
}

bool A7xPercentICacheMiss::get_computed_value(double &value, double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("SP", 0x33, v3) || !read_countable("BV_SP", 0x33, v4) ||
      !read_countable("SP", 0x34, v5) || !read_countable("BV_SP", 0x34, v6)) {
    return false;
  }
  value = percent((v5 + v6) / (v3 + v4));
  return true;
}

A7xPreclippedPolygonsPerSecond::A7xPreclippedPolygonsPerSecond(
    int device_id, double max_frequency)
    : A7xMetric("Pre-clipped Polygons/Second",
                "Number of polygons submitted to the GPU, per second, before "
                "any hardware clipping.",
                "/s", device_id, max_frequency) {
  add_required_countable("TSE", 6);
}

bool A7xPreclippedPolygonsPerSecond::get_computed_value(double &value,
                                                        double timespan) {
  double v3;
  if (!read_countable("TSE", 6, v3)) {
    return false;
  }
  value = v3 / timespan;
  return true;
}

A7xPercentPrimsTriviallyRejected::A7xPercentPrimsTriviallyRejected(
    int device_id, double max_frequency)
    : A7xMetric("% Prims Trivially Rejected",
                "Percentage of primitives that are trivially rejected.\n"
                "A primitive can be trivially rejected if it is outside the "
                "visible "
                "region of the render surface.  These primitives a"
                "re ignored by the rasterizer.",
                "%", device_id, max_frequency) {
  add_required_countable("TSE", 8);
  add_required_countable("TSE", 6);
}

bool A7xPercentPrimsTriviallyRejected::get_computed_value(double &value,
                                                          double timespan) {
  double v3, v4;
  if (!read_countable("TSE", 8, v3) || !read_countable("TSE", 6, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A7xPercentPrimsClipped::A7xPercentPrimsClipped(int device_id,
                                               double max_frequency)
    : A7xMetric("% Prims Clipped",
                "Percentage of primitives clipped by the GPU (where "
                "new primitives are "
                "generated).\n"
                "For a primitive to be clipped, it has to have a "
                "visible portion inside "
                "the viewport but extend outside the 'guardban"
                "d' - an area that surrounds the viewport and "
                "significantly reduces the "
                "number of primitives the hardware has to clip.",
                "%", device_id, max_frequency) {
  add_required_countable("TSE", 9);
  add_required_countable("TSE", 6);
}

bool A7xPercentPrimsClipped::get_computed_value(double &value,
                                                double timespan) {
  double v3, v4;
  if (!read_countable("TSE", 9, v3) || !read_countable("TSE", 6, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A7xAverageVerticesPerPolygon::A7xAverageVerticesPerPolygon(int device_id,
                                                           double max_frequency)
    : A7xMetric("Average Vertices / Polygon",
                "Average number of vertices per polygon.\nThis will "
                "be around 3 for "
                "triangles, and close to 1 for triangle strips.",
                "", device_id, max_frequency) {
  add_required_countable("PC", 0x19);
  add_required_countable("BV_PC", 0x19);
  add_required_countable("TSE", 6);
}

bool A7xAverageVerticesPerPolygon::get_computed_value(double &value,
                                                      double timespan) {
  double v3, v4, v5;
  if (!read_countable("PC", 0x19, v3) || !read_countable("BV_PC", 0x19, v4) ||
      !read_countable("TSE", 6, v5)) {
    return false;
  }
  value = (v3 + v4) / v5;
  return true;
}

A7xReusedVerticesPerSecond::A7xReusedVerticesPerSecond(int device_id,
                                                       double max_frequency)
    : A7xMetric("Reused Vertices / Second",
                "Number of vertices used from the post-transform vertex "
                "buffer cache. A vertex may be used in multiple primitives; "
                "a high value for this metric (compared to number of "
                "vertices shaded) indicates good re-use of transformed "
                "vertices, reducing vertex shader workload.",
                "/s", device_id, max_frequency) {
  add_required_countable("PC", 0x13);
  add_required_countable("BV_PC", 0x13);
}

bool A7xReusedVerticesPerSecond::get_computed_value(double &value,
                                                    double timespan) {
  double v3, v4;
  if (!read_countable("PC", 0x13, v3) || !read_countable("BV_PC", 0x13, v4)) {
    return false;
  }
  value = (v3 + v4) / timespan;
  return true;
}

A7xAveragePolygonArea::A7xAveragePolygonArea(int device_id,
                                             double max_frequency)
    : A7xMetric("Average Polygon Area",
                "Average number of pixels per polygon.\n"
                "Adreno's binning architecture will count a primitive for each "
                "'bin' it "
                "covers, so this metric may not exactly match expectations.",
                "", device_id, max_frequency) {
  add_required_countable("TSE", 0xE);
  add_required_countable(5);
}

bool A7xAveragePolygonArea::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("TSE", 0xE, v3) || !read_countable(5, v4)) {
    return false;
  }
  value = v4 / v3;
  return true;
}

A7xPercentLRZBusy::A7xPercentLRZBusy(int device_id, double max_frequency)
    : A7xMetric("% LRZ Busy",
                "Percentage of time the low resolution Z (LRZ) block is "
                "busy compared to the total GPU activity.",
                "%", device_id, max_frequency) {
  add_required_countable("RBBM", 6);
  add_required_countable("LRZ", 0);
  add_required_countable("BV_LRZ", 0);
}

bool A7xPercentLRZBusy::get_computed_value(double &value, double timespan) {
  double v3, v4, v5;
  if (!read_countable("RBBM", 6, v3) || !read_countable("LRZ", 0, v4) ||
      !read_countable("BV_LRZ", 0, v5)) {
    return false;
  }
  double v6 = (v4 + v5) / v3;
  if (v6 <= 1.0) {
    value = percent(v6);
  } else {
    value = 100.0;
  }
  return true;
}

A7xLRZPixelsKilled::A7xLRZPixelsKilled(int device_id, double max_frequency)
    : A7xMetric("LRZ Pixels Killed",
                "Number of pixels killed as a result of low "
                "resolution Z (LRZ) tests. "
                "This metric will approach 0 when LRZ is not abl"
                "e to be utilized for any reason.",
                "", device_id, max_frequency) {
  add_required_countable("LRZ", 0x11);
  add_required_countable("LRZ", 0x12);
}

bool A7xLRZPixelsKilled::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("LRZ", 0x11, v3) || !read_countable("LRZ", 0x12, v4)) {
    return false;
  }
  value = v3 - v4;
  return true;
}

A7xLRZPrimsKilled::A7xLRZPrimsKilled(int device_id, double max_frequency)
    : A7xMetric("LRZ Prims Killed",
                "Number of primitives killed as a result of low "
                "resolution Z (LRZ) tests.",
                "", device_id, max_frequency) {
  add_required_countable("BV_LRZ", 0xC);
}

bool A7xLRZPrimsKilled::get_computed_value(double &value, double timespan) {
  double v3;
  if (!read_countable("BV_LRZ", 0xC, v3)) {
    return false;
  }
  value = v3;
  return true;
}

A7xPercentRTUBusy::A7xPercentRTUBusy(int device_id, double max_frequency)
    : A7xMetric("% RTU Busy",
                "Percentage of time that Ray Tracing Unit in SP is busy "
                "compared to whole SP.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x7D);
  add_required_countable("SP", 0);
}

bool A7xPercentRTUBusy::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x7D, v3) || !read_countable("SP", 0, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A7xRTURayBoxIntersectionsPerInstruction::
    A7xRTURayBoxIntersectionsPerInstruction(int device_id, double max_frequency)
    : A7xMetric("RTU Ray Box Intersections Per Instruction",
                "Number of Ray Box intersections per instruction.", "",
                device_id, max_frequency) {
  add_required_countable("SP", 0x94);
  add_required_countable("SP", 0x7A);
}

bool A7xRTURayBoxIntersectionsPerInstruction::get_computed_value(
    double &value, double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x94, v3) || !read_countable("SP", 0x7A, v4)) {
    return false;
  }
  value = v3 / v4;
  return true;
}

A7xRTURayTriangleIntersectionsPerInstruction::
    A7xRTURayTriangleIntersectionsPerInstruction(int device_id,
                                                 double max_frequency)
    : A7xMetric("RTU Ray Triangle Intersections Per Instruction",
                "Number of Ray Triangle intersections per instruction.", "",
                device_id, max_frequency) {
  add_required_countable("SP", 0x95);
  add_required_countable("SP", 0x7A);
}

bool A7xRTURayTriangleIntersectionsPerInstruction::get_computed_value(
    double &value, double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x95, v3) || !read_countable("SP", 0x7A, v4)) {
    return false;
  }
  value = v3 / v4;
  return true;
}

A7xAvgBVHFetchLatencyCycles::A7xAvgBVHFetchLatencyCycles(int device_id,
                                                         double max_frequency)
    : A7xMetric(
          "Average BVH Fetch Latency Cycles",
          "The Average BVH Fetch Latency cycles is the latency counted from "
          "start of BVH query request till getting BVH Query result back. We "
          "want this value to be much less than the RTU Busy cycles to know "
          "that there is no bottleneck present for BVH nodes fetch.",
          "cycles", device_id, max_frequency) {
  add_required_countable("SP", 0x8B);
  add_required_countable("SP", 0x8C);
}

bool A7xAvgBVHFetchLatencyCycles::get_computed_value(double &value,
                                                     double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x8B, v3) || !read_countable("SP", 0x8C, v4)) {
    return false;
  }
  value = v3 / v4;
  return true;
}

A7xPercentShadersBusy::A7xPercentShadersBusy(int device_id,
                                             double max_frequency)
    : A7xMetric("% Shaders Busy",
                "Percentage of time that all Shader cores are busy.", "%",
                device_id, max_frequency) {
  add_required_countable("SP", 0);
  add_required_countable("TP", 0);
  add_required_countable("RBBM", 6);
}

bool A7xPercentShadersBusy::get_computed_value(double &value, double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0, v3) || !read_countable("TP", 0, v4) ||
      !read_countable("RBBM", 6, v5)) {
    return false;
  }
  double v6 = v3 / numShaderPipes();
  double v7 = numTexturePipes();
  if (v6 <= v4 / v7) {
    v6 = v4 / v7;
  }
  value = percent(v6 / v5);
  return true;
}

A7xPercentShadersStalled::A7xPercentShadersStalled(int device_id,
                                                   double max_frequency)
    : A7xMetric("% Shaders Stalled",
                "Percentage of time that all shader cores are idle with "
                "at least one active wave.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 7);
  add_required_countable("RBBM", 6);
}

bool A7xPercentShadersStalled::get_computed_value(double &value,
                                                  double timespan) {
  double v3, v4;
  if (!read_countable("SP", 7, v3) || !read_countable("RBBM", 6, v4)) {
    return false;
  }
  double v5 = v3 / numShaderPipes();
  value = percent(v5 / v4);
  return true;
}

A7xVerticesShadedPerSecond::A7xVerticesShadedPerSecond(int device_id,
                                                       double max_frequency)
    : A7xMetric(
          "Vertices Shaded / Second",
          "Number of vertices submitted to the shader engine, per second.",
          "/s", device_id, max_frequency) {
  add_required_countable("PC", 0x19);
  add_required_countable("BV_PC", 0x19);
}

bool A7xVerticesShadedPerSecond::get_computed_value(double &value,
                                                    double timespan) {
  double v3, v4;
  if (!read_countable("PC", 0x19, v3) || !read_countable("BV_PC", 0x19, v4)) {
    return false;
  }
  value = (v3 + v4) / timespan;
  return true;
}

A7xFragmentsShadedPerSecond::A7xFragmentsShadedPerSecond(int device_id,
                                                         double max_frequency)
    : A7xMetric(
          "Fragments Shaded / Second",
          "Number of fragments submitted to the shader engine, per second.",
          "/s", device_id, max_frequency) {
  add_required_countable(5);
}

bool A7xFragmentsShadedPerSecond::get_computed_value(double &value,
                                                     double timespan) {
  double v3;
  if (!read_countable(5, v3)) {
    return false;
  }
  value = v3 / timespan;
  return true;
}

A7xVertexInstructionsPerSecond::A7xVertexInstructionsPerSecond(
    int device_id, double max_frequency)
    : A7xMetric(
          "Vertex Instructions / Second",
          "Total number of scalar vertex shader instructions issued, per "
          "second. Includes full precision ALU vertex instructions and EFU "
          "vertex instructions. Does not include medium precision "
          "instructions (since they are not used for vertex shaders). Does "
          "not include vertex fetch or texture fetch instructions.",
          "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x22);
  add_required_countable("BV_SP", 0x22);
  add_required_countable("SP", 0x23);
  add_required_countable("BV_SP", 0x23);
}

bool A7xVertexInstructionsPerSecond::get_computed_value(double &value,
                                                        double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("SP", 0x22, v3) || !read_countable("BV_SP", 0x22, v4) ||
      !read_countable("SP", 0x23, v5) || !read_countable("BV_SP", 0x23, v6)) {
    return false;
  }
  value = (v3 + v4 + v5 + v6) * 4.0 / timespan;
  return true;
}

A7xFragmentInstructionsPerSecond::A7xFragmentInstructionsPerSecond(
    int device_id, double max_frequency)
    : A7xMetric(
          "Fragment Instructions / Second",
          "Total number of fragment shader instructions issued, per second. "
          "Reported as full precision scalar ALU instructions - 2 medium "
          "precision instructions equal 1 full precision instruction. Also "
          "includes interpolation instructions (which are executed on the "
          "ALU hardware) and EFU (Elementary Function Unit) instructions. "
          "Does not include texture fetch instructions.",
          "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x27);
  add_required_countable("SP", 0x28);
  add_required_countable("SP", 0x29);
}

bool A7xFragmentInstructionsPerSecond::get_computed_value(double &value,
                                                          double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0x27, v3) || !read_countable("SP", 0x28, v4) ||
      !read_countable("SP", 0x29, v5)) {
    return false;
  }
  value = (v5 + v5 + (v3 + v4) * 4.0) / timespan;
  return true;
}

A7xFragmentALUInstructionsPerSec_Full::A7xFragmentALUInstructionsPerSec_Full(
    int device_id, double max_frequency)
    : A7xMetric("Fragment ALU Instructions / Sec (Full)",
                "Total number of full precision fragment shader instructions "
                "issued, per second. Does not include medium precision "
                "instructions or texture fetch instructions.",
                "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x28);
}

bool A7xFragmentALUInstructionsPerSec_Full::get_computed_value(
    double &value, double timespan) {
  double v3;
  if (!read_countable("SP", 0x28, v3)) {
    return false;
  }
  value = v3 * 4.0 / timespan;
  return true;
}

A7xFragmentALUInstructionsPerSec_Half::A7xFragmentALUInstructionsPerSec_Half(
    int device_id, double max_frequency)
    : A7xMetric("Fragment ALU Instructions / Sec (Half)",
                "Total number of half precision Scalar fragment shader "
                "instructions issued, per second. Does not include full "
                "precision instructions or texture fetch instructions.",
                "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x29);
}

bool A7xFragmentALUInstructionsPerSec_Half::get_computed_value(
    double &value, double timespan) {
  double v3;
  if (!read_countable("SP", 0x29, v3)) {
    return false;
  }
  value = v3 * 4.0 / timespan;
  return true;
}

A7xFragmentInterpolationInstructionsPerSecond::
    A7xFragmentInterpolationInstructionsPerSecond(int device_id,
                                                  double max_frequency)
    : A7xMetric("Fragment Interpolation Instructions / Second",
                "Total number of Scalar fragment shader Interpolation "
                "instructions issued, per second.",
                "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x2A);
}

bool A7xFragmentInterpolationInstructionsPerSecond::get_computed_value(
    double &value, double timespan) {
  double v3;
  if (!read_countable("SP", 0x2A, v3)) {
    return false;
  }
  value = v3 * 4.0 / timespan;
  return true;
}

A7xFragmentEFUInstructionsPerSecond::A7xFragmentEFUInstructionsPerSecond(
    int device_id, double max_frequency)
    : A7xMetric("Fragment EFU Instructions / Second",
                "Total number of Scalar fragment shader Elementary Function "
                "Unit (EFU) instructions issued, per second. These include "
                "math functions like sin, cos, pow, etc.",
                "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x27);
}

bool A7xFragmentEFUInstructionsPerSecond::get_computed_value(double &value,
                                                             double timespan) {
  double v3;
  if (!read_countable("SP", 0x27, v3)) {
    return false;
  }
  value = v3 * 4.0 / timespan;
  return true;
}

A7xTexturesPerVertex::A7xTexturesPerVertex(int device_id, double max_frequency)
    : A7xMetric("Textures / Vertex",
                "Average number of textures referenced per vertex.", "",
                device_id, max_frequency) {
  add_required_countable("PC", 0x19);
  add_required_countable("BV_PC", 0x19);
  add_required_countable("SP", 0x21);
  add_required_countable("BV_SP", 0x21);
}

bool A7xTexturesPerVertex::get_computed_value(double &value, double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("PC", 0x19, v3) || !read_countable("BV_PC", 0x19, v4) ||
      !read_countable("SP", 0x21, v5) || !read_countable("BV_SP", 0x21, v6)) {
    return false;
  }
  value = (v5 + v6) * 4.0 / (v3 + v4);
  return true;
}

A7xTexturesPerFragment::A7xTexturesPerFragment(int device_id,
                                               double max_frequency)
    : A7xMetric("Textures / Fragment",
                "Average number of textures referenced per fragment.", "",
                device_id, max_frequency) {
  add_required_countable("SP", 0x21);
  add_required_countable("TP", 0xA);
  add_required_countable(5);
}

bool A7xTexturesPerFragment::get_computed_value(double &value,
                                                double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0x21, v3) || !read_countable("TP", 0xA, v4) ||
      !read_countable(5, v5)) {
    return false;
  }
  value = (v4 - v3 * 4.0) / v5;
  return true;
}

A7xALUPerVertex::A7xALUPerVertex(int device_id, double max_frequency)
    : A7xMetric(
          "ALU / Vertex",
          "Average number of vertex scalar shader ALU instructions issued "
          "per shaded vertex. Does not include fragment shader instructions.",
          "", device_id, max_frequency) {
  add_required_countable("PC", 0x19);
  add_required_countable("BV_PC", 0x19);
  add_required_countable("SP", 0x23);
  add_required_countable("BV_SP", 0x23);
}

bool A7xALUPerVertex::get_computed_value(double &value, double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("PC", 0x19, v3) || !read_countable("BV_PC", 0x19, v4) ||
      !read_countable("SP", 0x23, v5) || !read_countable("BV_SP", 0x23, v6)) {
    return false;
  }
  value = (v5 + v6) * 4.0 / (v3 + v4);
  return true;
}

A7xALUPerFragment::A7xALUPerFragment(int device_id, double max_frequency)
    : A7xMetric("ALU / Fragment",
                "Average number of scalar fragment shader ALU "
                "instructions issued per "
                "shaded fragment, expressed as full precision AL"
                "Us (2 mediump = 1 fullp).\n"
                "Includes interpolation instruction.  Does not "
                "include vertex shader "
                "instructions.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x28);
  add_required_countable("SP", 0x29);
  add_required_countable(0);
}

bool A7xALUPerFragment::get_computed_value(double &value, double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0x28, v3) || !read_countable("SP", 0x29, v4) ||
      !read_countable(0, v5)) {
    return false;
  }
  value = (v3 + v4 * 0.5) / v5;
  return true;
}

A7xEFUPerFragment::A7xEFUPerFragment(int device_id, double max_frequency)
    : A7xMetric("EFU / Fragment",
                "Average number of scalar fragment shader EFU "
                "instructions issued per shaded fragment.\n"
                "Does not include Vertex EFU instructions",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x27);
  add_required_countable(0);
}

bool A7xEFUPerFragment::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x27, v3) || !read_countable(0, v4)) {
    return false;
  }
  value = v3 / v4;
  return true;
}

A7xEFUPerVertex::A7xEFUPerVertex(int device_id, double max_frequency)
    : A7xMetric("EFU / Vertex",
                "Average number of scalar vertex shader EFU instructions "
                "issued per shaded vertex.\n"
                "Does not include fragment EFU instructions",
                "", device_id, max_frequency) {
  add_required_countable("PC", 0x19);
  add_required_countable("BV_PC", 0x19);
  add_required_countable("SP", 0x22);
  add_required_countable("BV_SP", 0x22);
}

bool A7xEFUPerVertex::get_computed_value(double &value, double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("PC", 0x19, v3) || !read_countable("BV_PC", 0x19, v4) ||
      !read_countable("SP", 0x22, v5) || !read_countable("BV_SP", 0x22, v6)) {
    return false;
  }
  value = (v5 + v6) * 4.0 / (v3 + v4);
  return true;
}

A7xInterpolationInstructionsPerFragment::
    A7xInterpolationInstructionsPerFragment(int device_id, double max_frequency)
    : A7xMetric("Interpolation Instructions / Fragment",
                "Average number of barycentric interpolation scalar "
                "instructions issued per shaded fragment.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x2A);
  add_required_countable(0);
}

bool A7xInterpolationInstructionsPerFragment::get_computed_value(
    double &value, double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x2A, v3) || !read_countable(0, v4)) {
    return false;
  }
  value = v3 / v4;
  return true;
}

A7xPercentTimeShadingFragments::A7xPercentTimeShadingFragments(
    int device_id, double max_frequency)
    : A7xMetric("% Time Shading Fragments",
                "Amount of time spent shading fragments compared to the "
                "total time spent shading everything.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x4A);
  add_required_countable("SP", 0x4C);
  add_required_countable("BV_SP", 0x4C);
  add_required_countable("SP", 0x4E);
}

bool A7xPercentTimeShadingFragments::get_computed_value(double &value,
                                                        double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("SP", 0x4A, v3) || !read_countable("SP", 0x4C, v4) ||
      !read_countable("BV_SP", 0x4C, v5) || !read_countable("SP", 0x4E, v6)) {
    return false;
  }
  value = percent((v3 - v6) / (v4 + v5 + v3));
  return true;
}

A7xPercentTimeShadingVertices::A7xPercentTimeShadingVertices(
    int device_id, double max_frequency)
    : A7xMetric("% Time Shading Vertices",
                "Amount of time spent shading vertices compared to the "
                "total time spent shading everything.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x4A);
  add_required_countable("BV_SP", 0x4A);
  add_required_countable("SP", 0x4C);
  add_required_countable("BV_SP", 0x4C);
}

bool A7xPercentTimeShadingVertices::get_computed_value(double &value,
                                                       double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("SP", 0x4A, v3) || !read_countable("BV_SP", 0x4A, v4) ||
      !read_countable("SP", 0x4C, v5) || !read_countable("BV_SP", 0x4C, v6)) {
    return false;
  }
  value = percent((v5 + v6) / (v3 + v4 + v5 + v6));
  return true;
}

A7xPercentTimeCompute::A7xPercentTimeCompute(int device_id,
                                             double max_frequency)
    : A7xMetric("% Time Compute",
                "Amount of time spent in compute work compared to the "
                "total time spent shading everything.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x4A);
  add_required_countable("SP", 0x4C);
  add_required_countable("BV_SP", 0x4C);
  add_required_countable("SP", 0x4E);
}

bool A7xPercentTimeCompute::get_computed_value(double &value, double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("SP", 0x4A, v3) || !read_countable("SP", 0x4C, v4) ||
      !read_countable("BV_SP", 0x4C, v5) || !read_countable("SP", 0x4E, v6)) {
    return false;
  }
  value = percent(v6 / (v4 + v5 + v3));
  return true;
}

A7xPercentShaderALUCapacityUtilized::A7xPercentShaderALUCapacityUtilized(
    int device_id, double max_frequency)
    : A7xMetric(
          "% Shader ALU Capacity Utilized",
          "Percent of maximum shader capacity (ALU operations) utilized. For "
          "each cycle that the shaders are working, the average percentage "
          "of the total shader ALU capacity that is utilized for that cycle.",
          "%", device_id, max_frequency) {
  add_required_countable("SP", 0);
  add_required_countable("SP", 0x23);
  add_required_countable("BV_SP", 0x23);
  add_required_countable("SP", 0x28);
  add_required_countable("SP", 0x29);
}

bool A7xPercentShaderALUCapacityUtilized::get_computed_value(double &value,
                                                             double timespan) {
  // ida 逆向的代码不可读
  double d9, d8, d11, d10, d0;
  if (!read_countable("SP", 0, d9) || !read_countable("SP", 0x23, d8) ||
      !read_countable("BV_SP", 0x23, d11) || !read_countable("SP", 0x28, d10) ||
      !read_countable("SP", 0x29, d0)) {
    return false;
  }
  // 数学运算（完全按照汇编指令顺序）
  d8 = d8 + d11;        // FADD D8, D8, D11
  d8 = d8 + d10;        // FADD D8, D8, D10
  double d2 = d0 * 4.0; // FMUL D2, D0, D1 (D1=4.0)
  d2 = d2 * 0.5;        // FMUL D2, D2, D3 (D3=0.5) => d0 * 2.0
  d2 = d8 * 4.0 + d2;   // FMADD D2, D8, D1, D2
  // 获取硬件参数
  double d3 = numShaderPipes();
  double d0_2 = numAluPerShaderPipe();

  double d1 = d0_2 * d3;            // FMUL D1, D0, D3
  d1 = d1 * d9;                     // FMUL D1, D1, D9
  double denominator = d1 / d3;     // FDIV D0, D1, D3
  double result = d2 / denominator; // FDIV D0, D2, D0

  value = percent(result);
  return true;
}

A7xPercentKernelALUCapacityUtilized::A7xPercentKernelALUCapacityUtilized(
    int device_id, double max_frequency)
    : A7xMetric(
          "% Kernel ALU Capacity Utilized",
          "Percent of maximum kernel capacity (ALU operations) utilized.\n"
          "For each cycle that the ALUs are working, the average percentage "
          "of the "
          "total ALU capacity that is utilized for that cycle.",
          "%", device_id, max_frequency) {
  add_required_countable("SP", 0);
  add_required_countable("SP", 0x28);
  add_required_countable("SP", 0x29);
}

bool A7xPercentKernelALUCapacityUtilized::get_computed_value(double &value,
                                                             double timespan) {
  double d8, d9, d0;
  if (!read_countable("SP", 0, d8) || !read_countable("SP", 0x28, d9) ||
      !read_countable("SP", 0x29, d0)) {
    return false;
  }

  // 数学运算: SP[0x28]*4.0 + SP[0x29]*2.0
  double numerator = d9 * 4.0 + d0 * 2.0;
  double denominator = numAluPerShaderPipe() * d8;

  double utilization = numerator / denominator;
  value = percent(utilization);
  return true;
}

A7xPercentTimeALUsWorking::A7xPercentTimeALUsWorking(int device_id,
                                                     double max_frequency)
    : A7xMetric("% Time ALUs Working",
                "Percentage of time the ALUs are working while the "
                "Shaders are busy.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0);
  add_required_countable("SP", 1);
}

bool A7xPercentTimeALUsWorking::get_computed_value(double &value,
                                                   double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0, v3) || !read_countable("SP", 1, v4)) {
    return false;
  }
  value = percent(v4 * 0.5 / v3);
  return true;
}

A7xPercentTimeEFUsWorking::A7xPercentTimeEFUsWorking(int device_id,
                                                     double max_frequency)
    : A7xMetric("% Time EFUs Working",
                "Percentage of time the EFUs are working while the "
                "Shaders are busy.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0);
  add_required_countable("SP", 2);
}

bool A7xPercentTimeEFUsWorking::get_computed_value(double &value,
                                                   double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0, v3) || !read_countable("SP", 2, v4)) {
    return false;
  }
  value = percent(v4 / v3);
  return true;
}

A7xPercentNearestFiltered::A7xPercentNearestFiltered(int device_id,
                                                     double max_frequency)
    : A7xMetric(
          "% Nearest Filtered",
          "Percent of texels filtered using the 'Nearest' sampling method.",
          "%", device_id, max_frequency) {
  add_required_countable("TP", 0xA);
  add_required_countable("BV_TP", 0xA);
  add_required_countable("TP", 0x19);
  add_required_countable("BV_TP", 0x19);
}

bool A7xPercentNearestFiltered::get_computed_value(double &value,
                                                   double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("TP", 0xA, v3) || !read_countable("BV_TP", 0xA, v4) ||
      !read_countable("TP", 0x19, v5) || !read_countable("BV_TP", 0x19, v6)) {
    return false;
  }
  value = percent((v5 + v6) / (v4 + v3));
  return true;
}

A7xPercentLinearFiltered::A7xPercentLinearFiltered(int device_id,
                                                   double max_frequency)
    : A7xMetric(
          "% Linear Filtered",
          "Percent of texels filtered using the 'Linear' sampling method.", "%",
          device_id, max_frequency) {
  add_required_countable("TP", 0xA);
  add_required_countable("BV_TP", 0xA);
  add_required_countable("TP", 0x1A);
  add_required_countable("BV_TP", 0x1A);
}

bool A7xPercentLinearFiltered::get_computed_value(double &value,
                                                  double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("TP", 0xA, v3) || !read_countable("BV_TP", 0xA, v4) ||
      !read_countable("TP", 0x1A, v5) || !read_countable("BV_TP", 0x1A, v6)) {
    return false;
  }
  value = percent((v5 + v6) / (v4 + v3));
  return true;
}

A7xPercentAnisotropicFiltered::A7xPercentAnisotropicFiltered(
    int device_id, double max_frequency)
    : A7xMetric("% Anisotropic Filtered",
                "Percent of texels filtered using the 'Anisotropic' sampling "
                "method.",
                "%", device_id, max_frequency) {
  add_required_countable("TP", 0xA);
  add_required_countable("BV_TP", 0xA);
  add_required_countable("TP", 0x1C);
  add_required_countable("BV_TP", 0x1C);
}

bool A7xPercentAnisotropicFiltered::get_computed_value(double &value,
                                                       double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("TP", 0xA, v3) || !read_countable("BV_TP", 0xA, v4) ||
      !read_countable("TP", 0x1C, v5) || !read_countable("BV_TP", 0x1C, v6)) {
    return false;
  }
  value = percent((v5 + v6) / (v4 + v3));
  return true;
}

A7xPercentNonBaseLevelTextures::A7xPercentNonBaseLevelTextures(
    int device_id, double max_frequency)
    : A7xMetric("% Non-Base Level Textures",
                "Percent of texels coming from a non-base MIP level.", "%",
                device_id, max_frequency) {
  add_required_countable("TP", 0xA);
  add_required_countable("BV_TP", 0xA);
  add_required_countable("TP", 0x1D);
  add_required_countable("BV_TP", 0x1D);
}

bool A7xPercentNonBaseLevelTextures::get_computed_value(double &value,
                                                        double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("TP", 0xA, v3) || !read_countable("BV_TP", 0xA, v4) ||
      !read_countable("TP", 0x1D, v5) || !read_countable("BV_TP", 0x1D, v6)) {
    return false;
  }
  value = percent((v3 + v4 - (v5 + v6)) / (v3 + v4));
  return true;
}

A7xPercentTexturePipesBusy::A7xPercentTexturePipesBusy(int device_id,
                                                       double max_frequency)
    : A7xMetric("% Texture Pipes Busy",
                "Percentage of time that any texture pipe is busy.", "%",
                device_id, max_frequency) {
  add_required_countable("TP", 0);
  add_required_countable("RBBM", 6);
}

bool A7xPercentTexturePipesBusy::get_computed_value(double &value,
                                                    double timespan) {
  double v3, v4;
  if (!read_countable("TP", 0, v3) || !read_countable("RBBM", 6, v4)) {
    return false;
  }
  double v5 = v3 / numTexturePipes();
  value = percent(v5 / v4);
  return true;
}

A7xPercentWaveContextOccupancy::A7xPercentWaveContextOccupancy(
    int device_id, double max_frequency)
    : A7xMetric("% Wave Context Occupancy",
                "Average percentage of wave context occupancy per cycle.", "%",
                device_id, max_frequency) {
  add_required_countable("SP", 8);
  add_required_countable("SP", 9);
}

bool A7xPercentWaveContextOccupancy::get_computed_value(double &value,
                                                        double timespan) {
  double v3, v4;
  if (!read_countable("SP", 8, v3) || !read_countable("SP", 9, v4)) {
    return false;
  }
  value = percent(v3 / v4 * 0.0625);
  return true;
}

A7xReadTotalBW::A7xReadTotalBW(int device_id, double max_frequency)
    : A7xMetric(
          "Read Total (Bytes/sec)",
          "Total number of bytes read by the GPU from memory, per second.",
          "bytes/s", device_id, max_frequency) {
  add_required_countable(2);
}

bool A7xReadTotalBW::get_computed_value(double &value, double timespan) {
  double countable = 0.0;
  if (!read_countable(2, countable)) {
    value = 0.0;
    return false;
  }
  double bytes_per_beat = 32.0;
  if (device_id_ - 31 >= 0xD) {
    bytes_per_beat = 0.0;
  }
  value = countable * bytes_per_beat / timespan;
  return true;
}

A7xWriteTotalBW::A7xWriteTotalBW(int device_id, double max_frequency)
    : A7xMetric(
          "Write Total (Bytes/sec)",
          "Total number of bytes written by the GPU to memory, per second.",
          "bytes/s", device_id, max_frequency) {
  add_required_countable(3);
}

bool A7xWriteTotalBW::get_computed_value(double &value, double timespan) {
  double countable = 0.0;
  if (!read_countable(3, countable)) {
    value = 0.0;
    return false;
  }
  double bytes_per_beat = 32.0;
  if (device_id_ - 31 >= 0xD) {
    bytes_per_beat = 0.0;
  }
  value = countable * bytes_per_beat / timespan;
  return true;
}

A7xTextureMemoryReadBW::A7xTextureMemoryReadBW(int device_id,
                                               double max_frequency)
    : A7xMetric("Texture Memory Read BW (Bytes/Second)",
                "Bytes of texture data read from memory per second. Includes "
                "bytes of platform compressed texture data read from memory.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 4);
  add_required_countable("CMP", 7);
}

bool A7xTextureMemoryReadBW::get_computed_value(double &value,
                                                double timespan) {
  double v4, v5;
  if (!read_countable("UCHE", 4, v4) || !read_countable("CMP", 7, v5)) {
    return false;
  }
  value = (v4 + v5) / timespan * 32.0;
  return true;
}

A7xSPMemoryRead::A7xSPMemoryRead(int device_id, double max_frequency)
    : A7xMetric("SP Memory Read (Bytes/Second)",
                "Bytes of data read from memory by the Shader Processors, "
                "per second.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 8);
}

bool A7xSPMemoryRead::get_computed_value(double &value, double timespan) {
  double v3;
  if (!read_countable("UCHE", 8, v3)) {
    return false;
  }
  value = v3 / timespan * 32.0;
  return true;
}

A7xAvgBytesPerFragment::A7xAvgBytesPerFragment(int device_id,
                                               double max_frequency)
    : A7xMetric("Avg Bytes / Fragment",
                "Average number of bytes transferred from main memory for "
                "each fragment.",
                "", device_id, max_frequency) {
  add_required_countable("UCHE", 4);
  add_required_countable(5);
}

bool A7xAvgBytesPerFragment::get_computed_value(double &value,
                                                double timespan) {
  double v3, v4;
  if (!read_countable("UCHE", 4, v3) || !read_countable(5, v4)) {
    return false;
  }
  value = v3 * 32.0 / v4;
  return true;
}

A7xAvgBytesPerVertex::A7xAvgBytesPerVertex(int device_id, double max_frequency)
    : A7xMetric("Avg Bytes / Vertex",
                "Average number of bytes transferred from main memory for "
                "each vertex.",
                "", device_id, max_frequency) {
  add_required_countable("UCHE", 5);
  add_required_countable("PC", 0x19);
  add_required_countable("BV_PC", 0x19);
}

bool A7xAvgBytesPerVertex::get_computed_value(double &value, double timespan) {
  double v3, v4, v5;
  if (!read_countable("UCHE", 5, v3) || !read_countable("PC", 0x19, v4) ||
      !read_countable("BV_PC", 0x19, v5)) {
    return false;
  }
  value = v3 * 32.0 / (v4 + v5);
  return true;
}

A7xVisStreamWrites::A7xVisStreamWrites(int device_id, double max_frequency)
    : A7xMetric("VisStream Writes (Bytes/sec)",
                "Total number of bytes written by the Visibility Stream "
                "Compressors to memory, per second.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 17);
}

bool A7xVisStreamWrites::get_computed_value(double &value, double timespan) {
  double v3;
  if (!read_countable("UCHE", 0x11, v3)) {
    return false;
  }
  value = v3 / timespan * 16.0;
  return true;
}

A7xUBWCTextureMemoryReadBW::A7xUBWCTextureMemoryReadBW(int device_id,
                                                       double max_frequency)
    : A7xMetric("UBWC Texture Memory Read BW (Bytes/Second)",
                "Bytes of UBWC compressed texture data read from memory per "
                "second.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("CMP", 7);
}

bool A7xUBWCTextureMemoryReadBW::get_computed_value(double &value,
                                                    double timespan) {
  double v3;
  if (!read_countable("CMP", 7, v3)) {
    return false;
  }
  value = v3 / timespan * 32.0;
  return true;
}

A7xVertexMemoryRead::A7xVertexMemoryRead(int device_id, double max_frequency)
    : A7xMetric("Vertex Memory Read (Bytes/Second)",
                "Bytes of vertex data read from memory per second.", "bytes/s",
                device_id, max_frequency) {
  add_required_countable("UCHE", 5);
}

bool A7xVertexMemoryRead::get_computed_value(double &value, double timespan) {
  double v3;
  if (!read_countable("UCHE", 5, v3)) {
    return false;
  }
  value = v3 / timespan * 32.0;
  return true;
}

A7xAvgMemoryLatencyCycles::A7xAvgMemoryLatencyCycles(int device_id,
                                                     double max_frequency)
    : A7xMetric("Avg Memory Latency Cycles",
                "Average number of GPU cycles taken to fetch memory into the "
                "L2 cache from system memory.",
                "cycles", device_id, max_frequency) {
  add_required_countable("UCHE", 2);
  add_required_countable("UCHE", 3);
  add_required_countable("UCHE", 34);
  add_required_countable("UCHE", 35);
}

bool A7xAvgMemoryLatencyCycles::get_computed_value(double &value,
                                                   double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("UCHE", 2, v3) || !read_countable("UCHE", 3, v4) ||
      !read_countable("UCHE", 0x22, v5) || !read_countable("UCHE", 0x23, v6)) {
    return false;
  }
  value = (v3 + v6) / (v4 + v5);
  return true;
}

A7xPreemptionsPerSecond::A7xPreemptionsPerSecond(int device_id,
                                                 double max_frequency)
    : A7xMetric("Preemptions / Second",
                "The number of GPU preemptions that occurred, per second.",
                "/s", device_id, max_frequency) {
  add_required_countable("CP", 3);
}

bool A7xPreemptionsPerSecond::get_computed_value(double &value,
                                                 double timespan) {
  double v3;
  if (!read_countable("CP", 3, v3)) {
    return false;
  }
  value = v3 * 0.5 / timespan;
  return true;
}

A7xAvgPreemptionDelay::A7xAvgPreemptionDelay(int device_id,
                                             double max_frequency)
    : A7xMetric("Avg Preemption Delay",
                "Average time (us) from the preemption request to preemption "
                "start.",
                "us", device_id, max_frequency) {
  add_required_countable("CP", 4);
  add_required_countable("CP", 3);
  add_required_countable("CP", 0);
  add_required_countable("ALWAYSON", 0);
}

bool A7xAvgPreemptionDelay::get_computed_value(double &value, double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("CP", 4, v3) || !read_countable("CP", 3, v4) ||
      !read_countable("CP", 0, v5) || !read_countable("ALWAYSON", 0, v6)) {
    return false;
  }
  if (v4 <= 0.0) {
    value = 0.0;
    return true;
  }
  value = (v3 + v3) / v4 / (v5 / 1000.0 / (v6 / 19200.0));
  return true;
}

A7xAvgPreemptionSaveTime::A7xAvgPreemptionSaveTime(int device_id,
                                                   double max_frequency)
    : A7xMetric("Avg Preemption Save Time",
                "Average time (us) to save state for preemption.", "us",
                device_id, max_frequency) {
  add_required_countable("CP", 5);
  add_required_countable("CP", 3);
  add_required_countable("CP", 0);
  add_required_countable("ALWAYSON", 0);
}

bool A7xAvgPreemptionSaveTime::get_computed_value(double &value,
                                                  double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("CP", 5, v3) || !read_countable("CP", 3, v4) ||
      !read_countable("CP", 0, v5) || !read_countable("ALWAYSON", 0, v6)) {
    return false;
  }
  if (v4 <= 0.0) {
    value = 0.0;
    return true;
  }
  value = (v3 + v3) / v4 / (v5 / 1000.0 / (v6 / 19200.0));
  return true;
}

A7xAvgPreemptionRestoreTime::A7xAvgPreemptionRestoreTime(int device_id,
                                                         double max_frequency)
    : A7xMetric("Avg Preemption Restore Time",
                "Average time (us) to restore preemption state.", "us",
                device_id, max_frequency) {
  add_required_countable("CP", 6);
  add_required_countable("CP", 3);
  add_required_countable("CP", 0);
  add_required_countable("ALWAYSON", 0);
}

bool A7xAvgPreemptionRestoreTime::get_computed_value(double &value,
                                                     double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("CP", 6, v3) || !read_countable("CP", 3, v4) ||
      !read_countable("CP", 0, v5) || !read_countable("ALWAYSON", 0, v6)) {
    return false;
  }
  if (v4 <= 0.0) {
    value = 0.0;
    return true;
  }
  value = (v3 + v3) / v4 / (v5 / 1000.0 / (v6 / 19200.0));
  return true;
}

A7xPercentComputeKernelLoadCycles::A7xPercentComputeKernelLoadCycles(
    int device_id, double max_frequency)
    : A7xMetric("% Kernel Load Cycles",
                "Percentage of cycles used for a compute kernel "
                "loading; excludes execution cycles.",
                "%", device_id, max_frequency) {
  add_required_countable("CP", 0);
  add_required_countable("SP", 0);
  add_required_countable("RBBM", 6);
}

bool A7xPercentComputeKernelLoadCycles::get_computed_value(double &value,
                                                           double timespan) {
  double v3, v4, v5;
  if (!read_countable("CP", 0, v3) || !read_countable("SP", 0, v4) ||
      !read_countable("RBBM", 6, v5)) {
    return false;
  }
  double v6 = numShaderPipes();
  value = percent((v5 - v4 / v6) / v3);
  return true;
}

A7xPercentGlobalBufferReadL2Hit::A7xPercentGlobalBufferReadL2Hit(
    int device_id, double max_frequency)
    : A7xMetric("% Global Buffer Read L2 Hit", "", "%", device_id,
                max_frequency) {
  add_required_countable("UCHE", 8);
  add_required_countable("UCHE", 0xD);
}

bool A7xPercentGlobalBufferReadL2Hit::get_computed_value(double &value,
                                                         double timespan) {
  double v3, v4;
  if (!read_countable("UCHE", 8, v3) || !read_countable("UCHE", 0xD, v4)) {
    return false;
  }
  if (v3 >= v4 * 2) {
    value = 0.0;
    return true;
  }
  value = percent(1.0 - v3 / (v4 * 2));
  return true;
}

A7xPercentGlobalBufferWriteL2Hit::A7xPercentGlobalBufferWriteL2Hit(
    int device_id, double max_frequency)
    : A7xMetric("% Global Buffer Write L2 Hit", "", "%", device_id,
                max_frequency) {
  add_required_countable("UCHE", 0x12);
  add_required_countable("UCHE", 0xF);
}

bool A7xPercentGlobalBufferWriteL2Hit::get_computed_value(double &value,
                                                          double timespan) {
  double v3, v4;
  if (!read_countable("UCHE", 0x12, v3) || !read_countable("UCHE", 0xF, v4)) {
    return false;
  }
  if (v3 >= v4) {
    value = 0.0;
    return true;
  }
  value = percent(1.0 - v3 / v4);
  return true;
}

A7xPercentImageReadL2Hit::A7xPercentImageReadL2Hit(int device_id,
                                                   double max_frequency)
    : A7xMetric(
          "% Image Read L2 Hit",
          "Percentage of total image read requests that were fulfilled by L2 "
          "cache "
          "hit which is populated by looking at the num"
          "ber of read requests that were forwarded to VBIF to read from the "
          "system memory.",
          "%", device_id, max_frequency) {
  add_required_countable("UCHE", 4);
  add_required_countable("UCHE", 9);
}

bool A7xPercentImageReadL2Hit::get_computed_value(double &value,
                                                  double timespan) {
  double v3, v4;
  if (!read_countable("UCHE", 4, v3) || !read_countable("UCHE", 9, v4)) {
    return false;
  }
  if (v3 >= v4 * 2) {
    value = 0.0;
    return true;
  }
  value = percent(1.0 - v3 / (v4 * 2));
  return true;
}

A7xLocalMemoryAtomicInstructions::A7xLocalMemoryAtomicInstructions(
    int device_id, double max_frequency)
    : A7xMetric("Local Memory Atomic Instructions",
                "Number of Local Memory Atomic Instructions executed by "
                "SP during a given sample period.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x1D);
}

bool A7xLocalMemoryAtomicInstructions::get_computed_value(double &value,
                                                          double timespan) {
  double v2;
  if (!read_countable("SP", 0x1D, v2)) {
    return false;
  }
  value = v2 * 4.0;
  return true;
}

A7xGlobalMemoryAtomicInstructions::A7xGlobalMemoryAtomicInstructions(
    int device_id, double max_frequency)
    : A7xMetric("Global Memory Atomic Instructions",
                "Number of Global Memory Atomic Instructions executed "
                "by SP during a given sample period.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x20);
}

bool A7xGlobalMemoryAtomicInstructions::get_computed_value(double &value,
                                                           double timespan) {
  double v2;
  if (!read_countable("SP", 0x20, v2)) {
    return false;
  }
  value = v2 * 4.0;
  return true;
}

A7xLocalMemoryLoadInstructions::A7xLocalMemoryLoadInstructions(
    int device_id, double max_frequency)
    : A7xMetric("Local Memory Load Instructions",
                "Number of Local Memory Load Instructions executed by "
                "SP during a given sample period.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x1B);
}

bool A7xLocalMemoryLoadInstructions::get_computed_value(double &value,
                                                        double timespan) {
  double v2;
  if (!read_countable("SP", 0x1B, v2)) {
    return false;
  }
  value = v2 * 4.0;
  return true;
}

A7xGlobalMemoryLoadInstructions::A7xGlobalMemoryLoadInstructions(
    int device_id, double max_frequency)
    : A7xMetric("Global Memory Load Instructions",
                "Number of Global Memory Load Instructions executed by "
                "SP during a given sample period.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x1E);
}

bool A7xGlobalMemoryLoadInstructions::get_computed_value(double &value,
                                                         double timespan) {
  double v2;
  if (!read_countable("SP", 0x1E, v2)) {
    return false;
  }
  value = v2 * 4.0;
  return true;
}

A7xLocalMemoryStoreInstructions::A7xLocalMemoryStoreInstructions(
    int device_id, double max_frequency)
    : A7xMetric("Local Memory Store Instructions",
                "Number of Local Memory Store Instructions executed by "
                "SP during a given sample period.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x1C);
}

bool A7xLocalMemoryStoreInstructions::get_computed_value(double &value,
                                                         double timespan) {
  double v2;
  if (!read_countable("SP", 0x1C, v2)) {
    return false;
  }
  value = v2 * 4.0;
  return true;
}

A7xGlobalMemoryStoreInstructions::A7xGlobalMemoryStoreInstructions(
    int device_id, double max_frequency)
    : A7xMetric("Global Memory Store Instructions",
                "Number of Global Memory Store Instructions executed by "
                "SP during a given sample period.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x1F);
}

bool A7xGlobalMemoryStoreInstructions::get_computed_value(double &value,
                                                          double timespan) {
  double v2;
  if (!read_countable("SP", 0x1F, v2)) {
    return false;
  }
  value = v2 * 4.0;
  return true;
}

A7xAvgLoadStoreInstructionsPerCycle::A7xAvgLoadStoreInstructionsPerCycle(
    int device_id, double max_frequency)
    : A7xMetric("Avg Load-Store Instructions Per Cycle",
                "Number of average Load-Store instructions per cycle.", "",
                device_id, max_frequency) {
  add_required_countable("SP", 0x1B);
  add_required_countable("SP", 0x1C);
  add_required_countable("SP", 0x1E);
  add_required_countable("SP", 0x1F);
  add_required_countable("SP", 0);
}

bool A7xAvgLoadStoreInstructionsPerCycle::get_computed_value(double &value,
                                                             double timespan) {
  double v3, v4, v5, v6, v7;
  if (!read_countable("SP", 0x1B, v3) || !read_countable("SP", 0x1C, v4) ||
      !read_countable("SP", 0x1E, v5) || !read_countable("SP", 0x1F, v6) ||
      !read_countable("SP", 0, v7)) {
    return false;
  }
  value = (v3 + v4 + v5 + v6) * 4.0 / v7;
  return true;
}

A7xLoadStoreUtilization::A7xLoadStoreUtilization(int device_id,
                                                 double max_frequency)
    : A7xMetric("Load-Store Utilization",
                "Percentage of the Load-Store unit is utilized "
                "compared to theoretical Load/Store throughput.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x3F);
  add_required_countable("SP", 0);
}

bool A7xLoadStoreUtilization::get_computed_value(double &value,
                                                 double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x3F, v3) || !read_countable("SP", 0, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A7xPercentL1Hit::A7xPercentL1Hit(int device_id, double max_frequency)
    : A7xMetric("% L1 Hit",
                "Percentage of L1 texture cache requests that were hits.", "%",
                device_id, max_frequency) {
  add_required_countable("TP", 6);
  add_required_countable("TP", 7);
}

bool A7xPercentL1Hit::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("TP", 6, v3) || !read_countable("TP", 7, v4)) {
    return false;
  }
  value = percent((v3 - v4) / v3);
  return true;
}

A7xBytesDataWriteRequested::A7xBytesDataWriteRequested(int device_id,
                                                       double max_frequency)
    : A7xMetric("Bytes Data Write Requested",
                "Number of bytes requested to be written by the GPU.", "bytes",
                device_id, max_frequency) {
  add_required_countable("UCHE", 0xF);
}

bool A7xBytesDataWriteRequested::get_computed_value(double &value,
                                                    double timespan) {
  double v2;
  if (!read_countable("UCHE", 0xF, v2)) {
    return false;
  }
  value = v2 * 16.0;
  return true;
}

A7xBytesDataActuallyWritten::A7xBytesDataActuallyWritten(int device_id,
                                                         double max_frequency)
    : A7xMetric("Bytes Data Actually Written",
                "Number of bytes requested to be written by the GPU", "bytes",
                device_id, max_frequency) {
  add_required_countable("UCHE", 0x12);
}

bool A7xBytesDataActuallyWritten::get_computed_value(double &value,
                                                     double timespan) {
  double v2;
  if (!read_countable("UCHE", 0x12, v2)) {
    return false;
  }
  value = v2 * 64.0;
  return true;
}

A7xGlobalBufferDataReadRequestBW::A7xGlobalBufferDataReadRequestBW(
    int device_id, double max_frequency)
    : A7xMetric("Global Buffer Data Read Request BW (Bytes/sec)",
                "Number of bytes of global buffer read requests, made by a "
                "compute kernel to the L2 cache, per second.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 0xD);
}

bool A7xGlobalBufferDataReadRequestBW::get_computed_value(double &value,
                                                          double timespan) {
  double v2;
  if (!read_countable("UCHE", 0xD, v2)) {
    return false;
  }
  value = v2 * 16.0 / timespan;
  return true;
}

A7xGlobalImageDataReadRequestBW::A7xGlobalImageDataReadRequestBW(
    int device_id, double max_frequency)
    : A7xMetric("Global Image Data Read Request BW (Bytes/sec)",
                "Number of bytes of image buffer read requests, made by a "
                "compute kernel to the L2 cache, per second.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 9);
}

bool A7xGlobalImageDataReadRequestBW::get_computed_value(double &value,
                                                         double timespan) {
  double v2;
  if (!read_countable("UCHE", 9, v2)) {
    return false;
  }
  value = v2 * 16.0 / timespan;
  return true;
}

A7xGlobalBufferDataReadBW::A7xGlobalBufferDataReadBW(int device_id,
                                                     double max_frequency)
    : A7xMetric("Global Buffer Data Read BW (Bytes/sec)",
                "Number of bytes of global buffer data read in by the GPU, "
                "per second from the system memory (when the data is not "
                "found in L2 cache).",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 8);
}

bool A7xGlobalBufferDataReadBW::get_computed_value(double &value,
                                                   double timespan) {
  double v2;
  if (!read_countable("UCHE", 8, v2)) {
    return false;
  }
  value = v2 * 32.0 / timespan;
  return true;
}

A7xGlobalImageUncompressedDataReadBW::A7xGlobalImageUncompressedDataReadBW(
    int device_id, double max_frequency)
    : A7xMetric("Global Image Uncompressed Data Read BW (Bytes/sec)",
                "Number of bytes of global Image data (uncompressed) read in "
                "by the GPU per second from the system memory (when the data "
                "is not found in L2 cache).",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 4);
}

bool A7xGlobalImageUncompressedDataReadBW::get_computed_value(double &value,
                                                              double timespan) {
  double v2;
  if (!read_countable("UCHE", 4, v2)) {
    return false;
  }
  value = v2 * 32.0 / timespan;
  return true;
}

A7xGlobalImageCompressedDataReadBW::A7xGlobalImageCompressedDataReadBW(
    int device_id, double max_frequency)
    : A7xMetric("Global Image Compressed Data Read BW (Bytes/sec)",
                "Number of bytes of global Image data (compressed) read in "
                "by the GPU per second from the system memory (when the data "
                "is not found in L2 cache).",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("CMP", 7);
}

bool A7xGlobalImageCompressedDataReadBW::get_computed_value(double &value,
                                                            double timespan) {
  double v2;
  if (!read_countable("CMP", 7, v2)) {
    return false;
  }
  value = v2 * 32.0 / timespan;
  return true;
}

// ------------------------------------A8x------------------------------------

A8xClocksPerSecond::A8xClocksPerSecond(int device_id, double max_frequency)
    : A8xMetric("Clocks / Second", "Number of GPU clocks per second.", "Hz",
                device_id, max_frequency) {
  add_required_countable("CP", 1);
  add_required_countable_only_for_lopc("BV_CP", 1);
}

bool A8xClocksPerSecond::get_computed_value(double &value, double timespan) {
  double v4, v5;
  if (!read_countable("CP", 1, v4) ||
      !read_countable_only_for_lopc("BV_CP", 1, v5)) {
    return false;
  }
  value = (v4 + v5) / timespan;
  return true;
}

A8xPercentBusy::A8xPercentBusy(int device_id, double max_frequency)
    : A8xMetric(
          "% Busy",
          "Percentage utilization of the GPU at the current clock rate.\n"
          "This metric can provide you with a sense of how much time the GPU "
          "could "
          "be performing more work but is not. For a ty"
          "pical game / fullscreen application scenario you would want this "
          "value "
          "to be 100%.",
          "%", device_id, max_frequency) {
  add_required_countable("RBBM", 3);
  add_required_countable("CP", 1);
  add_required_countable_only_for_lopc("BV_CP", 1);
}

bool A8xPercentBusy::get_computed_value(double &value, double timespan) {
  double v3, v4, v5;
  if (!read_countable("RBBM", 3, v3) || !read_countable("CP", 1, v4) ||
      !read_countable_only_for_lopc("BV_CP", 1, v5)) {
    return false;
  }
  value = percent(v3 / (v4 + v5));
  return true;
}

A8xGPUPercentUtilization::A8xGPUPercentUtilization(int device_id,
                                                   double max_frequency)
    : A8xMetric("GPU % Utilization",
                "Percentage utilization of the GPU based on the maximum clock "
                "rate.\n"
                "Note the actual maximum clock rate for this GPU could not be "
                "queried, so a default value for the GPU will be u"
                "sed. This may result in slightly inaccurate metric values.",
                "%", device_id, max_frequency) {
  add_required_countable("RBBM", 3);
}

bool A8xGPUPercentUtilization::get_computed_value(double &value,
                                                  double timespan) {
  double v4;
  if (!read_countable("RBBM", 3, v4)) {
    return false;
  }
  value = percent(v4 / (timespan * max_frequency_));
  return true;
}

A8xPercentCPOverhead::A8xPercentCPOverhead(int device_id, double max_frequency)
    : A8xMetric("% CP Overhead",
                "Percentage of time that CP is busy and the GPU is idle.", "%",
                device_id, max_frequency) {
  add_required_countable("CP", 1);
  add_required_countable_only_for_lopc("BV_CP", 1);
  add_required_countable("CP", 2);
  add_required_countable_only_for_lopc("BV_CP", 2);
}

bool A8xPercentCPOverhead::get_computed_value(double &value, double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("CP", 1, v3) ||
      !read_countable_only_for_lopc("BV_CP", 1, v4) ||
      !read_countable("CP", 2, v5) ||
      !read_countable_only_for_lopc("BV_CP", 2, v6)) {
    return false;
  }
  value = percent((v5 + v6) / (v3 + v4));
  return true;
}

double CSWTCH_433[] = {4.0, 4.0, 4.0, 4.0, 4.0, 4.0, 4.0, 4.0,
                       4.0, 4.0, 4.0, 4.0, 4.0, 8.0, 8.0};

A8xGpuPercentBusBusy::A8xGpuPercentBusBusy(int device_id, double max_frequency)
    : A8xMetric("GPU % Bus Busy",
                "Approximate Percentage of time the GPU's bus to "
                "system memoryis busy.",
                "%", device_id, max_frequency) {
  add_required_countable("RBBM", 3);
  add_required_countable("UCHE", 2);
  add_required_countable(4);
}

bool A8xGpuPercentBusBusy::get_computed_value(double &value, double timespan) {
  double v3, v4, v5;
  if (!read_countable("RBBM", 3, v3) || !read_countable("UCHE", 2, v4) ||
      !read_countable(4, v5)) {
    return false;
  }

  double v7 = 0.0;
  if ((unsigned int)(device_id_ - 44) <= 0xE) {
    v7 = CSWTCH_433[device_id_ - 44];
  }
  double v8 = (v4 + v5) / v7 / v3;
  if (v8 <= 1.0) {
    value = percent(v8);
  } else {
    value = 100.0;
  }
  return true;
}

A8xGPUExecutionTimeNs::A8xGPUExecutionTimeNs(int device_id,
                                             double max_frequency)
    : A8xMetric("GPU Execution Time (ns)",
                "Time spent executing on the GPU, in nanoseconds.", "ns",
                device_id, max_frequency) {
  add_required_countable("ALWAYSON", 0);
}

bool A8xGPUExecutionTimeNs::get_computed_value(double &value, double timespan) {
  double v2;
  if (!read_countable("ALWAYSON", 0, v2)) {
    return false;
  }
  value = v2 * 10000.0 / 192.0;
  return true;
}

A8xPercentVertexFetchStall::A8xPercentVertexFetchStall(int device_id,
                                                       double max_frequency)
    : A8xMetric("% Vertex Fetch Stall",
                "Percentage of clock cycles where the GPU cannot make "
                "any more requests "
                "for vertex data.\n"
                "A high value for this metric implies the GPU cannot "
                "get vertex data "
                "from memory fast enough, and rendering performan"
                "ce may be negatively affected.",
                "%", device_id, max_frequency) {
  add_required_countable("PC", 0x3E);
  add_required_countable("BV_PC", 0x3E);
  add_required_countable("RBBM", 3);
}

double CSWTCH_446[] = {2.0, 2.0, 2.0, 3.0, 3.0, 3.0,
                       3.0, 3.0, 3.0, 4.0, 3.0, 4.0};

bool A8xPercentVertexFetchStall::get_computed_value(double &value,
                                                    double timespan) {
  double v3, v4, v5;
  if (!read_countable("PC", 0x3E, v3) || !read_countable("BV_PC", 0x3E, v4) ||
      !read_countable("RBBM", 3, v5)) {
    return false;
  }
  double v6 = v3 + v4;
  if ((unsigned int)(device_id_ - 47) <= 0xB) {
    v6 = v6 / CSWTCH_446[device_id_ - 47];
  }
  value = percent(v6 / v5);
  return true;
}

A8xPercentTextureFetchStall::A8xPercentTextureFetchStall(int device_id,
                                                         double max_frequency)
    : A8xMetric("% Texture Fetch Stall",
                "Percentage of clock cycles where the shader "
                "processors cannot make any "
                "more requests for texture data.\n"
                "A high value for this metric implies the shaders "
                "cannot get texture "
                "data from the texture pipe (L1, L2 cache or memo"
                "ry) fast enough, and rendering performance may be "
                "negatively affected.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 4);
  add_required_countable("BV_SP", 4);
  add_required_countable("RBBM", 3);
}

bool A8xPercentTextureFetchStall::get_computed_value(double &value,
                                                     double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 4, v3) || !read_countable("BV_SP", 4, v4) ||
      !read_countable("RBBM", 3, v5)) {
    return false;
  }
  double v6 = (v3 + v4) / numTexturePipes();
  value = percent(v6 / v5);
  return true;
}

A8xL1TextureCacheMissPerPixel::A8xL1TextureCacheMissPerPixel(
    int device_id, double max_frequency)
    : A8xMetric(
          "L1 Texture Cache Miss Per Pixel",
          "Average number of Texture L1 cache misses per pixel.\n"
          "Lower values for this metric imply better memory coherency. If "
          "this "
          "value is high, consider using compressed texture"
          "s, reducing texture usage, etc.",
          "/px", device_id, max_frequency) {
  add_required_countable("TP", 8);
  add_required_countable("BV_TP", 8);
  add_required_countable(5);
}

bool A8xL1TextureCacheMissPerPixel::get_computed_value(double &value,
                                                       double timespan) {
  double v3, v4, v5;
  if (!read_countable("TP", 8, v3) || !read_countable("BV_TP", 8, v4) ||
      !read_countable(5, v5)) {
    return false;
  }
  value = (v3 + v4) / v5;
  return true;
}

A8xPercentTextureL1Miss::A8xPercentTextureL1Miss(int device_id,
                                                 double max_frequency)
    : A8xMetric(
          "% Texture L1 Miss",
          "Number of L1 texture cache misses divided by L1 texture cache "
          "requests. This metric does not consider how many texture requests "
          "are made per time period (like the '% GPU L1 Texture cache miss' "
          "metric), but is simple miss to request ratio.",
          "%", device_id, max_frequency) {
  add_required_countable("TP", 8);
  add_required_countable("BV_TP", 8);
  add_required_countable("TP", 7);
  add_required_countable("BV_TP", 7);
}

bool A8xPercentTextureL1Miss::get_computed_value(double &value,
                                                 double timespan) {

  double v3, v4, v5, v6;
  if (!read_countable("TP", 8, v3) || !read_countable("BV_TP", 8, v4) ||
      !read_countable("TP", 7, v5) || !read_countable("BV_TP", 7, v6)) {
    return false;
  }
  value = percent((v3 + v4) / (v5 + v6));
  return true;
}

A8xPercentTextureL2Miss::A8xPercentTextureL2Miss(int device_id,
                                                 double max_frequency)
    : A8xMetric(
          "% Texture L2 Miss",
          "Number of L2 texture cache misses divided by L2 texture cache "
          "requests.\n"
          "This metric does not consider how many texture requests are made "
          "per "
          "time period, but is simple miss to request ratio.",
          "%", device_id, max_frequency) {
  add_required_countable("UCHE", 0x1A);
  add_required_countable("UCHE", 0xC);
}

bool A8xPercentTextureL2Miss::get_computed_value(double &value,
                                                 double timespan) {
  double v3, v4;
  if (!read_countable("UCHE", 0x1A, v3) || !read_countable("UCHE", 0xC, v4)) {
    return false;
  }
  value = percent(v3 * 32.0 / (v4 * 32.0));
  return true;
}

A8xPercentStalledonSystemMemory::A8xPercentStalledonSystemMemory(
    int device_id, double max_frequency)
    : A8xMetric("% Stalled on System Memory",
                "Percentage of cycles the L2 cache is stalled waiting "
                "for data from system memory.",
                "%", device_id, max_frequency) {
  add_required_countable("UCHE", 2);
  add_required_countable("RBBM", 3);
}

bool A8xPercentStalledonSystemMemory::get_computed_value(double &value,
                                                         double timespan) {
  double v3, v4;
  if (!read_countable("UCHE", 2, v3) || !read_countable("RBBM", 3, v4)) {
    return false;
  }
  double v5 = 0.0;
  if ((unsigned int)(device_id_ - 44) <= 0xE) {
    v5 = CSWTCH_433[device_id_ - 44];
  }
  value = percent(v3 / v5 / v4);
  return true;
}

A8xPercentICacheMiss::A8xPercentICacheMiss(int device_id, double max_frequency)
    : A8xMetric("% Instruction Cache Miss",
                "Number of L1 instruction cache misses divided by L1 "
                "instruction cache requests.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x33);
  add_required_countable("BV_SP", 0x33);
  add_required_countable("SP", 0x34);
  add_required_countable("BV_SP", 0x34);
}

bool A8xPercentICacheMiss::get_computed_value(double &value, double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("SP", 0x33, v3) || !read_countable("BV_SP", 0x33, v4) ||
      !read_countable("SP", 0x34, v5) || !read_countable("BV_SP", 0x34, v6)) {
    return false;
  }
  value = percent((v5 + v6) / (v3 + v4));
  return true;
}

A8xPercentBVHFetchStall::A8xPercentBVHFetchStall(int device_id,
                                                 double max_frequency)
    : A8xMetric(
          "% BVH Fetch Stall",
          "Percentage of clock cycles where the RTU could not make any more "
          "requests for BVH fetch from scheduler. High value f"
          "or this metric implies the RTU cannot fetch BVH nodes fast enough "
          "and "
          "performance may be negatively affected.",
          "%", device_id, max_frequency) {
  add_required_countable("SP", 0x96);
  add_required_countable("RBBM", 3);
}

bool A8xPercentBVHFetchStall::get_computed_value(double &value,
                                                 double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x96, v3) || !read_countable("RBBM", 3, v4)) {
    return false;
  }
  double v5 = v3 / numTexturePipes();
  value = percent(v5 / v4);
  return true;
}

A8xPreclippedPolygonsPerSecond::A8xPreclippedPolygonsPerSecond(
    int device_id, double max_frequency)
    : A8xMetric("Pre-clipped Polygons/Second",
                "Number of polygons submitted to the GPU, per second, before "
                "any hardware clipping.",
                "/s", device_id, max_frequency) {
  add_required_countable("TSE", 0x25);
}

bool A8xPreclippedPolygonsPerSecond::get_computed_value(double &value,
                                                        double timespan) {
  double v3;
  if (!read_countable("TSE", 0x25, v3)) {
    return false;
  }
  value = v3 / timespan;
  return true;
}

A8xPercentPrimsTriviallyRejected::A8xPercentPrimsTriviallyRejected(
    int device_id, double max_frequency)
    : A8xMetric("% Prims Trivially Rejected",
                "Percentage of primitives that are trivially rejected.\n"
                "A primitive can be trivially rejected if it is outside the "
                "visible "
                "region of the render surface.  These primitives a"
                "re ignored by the rasterizer.",
                "%", device_id, max_frequency) {
  add_required_countable("TSE", 0x27);
  add_required_countable("TSE", 0x25);
}

bool A8xPercentPrimsTriviallyRejected::get_computed_value(double &value,
                                                          double timespan) {
  double v3, v4;
  if (!read_countable("TSE", 0x27, v3) || !read_countable("TSE", 0x25, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A8xPercentPrimsClipped::A8xPercentPrimsClipped(int device_id,
                                               double max_frequency)
    : A8xMetric("% Prims Clipped",
                "Percentage of primitives clipped by the GPU (where "
                "new primitives are "
                "generated).\n"
                "For a primitive to be clipped, it has to have a "
                "visible portion inside "
                "the viewport but extend outside the 'guardban"
                "d' - an area that surrounds the viewport and "
                "significantly reduces the "
                "number of primitives the hardware has to clip.",
                "%", device_id, max_frequency) {
  add_required_countable("TSE", 0xA);
  add_required_countable("TSE", 0x25);
}

bool A8xPercentPrimsClipped::get_computed_value(double &value,
                                                double timespan) {
  double v3, v4;
  if (!read_countable("TSE", 0xA, v3) || !read_countable("TSE", 0x25, v4)) {
    return false;
  }
  double v5 = v3 / v4;
  if ((unsigned int)(device_id_ - 47) <= 0xB) {
    v5 = v5 / CSWTCH_446[device_id_ - 47];
  }
  value = percent(v5);
  return true;
}

A8xAverageVerticesPerPolygon::A8xAverageVerticesPerPolygon(int device_id,
                                                           double max_frequency)
    : A8xMetric("Average Vertices / Polygon",
                "Average number of vertices per polygon.\nThis will "
                "be around 3 for "
                "triangles, and close to 1 for triangle strips.",
                "", device_id, max_frequency) {
  add_required_countable("PC", 0x49);
  add_required_countable("BV_PC", 0x49);
  add_required_countable("TSE", 0x25);
}

bool A8xAverageVerticesPerPolygon::get_computed_value(double &value,
                                                      double timespan) {
  double v3, v4, v5;
  if (!read_countable("PC", 0x49, v3) || !read_countable("BV_PC", 0x49, v4) ||
      !read_countable("TSE", 0x25, v5)) {
    return false;
  }
  value = (v3 + v4) / v5;
  return true;
}

A8xReusedVerticesPerSecond::A8xReusedVerticesPerSecond(int device_id,
                                                       double max_frequency)
    : A8xMetric("Reused Vertices / Second",
                "Number of vertices used from the post-transform vertex "
                "buffer cache. A vertex may be used in multiple primitives; "
                "a high value for this metric (compared to number of "
                "vertices shaded) indicates good re-use of transformed "
                "vertices, reducing vertex shader workload.",
                "/s", device_id, max_frequency) {
  add_required_countable("PC", 0x44);
  add_required_countable("BV_PC", 0x44);
}

bool A8xReusedVerticesPerSecond::get_computed_value(double &value,
                                                    double timespan) {
  double v3, v4;
  if (!read_countable("PC", 0x44, v3) || !read_countable("BV_PC", 0x44, v4)) {
    return false;
  }
  value = (v3 + v4) / timespan;
  return true;
}

A8xAveragePolygonArea::A8xAveragePolygonArea(int device_id,
                                             double max_frequency)
    : A8xMetric("Average Polygon Area",
                "Average number of pixels per polygon.\n"
                "Adreno's binning architecture will count a primitive for each "
                "'bin' it "
                "covers, so this metric may not exactly match expectations.",
                "", device_id, max_frequency) {
  add_required_countable("TSE", 0xF);
  add_required_countable(5);
}

bool A8xAveragePolygonArea::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("TSE", 0xF, v3) || !read_countable(5, v4)) {
    return false;
  }
  value = v4 / v3;
  return true;
}

A8xPercentLRZBusy::A8xPercentLRZBusy(int device_id, double max_frequency)
    : A8xMetric("% LRZ Busy",
                "Percentage of time the low resolution Z (LRZ) block is "
                "busy compared to the total GPU activity.",
                "%", device_id, max_frequency) {
  add_required_countable("RBBM", 3);
  add_required_countable("LRZ", 1);
  add_required_countable("BV_LRZ", 1);
}

bool A8xPercentLRZBusy::get_computed_value(double &value, double timespan) {
  double v3, v4, v5;
  if (!read_countable("RBBM", 3, v3) || !read_countable("LRZ", 1, v4) ||
      !read_countable("BV_LRZ", 1, v5)) {
    return false;
  }
  double v6 = v4 + v5;
  if ((unsigned int)(device_id_ - 47) <= 0xB) {
    v6 = v6 / CSWTCH_446[device_id_ - 47];
  }
  if (v6 / v3 <= 1.0) {
    value = percent(v6 / v3);
  } else {
    value = 100.0;
  }
  return true;
}

A8xLRZPixelsKilled::A8xLRZPixelsKilled(int device_id, double max_frequency)
    : A8xMetric("LRZ Pixels Killed",
                "Number of pixels killed as a result of low "
                "resolution Z (LRZ) tests. "
                "This metric will approach 0 when LRZ is not abl"
                "e to be utilized for any reason.",
                "", device_id, max_frequency) {
  add_required_countable("LRZ", 0x12);
  add_required_countable("LRZ", 0x13);
}

bool A8xLRZPixelsKilled::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("LRZ", 0x12, v3) || !read_countable("LRZ", 0x13, v4)) {
    return false;
  }
  value = v3 - v4;
  return true;
}

A8xLRZPrimsKilled::A8xLRZPrimsKilled(int device_id, double max_frequency)
    : A8xMetric("LRZ Prims Killed",
                "Number of primitives killed as a result of low "
                "resolution Z (LRZ) tests.",
                "", device_id, max_frequency) {
  add_required_countable("BV_LRZ", 0xD);
}

bool A8xLRZPrimsKilled::get_computed_value(double &value, double timespan) {
  double v3;
  if (!read_countable("BV_LRZ", 0xD, v3)) {
    return false;
  }
  value = v3;
  return true;
}

A8xPercentShadersBusy::A8xPercentShadersBusy(int device_id,
                                             double max_frequency)
    : A8xMetric("% Shaders Busy",
                "Percentage of time that all Shader cores are busy.", "%",
                device_id, max_frequency) {
  add_required_countable("SP", 1);
  add_required_countable_only_for_lopc("BV_SP", 1);
  add_required_countable("TP", 1);
  add_required_countable_only_for_lopc("BV_TP", 1);
  add_required_countable("RBBM", 3);
}

bool A8xPercentShadersBusy::get_computed_value(double &value, double timespan) {
  double v3, v4, v5, v6, v7;
  if (!read_countable("SP", 1, v3) ||
      !read_countable_only_for_lopc("BV_SP", 1, v4) ||
      !read_countable("TP", 1, v5) ||
      !read_countable_only_for_lopc("BV_TP", 1, v6) ||
      !read_countable("RBBM", 3, v7)) {
    return false;
  }
  double v8 = v5 + v6;
  double v9 = (v3 + v4) / numShaderPipes();
  double v10 = numTexturePipes();
  if (v9 <= v8 / v10) {
    v9 = v8 / v10;
  }
  value = percent(v9 / v7);
  return true;
}

A8xPercentShadersStalled::A8xPercentShadersStalled(int device_id,
                                                   double max_frequency)
    : A8xMetric("% Shaders Stalled",
                "Percentage of time that all shader cores are idle with "
                "at least one active wave.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 7);
  add_required_countable_only_for_lopc("BV_SP", 7);
  add_required_countable("RBBM", 3);
}

bool A8xPercentShadersStalled::get_computed_value(double &value,
                                                  double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 7, v3) ||
      !read_countable_only_for_lopc("BV_SP", 7, v4) ||
      !read_countable("RBBM", 3, v5)) {
    return false;
  }
  double v6 = (v3 + v4) / numShaderPipes();
  value = percent(v6 / v5);
  return true;
}

A8xVerticesShadedPerSecond::A8xVerticesShadedPerSecond(int device_id,
                                                       double max_frequency)
    : A8xMetric(
          "Vertices Shaded / Second",
          "Number of vertices submitted to the shader engine, per second.",
          "/s", device_id, max_frequency) {
  add_required_countable("PC", 0x49);
  add_required_countable("BV_PC", 0x49);
}

bool A8xVerticesShadedPerSecond::get_computed_value(double &value,
                                                    double timespan) {
  double v3, v4;
  if (!read_countable("PC", 0x49, v3) || !read_countable("BV_PC", 0x49, v4)) {
    return false;
  }
  value = (v3 + v4) / timespan;
  return true;
}

A8xFragmentsShadedPerSecond::A8xFragmentsShadedPerSecond(int device_id,
                                                         double max_frequency)
    : A8xMetric(
          "Fragments Shaded / Second",
          "Number of fragments submitted to the shader engine, per second.",
          "/s", device_id, max_frequency) {
  add_required_countable(5);
}

bool A8xFragmentsShadedPerSecond::get_computed_value(double &value,
                                                     double timespan) {
  double v3;
  if (!read_countable(5, v3)) {
    return false;
  }
  value = v3 / timespan;
  return true;
}

A8xVertexInstructionsPerSecond::A8xVertexInstructionsPerSecond(
    int device_id, double max_frequency)
    : A8xMetric(
          "Vertex Instructions / Second",
          "Total number of scalar vertex shader instructions issued, per "
          "second. Includes full precision ALU vertex instructions and EFU "
          "vertex instructions. Does not include medium precision "
          "instructions (since they are not used for vertex shaders). Does "
          "not include vertex fetch or texture fetch instructions.",
          "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x22);
  add_required_countable("BV_SP", 0x22);
  add_required_countable("SP", 0x23);
  add_required_countable("BV_SP", 0x23);
}

bool A8xVertexInstructionsPerSecond::get_computed_value(double &value,
                                                        double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("SP", 0x22, v3) || !read_countable("BV_SP", 0x22, v4) ||
      !read_countable("SP", 0x23, v5) || !read_countable("BV_SP", 0x23, v6)) {
    return false;
  }
  value = (v3 + v4 + v5 + v6) * 4.0 / timespan;
  return true;
}

A8xFragmentInstructionsPerSecond::A8xFragmentInstructionsPerSecond(
    int device_id, double max_frequency)
    : A8xMetric(
          "Fragment Instructions / Second",
          "Total number of fragment shader instructions issued, per second. "
          "Reported as full precision scalar ALU instructions - 2 medium "
          "precision instructions equal 1 full precision instruction. Also "
          "includes interpolation instructions (which are executed on the "
          "ALU hardware) and EFU (Elementary Function Unit) instructions. "
          "Does not include texture fetch instructions.",
          "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x27);
  add_required_countable("SP", 0x28);
  add_required_countable("SP", 0x29);
}

bool A8xFragmentInstructionsPerSecond::get_computed_value(double &value,
                                                          double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0x27, v3) || !read_countable("SP", 0x28, v4) ||
      !read_countable("SP", 0x29, v5)) {
    return false;
  }
  value = (v5 + v5 + (v3 + v4) * 4.0) / timespan;
  return true;
}

A8xFragmentALUInstructionsPerSec_Full::A8xFragmentALUInstructionsPerSec_Full(
    int device_id, double max_frequency)
    : A8xMetric("Fragment ALU Instructions / Sec (Full)",
                "Total number of full precision fragment shader instructions "
                "issued, per second. Does not include medium precision "
                "instructions or texture fetch instructions.",
                "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x28);
}

bool A8xFragmentALUInstructionsPerSec_Full::get_computed_value(
    double &value, double timespan) {
  double v3;
  if (!read_countable("SP", 0x28, v3)) {
    return false;
  }
  value = v3 * 4.0 / timespan;
  return true;
}

A8xFragmentALUInstructionsPerSec_Half::A8xFragmentALUInstructionsPerSec_Half(
    int device_id, double max_frequency)
    : A8xMetric("Fragment ALU Instructions / Sec (Half)",
                "Total number of half precision Scalar fragment shader "
                "instructions issued, per second. Does not include full "
                "precision instructions or texture fetch instructions.",
                "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x29);
}

bool A8xFragmentALUInstructionsPerSec_Half::get_computed_value(
    double &value, double timespan) {
  double v3;
  if (!read_countable("SP", 0x29, v3)) {
    return false;
  }
  value = v3 * 4.0 / timespan;
  return true;
}

A8xFragmentInterpolationInstructionsPerSecond::
    A8xFragmentInterpolationInstructionsPerSecond(int device_id,
                                                  double max_frequency)
    : A8xMetric("Fragment Interpolation Instructions / Second",
                "Total number of Scalar fragment shader Interpolation "
                "instructions issued, per second.",
                "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x2A);
}

bool A8xFragmentInterpolationInstructionsPerSecond::get_computed_value(
    double &value, double timespan) {
  double v3;
  if (!read_countable("SP", 0x2A, v3)) {
    return false;
  }
  value = v3 * 4.0 / timespan;
  return true;
}

A8xFragmentEFUInstructionsPerSecond::A8xFragmentEFUInstructionsPerSecond(
    int device_id, double max_frequency)
    : A8xMetric("Fragment EFU Instructions / Second",
                "Total number of Scalar fragment shader Elementary Function "
                "Unit (EFU) instructions issued, per second. These include "
                "math functions like sin, cos, pow, etc.",
                "/s", device_id, max_frequency) {
  add_required_countable("SP", 0x27);
}

bool A8xFragmentEFUInstructionsPerSecond::get_computed_value(double &value,
                                                             double timespan) {
  double v3;
  if (!read_countable("SP", 0x27, v3)) {
    return false;
  }
  value = v3 * 4.0 / timespan;
  return true;
}

A8xTexturesPerVertex::A8xTexturesPerVertex(int device_id, double max_frequency)
    : A8xMetric("Textures / Vertex",
                "Average number of textures referenced per vertex.", "",
                device_id, max_frequency) {
  add_required_countable("PC", 0x49);
  add_required_countable("BV_PC", 0x49);
  add_required_countable("SP", 0x21);
  add_required_countable("BV_SP", 0x21);
}

bool A8xTexturesPerVertex::get_computed_value(double &value, double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("PC", 0x49, v3) || !read_countable("BV_PC", 0x49, v4) ||
      !read_countable("SP", 0x21, v5) || !read_countable("BV_SP", 0x21, v6)) {
    return false;
  }
  value = (v5 + v6) * 4.0 / (v3 + v4);
  return true;
}

A8xTexturesPerFragment::A8xTexturesPerFragment(int device_id,
                                               double max_frequency)
    : A8xMetric("Textures / Fragment",
                "Average number of textures referenced per fragment.", "",
                device_id, max_frequency) {
  add_required_countable("SP", 0x21);
  add_required_countable("TP", 0xB);
  add_required_countable(5);
}

bool A8xTexturesPerFragment::get_computed_value(double &value,
                                                double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0x21, v3) || !read_countable("TP", 0xB, v4) ||
      !read_countable(5, v5)) {
    return false;
  }
  value = (v4 - v3 * 4.0) / v5;
  return true;
}

A8xALUPerVertex::A8xALUPerVertex(int device_id, double max_frequency)
    : A8xMetric(
          "ALU / Vertex",
          "Average number of vertex scalar shader ALU instructions issued "
          "per shaded vertex. Does not include fragment shader instructions.",
          "", device_id, max_frequency) {
  add_required_countable("PC", 0x49);
  add_required_countable("BV_PC", 0x49);
  add_required_countable("SP", 0x23);
  add_required_countable("BV_SP", 0x23);
}

bool A8xALUPerVertex::get_computed_value(double &value, double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("PC", 0x49, v3) || !read_countable("BV_PC", 0x49, v4) ||
      !read_countable("SP", 0x23, v5) || !read_countable("BV_SP", 0x23, v6)) {
    return false;
  }
  value = (v5 + v6) * 4.0 / (v3 + v4);
  return true;
}

A8xALUPerFragment::A8xALUPerFragment(int device_id, double max_frequency)
    : A8xMetric("ALU / Fragment",
                "Average number of scalar fragment shader ALU "
                "instructions issued per "
                "shaded fragment, expressed as full precision AL"
                "Us (2 mediump = 1 fullp).\n"
                "Includes interpolation instruction.  Does not "
                "include vertex shader "
                "instructions.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x28);
  add_required_countable("SP", 0x29);
  add_required_countable(0);
}

bool A8xALUPerFragment::get_computed_value(double &value, double timespan) {
  double v3, v4, v5;
  if (!read_countable("SP", 0x28, v3) || !read_countable("SP", 0x29, v4) ||
      !read_countable(0, v5)) {
    return false;
  }
  value = (v3 + v4 * 0.5) / v5;
  return true;
}

A8xEFUPerFragment::A8xEFUPerFragment(int device_id, double max_frequency)
    : A8xMetric("EFU / Fragment",
                "Average number of scalar fragment shader EFU "
                "instructions issued per shaded fragment.\n"
                "Does not include Vertex EFU instructions",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x27);
  add_required_countable(0);
}

bool A8xEFUPerFragment::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x27, v3) || !read_countable(0, v4)) {
    return false;
  }
  value = v3 / v4;
  return true;
}

A8xEFUPerVertex::A8xEFUPerVertex(int device_id, double max_frequency)
    : A8xMetric(
          "EFU / Vertex",
          "Average number of scalar vertex shader EFU instructions issued "
          "per shaded vertex. Does not include fragment EFU instructions.",
          "", device_id, max_frequency) {
  add_required_countable("PC", 0x49);
  add_required_countable("BV_PC", 0x49);
  add_required_countable("SP", 0x22);
  add_required_countable("BV_SP", 0x22);
}

bool A8xEFUPerVertex::get_computed_value(double &value, double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("PC", 0x49, v3) || !read_countable("BV_PC", 0x49, v4) ||
      !read_countable("SP", 0x22, v5) || !read_countable("BV_SP", 0x22, v6)) {
    return false;
  }
  value = (v5 + v6) * 4.0 / (v3 + v4);
  return true;
}

A8xInterpolationInstructionsPerFragment::
    A8xInterpolationInstructionsPerFragment(int device_id, double max_frequency)
    : A8xMetric("Interpolation Instructions / Fragment",
                "Average number of barycentric interpolation scalar "
                "instructions issued per shaded fragment.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x2A);
  add_required_countable(0);
}

bool A8xInterpolationInstructionsPerFragment::get_computed_value(
    double &value, double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x2A, v3) || !read_countable(0, v4)) {
    return false;
  }
  value = v3 / v4;
  return true;
}

A8xPercentTimeShadingFragments::A8xPercentTimeShadingFragments(
    int device_id, double max_frequency)
    : A8xMetric("% Time Shading Fragments",
                "Amount of time spent shading fragments compared to the "
                "total time spent shading everything.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x4A);
  add_required_countable("SP", 0x4C);
  add_required_countable("BV_SP", 0x4C);
  add_required_countable("SP", 0x4E);
}

bool A8xPercentTimeShadingFragments::get_computed_value(double &value,
                                                        double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("SP", 0x4A, v3) || !read_countable("SP", 0x4C, v4) ||
      !read_countable("BV_SP", 0x4C, v5) || !read_countable("SP", 0x4E, v6)) {
    return false;
  }
  value = percent((v3 - v6) / (v4 + v5 + v3));
  return true;
}

A8xPercentTimeShadingVertices::A8xPercentTimeShadingVertices(
    int device_id, double max_frequency)
    : A8xMetric("% Time Shading Vertices",
                "Amount of time spent shading vertices compared to the total "
                "time spent shading everything.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x4A);
  add_required_countable("BV_SP", 0x4A);
  add_required_countable("SP", 0x4C);
  add_required_countable("BV_SP", 0x4C);
}

bool A8xPercentTimeShadingVertices::get_computed_value(double &value,
                                                       double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("SP", 0x4A, v3) || !read_countable("BV_SP", 0x4A, v4) ||
      !read_countable("SP", 0x4C, v5) || !read_countable("BV_SP", 0x4C, v6)) {
    return false;
  }
  value = percent((v5 + v6) / (v3 + v4 + v5 + v6));
  return true;
}

A8xPercentTimeCompute::A8xPercentTimeCompute(int device_id,
                                             double max_frequency)
    : A8xMetric("% Time Compute",
                "Amount of time spent in compute work compared to the total "
                "time spent shading everything.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x4A);
  add_required_countable("SP", 0x4C);
  add_required_countable("BV_SP", 0x4C);
  add_required_countable("SP", 0x4E);
}

bool A8xPercentTimeCompute::get_computed_value(double &value, double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("SP", 0x4A, v3) || !read_countable("SP", 0x4C, v4) ||
      !read_countable("BV_SP", 0x4C, v5) || !read_countable("SP", 0x4E, v6)) {
    return false;
  }
  value = percent(v6 / (v4 + v5 + v3));
  return true;
}

A8xPercentShaderALUCapacityUtilized::A8xPercentShaderALUCapacityUtilized(
    int device_id, double max_frequency)
    : A8xMetric(
          "% Shader ALU Capacity Utilized",
          "Percent of maximum shader capacity (ALU operations) utilized. For "
          "each cycle that the shaders are working, the average percentage "
          "of the total shader ALU capacity that is utilized for that cycle.",
          "%", device_id, max_frequency) {
  add_required_countable("SP", 1);
  add_required_countable_only_for_lopc("BV_SP", 1);
  add_required_countable("SP", 0x23);
  add_required_countable("BV_SP", 0x23);
  add_required_countable("SP", 0x28);
  add_required_countable("SP", 0x29);
}

bool A8xPercentShaderALUCapacityUtilized::get_computed_value(double &value,
                                                             double timespan) {
  // ida 逆向的代码不可读
  double sp_cycles_1, bv_sp_cycles_1, sp_cycles_0x23, bv_sp_cycles_0x23,
      sp_cycles_0x28, sp_cycles_0x29;
  if (!read_countable("SP", 1, sp_cycles_1) ||
      !read_countable_only_for_lopc("BV_SP", 1, bv_sp_cycles_1) ||
      !read_countable("SP", 0x23, sp_cycles_0x23) ||
      !read_countable("BV_SP", 0x23, bv_sp_cycles_0x23) ||
      !read_countable("SP", 0x28, sp_cycles_0x28) ||
      !read_countable("SP", 0x29, sp_cycles_0x29)) {
    return false;
  }

  // 总活跃周期 = SP[1] + BV_SP[1]
  double total_active_cycles = sp_cycles_1 + bv_sp_cycles_1;

  // 计算某种ALU操作数
  // 公式: D2 = (sp_cycles_0x29 * 4.0 * 0.5) + ((sp_cycles_0x23 +
  // bv_sp_cycles_0x23 + sp_cycles_0x28) * 4.0)
  double temp1 = sp_cycles_0x29 * 4.0 * 0.5; // 简化: sp_cycles_0x29 * 2.0
  double temp2 = (sp_cycles_0x23 + bv_sp_cycles_0x23 + sp_cycles_0x28) * 4.0;
  double alu_operations = temp1 + temp2; // 实际执行的ALU操作数

  // 获取硬件配置
  double shader_pipes = numShaderPipes();
  double alu_per_pipe = numAluPerShaderPipe();

  // 计算理论最大ALU操作数
  double total_alu_units = shader_pipes * alu_per_pipe; // 总ALU数量
  double max_alu_operations =
      total_alu_units * total_active_cycles; // 理论最大操作数

  // 计算利用率百分比: 实际ALU操作数 / 理论最大ALU操作数
  double utilization = alu_operations / max_alu_operations;

  value = percent(utilization);
  return true;
}

A8xPercentKernelALUCapacityUtilized::A8xPercentKernelALUCapacityUtilized(
    int device_id, double max_frequency)
    : A8xMetric(
          "% Kernel ALU Capacity Utilized",
          "Percent of maximum kernel capacity (ALU operations) utilized.\n"
          "For each cycle that the ALUs are working, the average percentage "
          "of the "
          "total ALU capacity that is utilized for that cycle.",
          "%", device_id, max_frequency) {
  add_required_countable("SP", 1);
  add_required_countable("SP", 0x28);
  add_required_countable("SP", 0x29);
}

bool A8xPercentKernelALUCapacityUtilized::get_computed_value(double &value,
                                                             double timespan) {
  double d8, d9, d0;
  if (!read_countable("SP", 1, d8) || !read_countable("SP", 0x28, d9) ||
      !read_countable("SP", 0x29, d0)) {
    return false;
  }

  // 数学运算
  double numerator = d9 * 4.0 + d0 * 2.0; // d9 * 4.0 + d0 * 2.0
  double denominator = numAluPerShaderPipe() * d8;

  // 简化公式（数学等价，但汇编确实执行了除以d3的操作）
  double utilization = numerator / denominator;

  value = percent(utilization);
  return true;
}

A8xPercentTimeALUsWorking::A8xPercentTimeALUsWorking(int device_id,
                                                     double max_frequency)
    : A8xMetric("% Time ALUs Working",
                "Percentage of time the ALUs are working while the "
                "Shaders are busy.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 1);
  add_required_countable_only_for_lopc("BV_SP", 1);
  add_required_countable("SP", 2);
  add_required_countable_only_for_lopc("BV_SP", 2);
}

bool A8xPercentTimeALUsWorking::get_computed_value(double &value,
                                                   double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("SP", 1, v3) ||
      !read_countable_only_for_lopc("BV_SP", 1, v4) ||
      !read_countable("SP", 2, v5) ||
      !read_countable_only_for_lopc("BV_SP", 2, v6)) {
    return false;
  }

  value = percent((v5 + v6) * 0.5 / (v4 + v3));
  return true;
}

A8xPercentTimeEFUsWorking::A8xPercentTimeEFUsWorking(int device_id,
                                                     double max_frequency)
    : A8xMetric("% Time EFUs Working",
                "Percentage of time the EFUs are working while the Shaders "
                "are busy.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 1);
  add_required_countable_only_for_lopc("BV_SP", 1);
  add_required_countable("SP", 0x97);
  add_required_countable_only_for_lopc("BV_SP", 0x97);
}

bool A8xPercentTimeEFUsWorking::get_computed_value(double &value,
                                                   double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("SP", 1, v3) ||
      !read_countable_only_for_lopc("BV_SP", 1, v4) ||
      !read_countable("SP", 0x97, v5) ||
      !read_countable_only_for_lopc("BV_SP", 0x97, v6)) {
    return false;
  }
  if ((unsigned int)(device_id_ - 44) > 0xE) {
    return false;
  }
  value = percent((v5 + v6) / (v4 + v3));
  return true;
}

A8xPercentNearestFiltered::A8xPercentNearestFiltered(int device_id,
                                                     double max_frequency)
    : A8xMetric(
          "% Nearest Filtered",
          "Percent of texels filtered using the 'Nearest' sampling method.",
          "%", device_id, max_frequency) {
  add_required_countable("TP", 0xB);
  add_required_countable("BV_TP", 0xB);
  add_required_countable("TP", 0x1A);
  add_required_countable("BV_TP", 0x1A);
}

bool A8xPercentNearestFiltered::get_computed_value(double &value,
                                                   double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("TP", 0xB, v3) || !read_countable("BV_TP", 0xB, v4) ||
      !read_countable("TP", 0x1A, v5) || !read_countable("BV_TP", 0x1A, v6)) {
    return false;
  }
  value = percent((v5 + v6) / (v4 + v3));
  return true;
}

A8xPercentLinearFiltered::A8xPercentLinearFiltered(int device_id,
                                                   double max_frequency)
    : A8xMetric(
          "% Linear Filtered",
          "Percent of texels filtered using the 'Linear' sampling method.", "%",
          device_id, max_frequency) {
  add_required_countable("TP", 0xB);
  add_required_countable("BV_TP", 0xB);
  add_required_countable("TP", 0x1B);
  add_required_countable("BV_TP", 0x1B);
}

bool A8xPercentLinearFiltered::get_computed_value(double &value,
                                                  double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("TP", 0xB, v3) || !read_countable("BV_TP", 0xB, v4) ||
      !read_countable("TP", 0x1B, v5) || !read_countable("BV_TP", 0x1B, v6)) {
    return false;
  }
  value = percent((v5 + v6) / (v4 + v3));
  return true;
}

A8xPercentAnisotropicFiltered::A8xPercentAnisotropicFiltered(
    int device_id, double max_frequency)
    : A8xMetric("% Anisotropic Filtered",
                "Percent of texels filtered using the 'Anisotropic' sampling "
                "method.",
                "%", device_id, max_frequency) {
  add_required_countable("TP", 0xB);
  add_required_countable("BV_TP", 0xB);
  add_required_countable("TP", 0x1D);
  add_required_countable("BV_TP", 0x1D);
}

bool A8xPercentAnisotropicFiltered::get_computed_value(double &value,
                                                       double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("TP", 0xB, v3) || !read_countable("BV_TP", 0xB, v4) ||
      !read_countable("TP", 0x1D, v5) || !read_countable("BV_TP", 0x1D, v6)) {
    return false;
  }
  value = percent((v5 + v6) / (v4 + v3));
  return true;
}

A8xPercentNonBaseLevelTextures::A8xPercentNonBaseLevelTextures(
    int device_id, double max_frequency)
    : A8xMetric("% Non-Base Level Textures",
                "Percent of texels coming from a non-base MIP level.", "%",
                device_id, max_frequency) {
  add_required_countable("TP", 0xB);
  add_required_countable("BV_TP", 0xB);
  add_required_countable("TP", 0x1E);
  add_required_countable("BV_TP", 0x1E);
}

bool A8xPercentNonBaseLevelTextures::get_computed_value(double &value,
                                                        double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("TP", 0xB, v3) || !read_countable("BV_TP", 0xB, v4) ||
      !read_countable("TP", 0x1E, v5) || !read_countable("BV_TP", 0x1E, v6)) {
    return false;
  }
  value = percent((v3 + v4 - (v5 + v6)) / (v3 + v4));
  return true;
}

A8xPercentTexturePipesBusy::A8xPercentTexturePipesBusy(int device_id,
                                                       double max_frequency)
    : A8xMetric("% Texture Pipes Busy",
                "Percentage of time that any texture pipe is busy.", "%",
                device_id, max_frequency) {
  add_required_countable("TP", 1);
  add_required_countable_only_for_lopc("BV_TP", 1);
  add_required_countable("RBBM", 3);
}

bool A8xPercentTexturePipesBusy::get_computed_value(double &value,
                                                    double timespan) {
  double v3, v4, v5;
  if (!read_countable("TP", 1, v3) ||
      !read_countable_only_for_lopc("BV_TP", 1, v4) ||
      !read_countable("RBBM", 3, v5)) {
    return false;
  }
  double v6 = (v3 + v4) / numTexturePipes();
  value = percent(v6 / v5);
  return true;
}

A8xPercentWaveContextOccupancy::A8xPercentWaveContextOccupancy(
    int device_id, double max_frequency)
    : A8xMetric("% Wave Context Occupancy",
                "Average percentage of wave context occupancy per cycle.", "%",
                device_id, max_frequency) {
  add_required_countable("SP", 8);
  add_required_countable("SP", 9);
}

bool A8xPercentWaveContextOccupancy::get_computed_value(double &value,
                                                        double timespan) {
  double v3, v4;
  if (!read_countable("SP", 8, v3) || !read_countable("SP", 9, v4)) {
    return false;
  }
  value = percent(v3 / v4 * 0.03125);
  return true;
}

A8xPercentRTUBusy::A8xPercentRTUBusy(int device_id, double max_frequency)
    : A8xMetric("% RTU Busy",
                "Percentage of time that Ray Tracing Unit in SP is busy "
                "compared to whole SP.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x7D);
  add_required_countable("SP", 1);
}

bool A8xPercentRTUBusy::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x7D, v3) || !read_countable("SP", 1, v4)) {
    return false;
  }
  value = percent(v3 / v4);
  return true;
}

A8xRTURayBoxIntersectionsPerInstruction::
    A8xRTURayBoxIntersectionsPerInstruction(int device_id, double max_frequency)
    : A8xMetric("RTU Ray Box Intersections Per Instruction",
                "Number of Ray Box intersections per instruction.", "",
                device_id, max_frequency) {
  add_required_countable("SP", 0x94);
  add_required_countable("SP", 0x7A);
}

bool A8xRTURayBoxIntersectionsPerInstruction::get_computed_value(
    double &value, double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x94, v3) || !read_countable("SP", 0x7A, v4)) {
    return false;
  }
  value = v3 / v4;
  return true;
}

A8xRTURayTriangleIntersectionsPerInstruction::
    A8xRTURayTriangleIntersectionsPerInstruction(int device_id,
                                                 double max_frequency)
    : A8xMetric("RTU Ray Triangle Intersections Per Instruction",
                "Number of Ray Triangle intersections per instruction.", "",
                device_id, max_frequency) {
  add_required_countable("SP", 0x95);
  add_required_countable("SP", 0x7A);
}

bool A8xRTURayTriangleIntersectionsPerInstruction::get_computed_value(
    double &value, double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x95, v3) || !read_countable("SP", 0x7A, v4)) {
    return false;
  }
  value = v3 / v4;
  return true;
}

A8xAvgBVHFetchLatencyCycles::A8xAvgBVHFetchLatencyCycles(int device_id,
                                                         double max_frequency)
    : A8xMetric("Average BVH Fetch Latency Cycles",
                "The Average BVH Fetch Latency cycles is the latency "
                "counted from start "
                "of BVH query request till getting BVH Query r"
                "esult back. We want this value to be much less than "
                "the RTU Busy cycles "
                "to know that there is no bottleneck present "
                "for BVH nodes fetch.",
                "cycles", device_id, max_frequency) {
  add_required_countable("SP", 0x8B);
  add_required_countable("SP", 0x8C);
}

bool A8xAvgBVHFetchLatencyCycles::get_computed_value(double &value,
                                                     double timespan) {
  double v3, v4;
  if (!read_countable("SP", 0x8B, v3) || !read_countable("SP", 0x8C, v4)) {
    return false;
  }
  value = v3 / v4;
  return true;
}

A8xReadTotalBW::A8xReadTotalBW(int device_id, double max_frequency)
    : A8xMetric(
          "Read Total (Bytes/sec)",
          "Total number of bytes read by the GPU from memory, per second.",
          "bytes/s", device_id, max_frequency) {
  add_required_countable(2);
}

bool A8xReadTotalBW::get_computed_value(double &value, double timespan) {
  double read_beats_total = 0.0;
  if (!read_countable(2, read_beats_total)) {
    value = 0.0;
    return false;
  }
  double bytes_per_beat = 32.0;
  if (device_id_ - 44 >= 0xF) {
    bytes_per_beat = 0.0;
  }
  value = read_beats_total * bytes_per_beat / timespan;
  return true;
}

A8xWriteTotalBW::A8xWriteTotalBW(int device_id, double max_frequency)
    : A8xMetric(
          "Write Total (Bytes/sec)",
          "Total number of bytes written by the GPU to memory, per second.",
          "bytes/s", device_id, max_frequency) {
  add_required_countable(3);
}

bool A8xWriteTotalBW::get_computed_value(double &value, double timespan) {
  double write_beats_total = 0.0;
  if (!read_countable(3, write_beats_total)) {
    value = 0.0;
    return false;
  }
  double bytes_per_beat = 32.0;
  if (device_id_ - 44 >= 0xF) {
    bytes_per_beat = 0.0;
  }
  value = write_beats_total * bytes_per_beat / timespan;
  return true;
}

A8xTextureMemoryReadBW::A8xTextureMemoryReadBW(int device_id,
                                               double max_frequency)
    : A8xMetric("Texture Memory Read BW (Bytes/Second)",
                "Bytes of texture data read from memory per second. Includes "
                "bytes of platform compressed texture data read from memory.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 26);
  add_required_countable("CMP", 8);
}

bool A8xTextureMemoryReadBW::get_computed_value(double &value,
                                                double timespan) {
  double v4, v5;
  if (!read_countable("UCHE", 0x1A, v4) || !read_countable("CMP", 8, v5)) {
    return false;
  }
  value = (v4 + v5) / timespan * 32.0;
  return true;
}

A8xUBWCTextureMemoryReadBW::A8xUBWCTextureMemoryReadBW(int device_id,
                                                       double max_frequency)
    : A8xMetric("UBWC Texture Memory Read BW (Bytes/Second)",
                "Bytes of UBWC compressed texture data read from memory per "
                "second.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("CMP", 8);
}

bool A8xUBWCTextureMemoryReadBW::get_computed_value(double &value,
                                                    double timespan) {
  double v3;
  if (!read_countable("CMP", 8, v3)) {
    return false;
  }
  value = v3 / timespan * 32.0;
  return true;
}

A8xVertexMemoryRead::A8xVertexMemoryRead(int device_id, double max_frequency)
    : A8xMetric("Vertex Memory Read (Bytes/Second)",
                "Bytes of vertex data read from memory per second.", "bytes/s",
                device_id, max_frequency) {
  add_required_countable("UCHE", 27);
}

bool A8xVertexMemoryRead::get_computed_value(double &value, double timespan) {
  double v3;
  if (!read_countable("UCHE", 0x1B, v3)) {
    return false;
  }
  value = v3 / timespan * 32.0;
  return true;
}

A8xSPMemoryRead::A8xSPMemoryRead(int device_id, double max_frequency)
    : A8xMetric("SP Memory Read (Bytes/Second)",
                "Bytes of data read from memory by the Shader Processors, "
                "per second.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 25);
}

bool A8xSPMemoryRead::get_computed_value(double &value, double timespan) {
  double v3;
  if (!read_countable("UCHE", 0x19, v3)) {
    return false;
  }
  value = v3 / timespan * 32.0;
  return true;
}

A8xAvgBytesPerFragment::A8xAvgBytesPerFragment(int device_id,
                                               double max_frequency)
    : A8xMetric("Avg Bytes / Fragment",
                "Average number of bytes transferred from main memory "
                "for each fragment.",
                "", device_id, max_frequency) {
  add_required_countable("UCHE", 26);
  add_required_countable(5);
}

bool A8xAvgBytesPerFragment::get_computed_value(double &value,
                                                double timespan) {
  double v3, v4;
  if (!read_countable("UCHE", 0x1A, v3) || !read_countable(5, v4)) {
    return false;
  }
  value = v3 * 32.0 / v4;
  return true;
}

A8xAvgBytesPerVertex::A8xAvgBytesPerVertex(int device_id, double max_frequency)
    : A8xMetric("Avg Bytes / Vertex",
                "Average number of bytes transferred from main memory "
                "for each vertex.",
                "", device_id, max_frequency) {
  add_required_countable("UCHE", 27);
  add_required_countable("PC", 0x49);
  add_required_countable("BV_PC", 0x49);
}

bool A8xAvgBytesPerVertex::get_computed_value(double &value, double timespan) {
  double v3, v4, v5;
  if (!read_countable("UCHE", 0x1B, v3) || !read_countable("PC", 0x49, v4) ||
      !read_countable("BV_PC", 0x49, v5)) {
    return false;
  }
  value = v3 * 32.0 / (v4 + v5);
  return true;
}

A8xVisStreamWrites::A8xVisStreamWrites(int device_id, double max_frequency)
    : A8xMetric("VisStream Writes (Bytes/sec)",
                "Total number of bytes written by the Visibility Stream "
                "Compressors to memory, per second.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 24);
}

bool A8xVisStreamWrites::get_computed_value(double &value, double timespan) {
  double v3;
  if (!read_countable("UCHE", 0x18, v3)) {
    return false;
  }
  value = v3 / timespan * 16.0;
  return true;
}

A8xAvgMemoryLatencyCycles::A8xAvgMemoryLatencyCycles(int device_id,
                                                     double max_frequency)
    : A8xMetric("Avg Memory Latency Cycles",
                "Average number of GPU cycles taken to fetch memory into the "
                "L2 cache from system memory.",
                "cycles", device_id, max_frequency) {
  add_required_countable("UCHE", 7);
  add_required_countable("UCHE", 8);
  add_required_countable("UCHE", 9);
  add_required_countable("UCHE", 0xA);
}

bool A8xAvgMemoryLatencyCycles::get_computed_value(double &value,
                                                   double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("UCHE", 7, v3) || !read_countable("UCHE", 8, v4) ||
      !read_countable("UCHE", 9, v5) || !read_countable("UCHE", 0xA, v6)) {
    return false;
  }
  value = (v3 + v6) / (v4 + v5);
  return true;
}

A8xPreemptionsPerSecond::A8xPreemptionsPerSecond(int device_id,
                                                 double max_frequency)
    : A8xMetric("Preemptions / Second",
                "The number of GPU preemptions that occurred, per second.",
                "/s", device_id, max_frequency) {
  add_required_countable("CP", 4);
  add_required_countable_only_for_lopc("BV_CP", 4);
}

bool A8xPreemptionsPerSecond::get_computed_value(double &value,
                                                 double timespan) {
  double v3, v4;
  if (!read_countable("CP", 4, v3) ||
      !read_countable_only_for_lopc("BV_CP", 4, v4)) {
    return false;
  }
  value = (v3 + v4) * 0.5 / timespan;
  return true;
}

A8xAvgPreemptionDelay::A8xAvgPreemptionDelay(int device_id,
                                             double max_frequency)
    : A8xMetric("Avg Preemption Delay",
                "Average time (us) from the preemption request to preemption "
                "start.",
                "us", device_id, max_frequency) {
  add_required_countable("CP", 5);
  add_required_countable_only_for_lopc("BV_CP", 5);
  add_required_countable("CP", 4);
  add_required_countable_only_for_lopc("BV_CP", 4);
  add_required_countable("CP", 1);
  add_required_countable_only_for_lopc("BV_CP", 1);
  add_required_countable("ALWAYSON", 0);
}

bool A8xAvgPreemptionDelay::get_computed_value(double &value, double timespan) {
  double v3, v4, v5, v6, v7, v8, v9;
  if (!read_countable("CP", 5, v3) ||
      !read_countable_only_for_lopc("BV_CP", 5, v4) ||
      !read_countable("CP", 4, v5) ||
      !read_countable_only_for_lopc("BV_CP", 4, v6) ||
      !read_countable("CP", 1, v7) ||
      !read_countable_only_for_lopc("BV_CP", 1, v8) ||
      !read_countable("ALWAYSON", 0, v9)) {
    return false;
  }
  if ((v5 + v6) <= 0.0) {
    value = 0.0;
    return true;
  } else {
    value =
        (v3 + v4 + v3 + v4) / (v5 + v6) / ((v7 + v8) / 1000.0 / (v9 / 19200.0));
    return true;
  }
}

A8xAvgPreemptionSaveTime::A8xAvgPreemptionSaveTime(int device_id,
                                                   double max_frequency)
    : A8xMetric("Avg Preemption Save Time",
                "Average time (us) to save state for preemption.", "us",
                device_id, max_frequency) {
  add_required_countable("CP", 6);
  add_required_countable_only_for_lopc("BV_CP", 6);
  add_required_countable("CP", 4);
  add_required_countable_only_for_lopc("BV_CP", 4);
  add_required_countable("CP", 1);
  add_required_countable_only_for_lopc("BV_CP", 1);
  add_required_countable("ALWAYSON", 0);
}

bool A8xAvgPreemptionSaveTime::get_computed_value(double &value,
                                                  double timespan) {
  double v3, v4, v5, v6, v7, v8, v9;
  if (!read_countable("CP", 6, v3) ||
      !read_countable_only_for_lopc("BV_CP", 6, v4) ||
      !read_countable("CP", 4, v5) ||
      !read_countable_only_for_lopc("BV_CP", 4, v6) ||
      !read_countable("CP", 1, v7) ||
      !read_countable_only_for_lopc("BV_CP", 1, v8) ||
      !read_countable("ALWAYSON", 0, v9)) {
    return false;
  }
  if ((v5 + v6) <= 0.0) {
    value = 0.0;
    return true;
  } else {
    value =
        (v3 + v4 + v3 + v4) / (v5 + v6) / ((v7 + v8) / 1000.0 / (v9 / 19200.0));
    return true;
  }
}

A8xAvgPreemptionRestoreTime::A8xAvgPreemptionRestoreTime(int device_id,
                                                         double max_frequency)
    : A8xMetric("Avg Preemption Restore Time",
                "Average time (us) to restore preemption state.", "us",
                device_id, max_frequency) {
  add_required_countable("CP", 7);
  add_required_countable_only_for_lopc("BV_CP", 7);
  add_required_countable("CP", 4);
  add_required_countable_only_for_lopc("BV_CP", 4);
  add_required_countable("CP", 1);
  add_required_countable_only_for_lopc("BV_CP", 1);
  add_required_countable("ALWAYSON", 0);
}

bool A8xAvgPreemptionRestoreTime::get_computed_value(double &value,
                                                     double timespan) {
  double v3, v4, v5, v6, v7, v8, v9;
  if (!read_countable("CP", 7, v3) ||
      !read_countable_only_for_lopc("BV_CP", 7, v4) ||
      !read_countable("CP", 4, v5) ||
      !read_countable_only_for_lopc("BV_CP", 4, v6) ||
      !read_countable("CP", 1, v7) ||
      !read_countable_only_for_lopc("BV_CP", 1, v8) ||
      !read_countable("ALWAYSON", 0, v9)) {
    return false;
  }
  if ((v5 + v6) <= 0.0) {
    value = 0.0;
    return true;
  } else {
    value =
        (v3 + v4 + v3 + v4) / (v5 + v6) / ((v7 + v8) / 1000.0 / (v9 / 19200.0));
    return true;
  }
}

A8xPercentComputeKernelLoadCycles::A8xPercentComputeKernelLoadCycles(
    int device_id, double max_frequency)
    : A8xMetric("% Kernel Load Cycles",
                "Percentage of cycles used for a compute kernel loading; "
                "excludes execution cycles.",
                "%", device_id, max_frequency) {
  add_required_countable("CP", 1);
  add_required_countable_only_for_lopc("BV_CP", 1);
  add_required_countable("SP", 1);
  add_required_countable_only_for_lopc("BV_SP", 1);
  add_required_countable("RBBM", 3);
}

bool A8xPercentComputeKernelLoadCycles::get_computed_value(double &value,
                                                           double timespan) {
  double v3, v4, v5, v6, v7;
  if (!read_countable("CP", 1, v3) ||
      !read_countable_only_for_lopc("BV_CP", 1, v4) ||
      !read_countable("SP", 1, v5) ||
      !read_countable_only_for_lopc("BV_SP", 1, v6) ||
      !read_countable("RBBM", 3, v7)) {
    return false;
  }
  double v8 = numShaderPipes();
  value = percent((v7 - (v5 + v6) / v8) / (v3 + v4));
  return true;
}

A8xPercentGlobalBufferReadL2Hit::A8xPercentGlobalBufferReadL2Hit(
    int device_id, double max_frequency)
    : A8xMetric("% Global Buffer Read L2 Hit", "", "%", device_id,
                max_frequency) {
  add_required_countable("UCHE", 0x19);
  add_required_countable("UCHE", 0xB);
}

bool A8xPercentGlobalBufferReadL2Hit::get_computed_value(double &value,
                                                         double timespan) {
  double v3, v4;
  if (!read_countable("UCHE", 0x19, v3) || !read_countable("UCHE", 0xB, v4)) {
    return false;
  }
  if (v3 >= v4 * 2) {
    value = 0.0;
    return true;
  }
  value = percent(1.0 - v3 / (v4 * 2));
  return true;
}

A8xPercentGlobalBufferWriteL2Hit::A8xPercentGlobalBufferWriteL2Hit(
    int device_id, double max_frequency)
    : A8xMetric("% Global Buffer Write L2 Hit", "", "%", device_id,
                max_frequency) {
  add_required_countable("UCHE", 0x28);
  add_required_countable("UCHE", 0x15);
}

bool A8xPercentGlobalBufferWriteL2Hit::get_computed_value(double &value,
                                                          double timespan) {
  double v3, v4;
  if (!read_countable("UCHE", 0x28, v3) || !read_countable("UCHE", 0x15, v4)) {
    return false;
  }
  if (v3 >= v4) {
    value = 0.0;
    return true;
  }
  value = percent(1.0 - v3 / v4);
  return true;
}

A8xPercentImageReadL2Hit::A8xPercentImageReadL2Hit(int device_id,
                                                   double max_frequency)
    : A8xMetric(
          "% Image Read L2 Hit",
          "Percentage of total image read requests that were fulfilled by L2 "
          "cache "
          "hit which is populated by looking at the num"
          "ber of read requests that were forwarded to VBIF to read from the "
          "system memory.",
          "%", device_id, max_frequency) {
  add_required_countable("UCHE", 0x1A);
  add_required_countable("UCHE", 0xC);
}

bool A8xPercentImageReadL2Hit::get_computed_value(double &value,
                                                  double timespan) {
  double v3, v4;
  if (!read_countable("UCHE", 0x1A, v3) || !read_countable("UCHE", 0xC, v4)) {
    return false;
  }
  if (v3 >= v4 * 2) {
    value = 0.0;
    return true;
  }
  value = percent(1.0 - v3 / (v4 * 2));
  return true;
}

A8xLocalMemoryAtomicInstructions::A8xLocalMemoryAtomicInstructions(
    int device_id, double max_frequency)
    : A8xMetric("Local Memory Atomic Instructions",
                "Number of Local Memory Atomic Instructions executed by "
                "SP during a given sample period.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x1D);
}

bool A8xLocalMemoryAtomicInstructions::get_computed_value(double &value,
                                                          double timespan) {
  double v2;
  if (!read_countable("SP", 0x1D, v2)) {
    return false;
  }
  value = v2 * 4.0;
  return true;
}

A8xGlobalMemoryAtomicInstructions::A8xGlobalMemoryAtomicInstructions(
    int device_id, double max_frequency)
    : A8xMetric("Global Memory Atomic Instructions",
                "Number of Global Memory Atomic Instructions executed "
                "by SP during a given sample period.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x20);
}

bool A8xGlobalMemoryAtomicInstructions::get_computed_value(double &value,
                                                           double timespan) {
  double v2;
  if (!read_countable("SP", 0x20, v2)) {
    return false;
  }
  value = v2 * 4.0;
  return true;
}

A8xLocalMemoryLoadInstructions::A8xLocalMemoryLoadInstructions(
    int device_id, double max_frequency)
    : A8xMetric("Local Memory Load Instructions",
                "Number of Local Memory Load Instructions executed by "
                "SP during a given sample period.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x1B);
}

bool A8xLocalMemoryLoadInstructions::get_computed_value(double &value,
                                                        double timespan) {
  double v2;
  if (!read_countable("SP", 0x1B, v2)) {
    return false;
  }
  value = v2 * 4.0;
  return true;
}

A8xGlobalMemoryLoadInstructions::A8xGlobalMemoryLoadInstructions(
    int device_id, double max_frequency)
    : A8xMetric("Global Memory Load Instructions",
                "Number of Global Memory Load Instructions executed by "
                "SP during a given sample period.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x1E);
}

bool A8xGlobalMemoryLoadInstructions::get_computed_value(double &value,
                                                         double timespan) {
  double v2;
  if (!read_countable("SP", 0x1E, v2)) {
    return false;
  }
  value = v2 * 4.0;
  return true;
}

A8xLocalMemoryStoreInstructions::A8xLocalMemoryStoreInstructions(
    int device_id, double max_frequency)
    : A8xMetric("Local Memory Store Instructions",
                "Number of Local Memory Store Instructions executed by "
                "SP during a given sample period.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x1C);
}

bool A8xLocalMemoryStoreInstructions::get_computed_value(double &value,
                                                         double timespan) {
  double v2;
  if (!read_countable("SP", 0x1C, v2)) {
    return false;
  }
  value = v2 * 4.0;
  return true;
}

A8xGlobalMemoryStoreInstructions::A8xGlobalMemoryStoreInstructions(
    int device_id, double max_frequency)
    : A8xMetric("Global Memory Store Instructions",
                "Number of Global Memory Store Instructions executed by "
                "SP during a given sample period.",
                "", device_id, max_frequency) {
  add_required_countable("SP", 0x1F);
}

bool A8xGlobalMemoryStoreInstructions::get_computed_value(double &value,
                                                          double timespan) {
  double v2;
  if (!read_countable("SP", 0x1F, v2)) {
    return false;
  }
  value = v2 * 4.0;
  return true;
}

A8xAvgLoadStoreInstructionsPerCycle::A8xAvgLoadStoreInstructionsPerCycle(
    int device_id, double max_frequency)
    : A8xMetric("Avg Load-Store Instructions Per Cycle",
                "Number of average Load-Store instructions per cycle.", "",
                device_id, max_frequency) {
  add_required_countable("SP", 0x1B);
  add_required_countable("SP", 0x1C);
  add_required_countable("SP", 0x1E);
  add_required_countable("SP", 0x1F);
  add_required_countable("SP", 1);
  add_required_countable_only_for_lopc("BV_SP", 1);
}

bool A8xAvgLoadStoreInstructionsPerCycle::get_computed_value(double &value,
                                                             double timespan) {
  double v3, v4, v5, v6, v7, v8;
  if (!read_countable("SP", 0x1B, v3) || !read_countable("SP", 0x1C, v4) ||
      !read_countable("SP", 0x1E, v5) || !read_countable("SP", 0x1F, v6) ||
      !read_countable("SP", 1, v7) ||
      !read_countable_only_for_lopc("BV_SP", 1, v8)) {
    return false;
  }
  value = (v3 + v4 + v5 + v6) * 4.0 / (v7 + v8);
  return true;
}

A8xLoadStoreUtilization::A8xLoadStoreUtilization(int device_id,
                                                 double max_frequency)
    : A8xMetric("Load-Store Utilization",
                "Percentage of the Load-Store unit is utilized compared to "
                "theoretical Load/Store throughput.",
                "%", device_id, max_frequency) {
  add_required_countable("SP", 0x3F);
  add_required_countable_only_for_lopc("BV_SP", 0x3F);
  add_required_countable("SP", 1);
  add_required_countable_only_for_lopc("BV_SP", 1);
}

bool A8xLoadStoreUtilization::get_computed_value(double &value,
                                                 double timespan) {
  double v3, v4, v5, v6;
  if (!read_countable("SP", 0x3F, v3) ||
      !read_countable_only_for_lopc("BV_SP", 0x3F, v4) ||
      !read_countable("SP", 1, v5) ||
      !read_countable_only_for_lopc("BV_SP", 1, v6)) {
    return false;
  }
  value = percent((v3 + v4) / (v5 + v6));
  return true;
}

A8xPercentL1Hit::A8xPercentL1Hit(int device_id, double max_frequency)
    : A8xMetric("% L1 Hit",
                "Percentage of L1 texture cache requests that were hits.", "%",
                device_id, max_frequency) {
  add_required_countable("TP", 7);
  add_required_countable("TP", 8);
}

bool A8xPercentL1Hit::get_computed_value(double &value, double timespan) {
  double v3, v4;
  if (!read_countable("TP", 7, v3) || !read_countable("TP", 8, v4)) {
    return false;
  }
  value = percent((v3 - v4) / v3);
  return true;
}

A8xBytesDataWriteRequested::A8xBytesDataWriteRequested(int device_id,
                                                       double max_frequency)
    : A8xMetric("Bytes Data Write Requested",
                "Number of bytes requested to be written by the GPU.", "bytes",
                device_id, max_frequency) {
  add_required_countable("UCHE", 0x15);
}

bool A8xBytesDataWriteRequested::get_computed_value(double &value,
                                                    double timespan) {
  double v2;
  if (!read_countable("UCHE", 0x15, v2)) {
    return false;
  }
  value = v2 * 16.0;
  return true;
}

// 对应 libGGPM.so 中的 GPUBytesDataWritten 类
A8xBytesDataActuallyWritten::A8xBytesDataActuallyWritten(int device_id,
                                                         double max_frequency)
    : A8xMetric("Bytes Data Actually Written",
                "Number of bytes requested to be written by the GPU", "bytes",
                device_id, max_frequency) {
  add_required_countable("UCHE", 0x28);
}

bool A8xBytesDataActuallyWritten::get_computed_value(double &value,
                                                     double timespan) {
  double v2;
  if (!read_countable("UCHE", 0x28, v2)) {
    return false;
  }
  value = v2 * 64.0;
  return true;
}

A8xGlobalBufferDataReadRequestBW::A8xGlobalBufferDataReadRequestBW(
    int device_id, double max_frequency)
    : A8xMetric("Global Buffer Data Read Request BW (Bytes/sec)",
                "Number of bytes of global buffer read requests, made by a "
                "compute kernel to the L2 cache, per second.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 0xB);
}

bool A8xGlobalBufferDataReadRequestBW::get_computed_value(double &value,
                                                          double timespan) {
  double v2;
  if (!read_countable("UCHE", 0xB, v2)) {
    return false;
  }
  value = v2 * 16.0 / timespan;
  return true;
}

A8xGlobalImageDataReadRequestBW::A8xGlobalImageDataReadRequestBW(
    int device_id, double max_frequency)
    : A8xMetric("Global Image Data Read Request BW (Bytes/sec)",
                "Number of bytes of image buffer read requests, made by a "
                "compute kernel to the L2 cache, per second.",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 0xC);
}

bool A8xGlobalImageDataReadRequestBW::get_computed_value(double &value,
                                                         double timespan) {
  double v2;
  if (!read_countable("UCHE", 0xC, v2)) {
    return false;
  }
  value = v2 * 16.0 / timespan;
  return true;
}

A8xGlobalBufferDataReadBW::A8xGlobalBufferDataReadBW(int device_id,
                                                     double max_frequency)
    : A8xMetric("Global Buffer Data Read BW (Bytes/sec)",
                "Number of bytes of global buffer data read in by the GPU, "
                "per second from the system memory (when the data is not "
                "found in L2 cache).",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 0x19);
}

bool A8xGlobalBufferDataReadBW::get_computed_value(double &value,
                                                   double timespan) {
  double v2;
  if (!read_countable("UCHE", 0x19, v2)) {
    return false;
  }
  value = v2 * 32.0 / timespan;
  return true;
}

A8xGlobalImageUncompressedDataReadBW::A8xGlobalImageUncompressedDataReadBW(
    int device_id, double max_frequency)
    : A8xMetric("Global Image Uncompressed Data Read BW (Bytes/sec)",
                "Number of bytes of global Image data (uncompressed) read in "
                "by the GPU per second from the system memory (when the data "
                "is not found in L2 cache).",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("UCHE", 0x1A);
}

bool A8xGlobalImageUncompressedDataReadBW::get_computed_value(double &value,
                                                              double timespan) {
  double v2;
  if (!read_countable("UCHE", 0x1A, v2)) {
    return false;
  }
  value = v2 * 32.0 / timespan;
  return true;
}

A8xGlobalImageCompressedDataReadBW::A8xGlobalImageCompressedDataReadBW(
    int device_id, double max_frequency)
    : A8xMetric("Global Image Compressed Data Read BW (Bytes/sec)",
                "Number of bytes of global Image data (compressed) read in "
                "by the GPU per second from the system memory (when the data "
                "is not found in L2 cache).",
                "bytes/s", device_id, max_frequency) {
  add_required_countable("CMP", 8);
}

bool A8xGlobalImageCompressedDataReadBW::get_computed_value(double &value,
                                                            double timespan) {
  double v2;
  if (!read_countable("CMP", 8, v2)) {
    return false;
  }
  value = v2 * 32.0 / timespan;
  return true;
}
