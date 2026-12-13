#include "mali_g76_metrics.h"

#include <utility>

G76_MaliGPUActiveCy::G76_MaliGPUActiveCy()
    : MaliMetricBase(
          "GPU active",
          "This counter increments every clock cycle when the GPU has any "
          "pending workload present in one of its processing queues. It shows "
          "the overall GPU processing load requested by the application. This "
          "counter increments when any workload is present in any processing "
          "queue, even if the GPU is stalled waiting for external memory. "
          "These cycles are counted as active time even though no progress is "
          "being made.",
          "cycles") {}

bool G76_MaliGPUActiveCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliGPUActiveCy, value);
}

G76_MaliNonFragQueueActiveCy::G76_MaliNonFragQueueActiveCy()
    : MaliMetricBase(
          "Non-fragment queue active",
          "This counter increments every clock cycle when the GPU has any "
          "workload present in the non-fragment queue. This queue is used for "
          "vertex shaders, tessellation shaders, geometry shaders, "
          "fixed-function tiling, and compute shaders. This counter can not "
          "disambiguate between these workloads. In content achieving good "
          "parallelism, which is important for overall efficiency of "
          "rendering, the highest queue active cycle counter must be similar "
          "to the GPU active counter. This counter increments when any "
          "workload is present in the non-fragment processing queue, even if "
          "the GPU is stalled waiting for external memory. These cycles are "
          "counted as active time even though no progress is being made.",
          "cycles") {}

bool G76_MaliNonFragQueueActiveCy::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragQueueActiveCy, value);
}

G76_MaliFragQueueActiveCy::G76_MaliFragQueueActiveCy()
    : MaliMetricBase(
          "Fragment queue active",
          "This counter increments every clock cycle when the GPU has any "
          "workload present in the fragment queue. In content achieving good "
          "parallelism, which is important for overall efficiency of "
          "rendering, the highest queue active cycle counter must be similar "
          "to the GPU active counter. This counter increments when any "
          "workload is present in the fragment queue, even if the GPU is "
          "stalled waiting for external memory. These cycles are counted as "
          "active time even though no progress is being made.",
          "cycles") {}

bool G76_MaliFragQueueActiveCy::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliFragQueueActiveCy, value);
}

G76_MaliNonFragQueueUtil::G76_MaliNonFragQueueUtil()
    : MaliMetricBase(
          "Non-fragment queue utilization",
          "This expression defines the non-fragment queue utilization compared "
          "against the GPU active cycles. For GPU bound content, it is "
          "expected that the GPU queues process work in parallel. The dominant "
          "queue must be close to 100% utilized. If no queue is dominant, but "
          "the GPU is close to 100% utilized, then there might be a "
          "serialization or dependency problem preventing better overlap "
          "across the queues.",
          "%") {}

bool G76_MaliNonFragQueueUtil::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragQueueUtil, value);
}

G76_MaliFragQueueUtil::G76_MaliFragQueueUtil()
    : MaliMetricBase(
          "Fragment queue utilization",
          "This expression defines the fragment queue utilization compared "
          "against the GPU active cycles. For GPU bound content, the GPU "
          "queues are expected to process work in parallel. Aim to keep the "
          "dominant queue close to 100% utilized. If no queue is dominant, but "
          "the GPU is close to 100% utilized, then there might be a "
          "serialization or dependency problem preventing better queue "
          "overlap.",
          "%") {}

bool G76_MaliFragQueueUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragQueueUtil, value);
}

G76_MaliExtBusRdBy::G76_MaliExtBusRdBy()
    : MaliMetricBase("Read bytes",
                     "This expression defines the total "
                     "output read bandwidth for the GPU.",
                     "bytes") {}

bool G76_MaliExtBusRdBy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdBy, value);
}

G76_MaliExtBusWrBy::G76_MaliExtBusWrBy()
    : MaliMetricBase("Write bytes",
                     "This expression defines the total "
                     "output write bandwidth for the GPU.",
                     "bytes") {}

bool G76_MaliExtBusWrBy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusWrBy, value);
}

G76_MaliExtBusRdBPS::G76_MaliExtBusRdBPS()
    : MaliMetricBase(
          "Read bandwidth",
          "This expression defines the total output read bandwidth for the "
          "GPU, measured in bytes per second.",
          "bytes/s") {}

bool G76_MaliExtBusRdBPS::get_computed_value(double &value, double timespan) {
  double read_bytes = 0.0;
  if (!read_counter(MaliExtBusRdBy, read_bytes)) {
    return false;
  }
  value = read_bytes / timespan;
  return true;
}

G76_MaliExtBusWrBPS::G76_MaliExtBusWrBPS()
    : MaliMetricBase(
          "Write bandwidth",
          "This expression defines the total output write bandwidth for the "
          "GPU, measured in bytes per second.",
          "bytes/s") {}

bool G76_MaliExtBusWrBPS::get_computed_value(double &value, double timespan) {
  double write_bytes = 0.0;
  if (!read_counter(MaliExtBusWrBy, write_bytes)) {
    return false;
  }
  value = write_bytes / timespan;
  return true;
}

G76_MaliExtBusRdStallRate::G76_MaliExtBusRdStallRate()
    : MaliMetricBase("Read stall rate",
                     "This expression defines the percentage of GPU cycles "
                     "with a memory stall on an external read transaction. "
                     "Stall rates can be reduced by reducing the size of "
                     "data resources, such as buffers or textures.",
                     "%") {}

bool G76_MaliExtBusRdStallRate::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdStallRate, value);
}

G76_MaliExtBusWrStallRate::G76_MaliExtBusWrStallRate()
    : MaliMetricBase("Write stall rate",
                     "This expression defines the percentage of GPU cycles "
                     "with a memory stall on an external write transaction. "
                     "Stall rates can be reduced by reducing geometry "
                     "complexity, or the size of framebuffers in memory.",
                     "%") {}

bool G76_MaliExtBusWrStallRate::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusWrStallRate, value);
}

G76_MaliExtBusRdLat0::G76_MaliExtBusRdLat0()
    : MaliMetricBase(
          "0-127 cycles",
          "This counter increments for every data beat that is returned "
          "between 0 and 127 cycles after the read transaction started. This "
          "latency is considered a fast access response speed.",
          "cycles") {}

bool G76_MaliExtBusRdLat0::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat0, value);
}

G76_MaliExtBusRdLat128::G76_MaliExtBusRdLat128()
    : MaliMetricBase(
          "128-191 cycles",
          "This counter increments for every data beat that is returned "
          "between 128 and 191 cycles after the read transaction started. This "
          "latency is considered a normal access response speed.",
          "cycles") {}

bool G76_MaliExtBusRdLat128::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat128, value);
}

G76_MaliExtBusRdLat192::G76_MaliExtBusRdLat192()
    : MaliMetricBase(
          "192-255 cycles",
          "This counter increments for every data beat that is returned "
          "between 192 and 255 cycles after the read transaction started. This "
          "latency is considered a normal access response speed.",
          "cycles") {}

bool G76_MaliExtBusRdLat192::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat192, value);
}

G76_MaliExtBusRdLat256::G76_MaliExtBusRdLat256()
    : MaliMetricBase(
          "256-319 cycles",
          "This counter increments for every data beat that is returned "
          "between 256 and 319 cycles after the read transaction started. This "
          "latency is considered a slow access response speed.",
          "cycles") {}

bool G76_MaliExtBusRdLat256::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat256, value);
}

G76_MaliExtBusRdLat320::G76_MaliExtBusRdLat320()
    : MaliMetricBase(
          "320-383 cycles",
          "This counter increments for every data beat that is returned "
          "between 320 and 383 cycles after the read transaction started. This "
          "latency is considered a slow access response speed.",
          "cycles") {}

bool G76_MaliExtBusRdLat320::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat320, value);
}

G76_MaliExtBusRdLat384::G76_MaliExtBusRdLat384()
    : MaliMetricBase(
          "384+ cycles",
          "This expression increments for every read beat that is returned at "
          "least 384 cycles after the transaction started. This latency is "
          "considered a very slow access response speed.",
          "cycles") {}

bool G76_MaliExtBusRdLat384::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat384, value);
}

G76_MaliGeomTotalPrim::G76_MaliGeomTotalPrim()
    : MaliMetricBase(
          "Input primitives",
          "This expression defines the total number of input primitives to the "
          "rendering process. High complexity geometry is one of the most "
          "expensive inputs to the GPU, because vertices are much larger than "
          "compressed texels. Optimize your geometry to minimize mesh "
          "complexity, using dynamic level-of-detail and normal maps to reduce "
          "the number of primitives required.",
          "") {}

bool G76_MaliGeomTotalPrim::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliGeomTotalPrim, value);
}

G76_MaliGeomVisiblePrim::G76_MaliGeomVisiblePrim()
    : MaliMetricBase(
          "Visible primitives",
          "This counter increments for every visible primitive that survives "
          "all culling stages. All fragments of the primitive might be "
          "occluded by other primitives closer to the camera, and so produce "
          "no visible output.",
          "") {}

bool G76_MaliGeomVisiblePrim::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliGeomVisiblePrim, value);
}

G76_MaliGeomTotalCullPrim::G76_MaliGeomTotalCullPrim()
    : MaliMetricBase(
          "Culled primitives",
          "This expression defines the number of primitives that were culled "
          "during the rendering process, for any reason. For efficient 3D "
          "content, it is expected that only 50% of primitives are visible "
          "because back-face culling is used to remove half of each model.",
          "") {}

bool G76_MaliGeomTotalCullPrim::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliGeomTotalCullPrim, value);
}

G76_MaliGeomFaceXYPlaneCullPrim::G76_MaliGeomFaceXYPlaneCullPrim()
    : MaliMetricBase(
          "Facing or XY plane test culled primitives",
          "This counter increments for every primitive culled by the facing "
          "test, or culled by testing against the view frustum X and Y clip "
          "planes. For an arbitrary 3D scene we would expect approximately "
          "half of the triangles to be back-facing. If you see a significantly "
          "lower percentage than this, check that the facing test is properly "
          "enabled. It is expected that a small number of primitives are "
          "outside of the frustum extents, as application culling is never "
          "perfect and some models might intersect a frustum clip plane. If "
          "this counter is significantly higher than half of the triangles, "
          "use draw call bounding box checks to cull draws that are completely "
          "out-of-frustum. If batched draw calls are complex and have a large "
          "bounding volume, consider using smaller batches to reduce the "
          "bounding volume to enable better culling.",
          "") {}

bool G76_MaliGeomFaceXYPlaneCullPrim::get_computed_value(double &value,
                                                         double timespan) {
  (void)timespan;
  return read_counter(MaliGeomFaceXYPlaneCullPrim, value);
}

G76_MaliGeomZPlaneCullPrim::G76_MaliGeomZPlaneCullPrim()
    : MaliMetricBase(
          "Z plane test culled primitives",
          "This counter increments for every primitive culled by testing "
          "against the view frustum near and far clip planes. It is expected "
          "that a small number of primitives are outside of the frustum "
          "extents, as application culling is never perfect and some models "
          "might intersect a frustum clip plane. Use draw call bounding box "
          "checks to cull draws that are completely out-of-frustum. If batched "
          "draw calls are complex and have a large bounding volume consider "
          "using smaller batches to reduce the bounding volume to enable "
          "better culling.",
          "") {}

bool G76_MaliGeomZPlaneCullPrim::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliGeomZPlaneCullPrim, value);
}

G76_MaliGeomSampleCullPrim::G76_MaliGeomSampleCullPrim()
    : MaliMetricBase(
          "Sample test culled primitives",
          "This counter increments for every primitive culled by the sample "
          "coverage test. It is expected that a few primitives are small and "
          "fail the sample coverage test, as application mesh level-of-detail "
          "selection can never be perfect. If the number of primitives counted "
          "is more than than 5-10% of the total number, this might indicate "
          "that the application has a large number of very small triangles, "
          "which are very expensive for a GPU to process. Aim to keep triangle "
          "screen area above 10 pixels. Use schemes such as mesh "
          "level-of-detail to select simplified meshes as objects move further "
          "away from the camera.",
          "") {}

bool G76_MaliGeomSampleCullPrim::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliGeomSampleCullPrim, value);
}

G76_MaliGeomVisibleRate::G76_MaliGeomVisibleRate()
    : MaliMetricBase(
          "Visible primitive rate",
          "This expression defines the percentage of primitives that are "
          "visible after culling. For efficient 3D content, it is expected "
          "that only 50% of primitives are visible because back-face culling "
          "is used to remove half of each model.",
          "%") {}

bool G76_MaliGeomVisibleRate::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliGeomVisibleRate, value);
}

G76_MaliGeomFaceXYPlaneCullRate::G76_MaliGeomFaceXYPlaneCullRate()
    : MaliMetricBase(
          "Facing or XY plane culled primitive rate",
          "This expression defines the percentage of primitives entering the "
          "facing and XY plane test that are culled by it. Primitives that are "
          "outside of the view frustum in the XY axis, or that are back-facing "
          "inside the frustum, are culled by this stage. For efficient 3D "
          "content, it is expected that 50% of primitives are culled by the "
          "facing test. If more than 50% of primitives are culled it might be "
          "because they are out-of-frustum, which can often be optimized with "
          "better software culling or batching granularity.",
          "%") {}

bool G76_MaliGeomFaceXYPlaneCullRate::get_computed_value(double &value,
                                                         double timespan) {
  (void)timespan;
  return read_counter(MaliGeomFaceXYPlaneCullRate, value);
}

G76_MaliGeomZPlaneCullRate::G76_MaliGeomZPlaneCullRate()
    : MaliMetricBase(
          "Z plane culled primitive rate",
          "This expression defines the percentage of primitives entering the Z "
          "plane culling test that are culled by it. Primitives that are "
          "closer than the frustum near clip plane, or further away than the "
          "frustum far clip plane, are culled by this stage. Seeing a "
          "significant proportion of triangles culled at this stage can be "
          "indicative of insufficient application software culling.",
          "%") {}

bool G76_MaliGeomZPlaneCullRate::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliGeomZPlaneCullRate, value);
}

G76_MaliGeomSampleCullRate::G76_MaliGeomSampleCullRate()
    : MaliMetricBase(
          "Sample culled primitive rate",
          "This expression defines the percentage of primitives entering the "
          "sample coverage test that are culled by it. This stage culls "
          "primitives that are so small that they hit no rasterizer sample "
          "points. If a significant number of triangles are culled at this "
          "stage, the application is using geometry meshes that are too "
          "complex for their screen coverage. Use schemes such as mesh "
          "level-of-detail to select simplified meshes as objects move further "
          "away from the camera.",
          "%") {}

bool G76_MaliGeomSampleCullRate::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliGeomSampleCullRate, value);
}

G76_MaliGeomPosShadThread::G76_MaliGeomPosShadThread()
    : MaliMetricBase("Position shading threads",
                     "This expression defines the number of position shader "
                     "thread invocations.",
                     "") {}

bool G76_MaliGeomPosShadThread::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliGeomPosShadThread, value);
}

G76_MaliGeomVarShadThread::G76_MaliGeomVarShadThread()
    : MaliMetricBase("Varying shading threads",
                     "This expression defines the number of varying shader "
                     "thread invocations.",
                     "") {}

bool G76_MaliGeomVarShadThread::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliGeomVarShadThread, value);
}

G76_MaliGeomPosShadThreadPerPrim::G76_MaliGeomPosShadThreadPerPrim()
    : MaliMetricBase(
          "Position threads/input primitive",
          "This expression defines the number of position shader threads per "
          "input primitive. Efficient meshes with a good vertex reuse have "
          "average less than 1.5 vertices shaded per triangle, as vertex "
          "computation is shared by multiple primitives. Minimize this number "
          "by reusing vertices for nearby primitives, improving temporal "
          "locality of index reuse, and avoiding unused values in the active "
          "index range.",
          "") {}

bool G76_MaliGeomPosShadThreadPerPrim::get_computed_value(double &value,
                                                          double timespan) {
  (void)timespan;
  return read_counter(MaliGeomPosShadThreadPerPrim, value);
}

G76_MaliGeomVarShadThreadPerPrim::G76_MaliGeomVarShadThreadPerPrim()
    : MaliMetricBase(
          "Varying threads/visible primitive",
          "This expression defines the number of varying shader invocations "
          "per visible primitive. Efficient meshes with a good vertex reuse "
          "have average less than 1.5 vertices shaded per triangle, as vertex "
          "computation is shared by multiple primitives. Minimize this number "
          "by reusing vertices for nearby primitives, improving temporal "
          "locality of index reuse, and avoiding unused values in the active "
          "index range.",
          "") {}

bool G76_MaliGeomVarShadThreadPerPrim::get_computed_value(double &value,
                                                          double timespan) {
  (void)timespan;
  return read_counter(MaliGeomVarShadThreadPerPrim, value);
}

G76_MaliGPUPix::G76_MaliGPUPix()
    : MaliMetricBase(
          "Pixels",
          "This expression defines the total number of pixels that are shaded "
          "by the GPU, including on-screen and off-screen render passes. This "
          "measure can be a slight overestimate because it assumes all pixels "
          "in each active 32 x 32 pixel region are shaded. If the rendered "
          "region does not align with 32 pixel aligned boundaries, then this "
          "metric includes pixels that are not actually shaded.",
          "") {}

bool G76_MaliGPUPix::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliGPUPix, value);
}

G76_MaliFragOverdraw::G76_MaliFragOverdraw()
    : MaliMetricBase(
          "Fragments/pixel",
          "This expression computes the number of fragments shaded per output "
          "pixel. GPU processing cost per pixel accumulates with the layer "
          "count. High overdraw can build up to a significant processing cost, "
          "especially when rendering to a high-resolution framebuffer. "
          "Minimize overdraw by rendering opaque objects front-to-back and "
          "minimizing use of blended transparent layers.",
          "") {}

bool G76_MaliFragOverdraw::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragOverdraw, value);
}

G76_MaliGPUCyPerPix::G76_MaliGPUCyPerPix()
    : MaliMetricBase(
          "GPU cycles/pixel",
          "This expression defines the average number of GPU cycles being "
          "spent per pixel rendered. This includes the cost of all shader "
          "stages. It is a useful exercise to set a cycle budget for each "
          "render pass in your application, based on your target resolution "
          "and frame rate. Rendering 1080p60 is possible with an entry-level "
          "device, but you have a small number of cycles per pixel to work so "
          "must use them efficiently.",
          "") {}

bool G76_MaliGPUCyPerPix::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliGPUCyPerPix, value);
}

G76_MaliNonFragThroughputCy::G76_MaliNonFragThroughputCy()
    : MaliMetricBase(
          "Shader cycles/non-fragment thread",
          "This expression defines the average number of shader core cycles "
          "per non-fragment thread. This measurement captures the overall "
          "shader core throughput, not the shader processing cost. It will be "
          "impacted by cycles lost to stalls that could not be hidden by other "
          "processing. In addition, it will be impacted by any fragment "
          "workloads that are running concurrently in the shader core.",
          "") {}

bool G76_MaliNonFragThroughputCy::get_computed_value(double &value,
                                                     double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragThroughputCy, value);
}

G76_MaliFragThroughputCy::G76_MaliFragThroughputCy()
    : MaliMetricBase(
          "Shader cycles/fragment thread",
          "This expression defines the average number of shader core cycles "
          "per fragment thread. This measurement captures the overall shader "
          "core throughput, not the shader processing cost. It will be "
          "impacted by cycles lost to stalls that could not be hidden by other "
          "processing. In addition, it will be impacted by any fragment "
          "workloads that are running concurrently in the shader core.",
          "") {}

bool G76_MaliFragThroughputCy::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragThroughputCy, value);
}

G76_MaliNonFragActiveCy::G76_MaliNonFragActiveCy()
    : MaliMetricBase(
          "Non-fragment active",
          "This counter increments every clock cycle when the shader core is "
          "processing some non-fragment workload. Active processing includes "
          "any cycle that non-fragment work is queued in the fixed-function "
          "front-end or programmable core.",
          "cycles") {}

bool G76_MaliNonFragActiveCy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragActiveCy, value);
}

G76_MaliFragActiveCy::G76_MaliFragActiveCy()
    : MaliMetricBase(
          "Fragment active",
          "This counter increments every clock cycle when the shader core is "
          "processing some fragment workload. Active processing includes any "
          "cycle that fragment work is running anywhere in the fixed-function "
          "front-end, fixed-function back-end, or programmable core.",
          "cycles") {}

bool G76_MaliFragActiveCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragActiveCy, value);
}

G76_MaliFragFPKActiveCy::G76_MaliFragFPKActiveCy()
    : MaliMetricBase(
          "Fragment pre-pipe buffer active",
          "This counter increments every clock cycle when the pre-pipe quad "
          "queue contains at least one quad waiting to run. If this queue "
          "completely drains, a fragment warp cannot be spawned when space for "
          "new threads becomes available in the shader core. You can "
          "experience reduced performance when low thread occupancy starves "
          "the functional units of work to process. Possible causes for this "
          "include:",
          "cycles") {}

bool G76_MaliFragFPKActiveCy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliFragFPKActiveCy, value);
}

G76_MaliCoreActiveCy::G76_MaliCoreActiveCy()
    : MaliMetricBase(
          "Execution core active",
          "This counter increments every clock cycle when the shader core is "
          "processing at least one warp. Note that this counter does not "
          "provide detailed information about how the functional units are "
          "utilized inside the shader core, but simply gives an indication "
          "that something was running.",
          "cycles") {}

bool G76_MaliCoreActiveCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliCoreActiveCy, value);
}

G76_MaliNonFragUtil::G76_MaliNonFragUtil()
    : MaliMetricBase(
          "Non-fragment utilization",
          "This expression defines the percentage utilization of the shader "
          "core non-fragment path. This counter measures any cycle that a "
          "non-fragment workload is active in the fixed-function front-end or "
          "programmable core.",
          "%") {}

bool G76_MaliNonFragUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragUtil, value);
}

G76_MaliFragUtil::G76_MaliFragUtil()
    : MaliMetricBase(
          "Fragment utilization",
          "This expression defines the percentage utilization of the shader "
          "core fragment path. This counter measures any cycle that a fragment "
          "workload is active in the fixed-function front-end, fixed-function "
          "back-end, or programmable core.",
          "%") {}

bool G76_MaliFragUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragUtil, value);
}

G76_MaliFragFPKBUtil::G76_MaliFragFPKBUtil()
    : MaliMetricBase(
          "Fragment pre-pipe buffer utilization",
          "This expression defines the percentage of cycles when the pre-pipe "
          "quad buffer contains at least one fragment quad. This buffer is "
          "located after early ZS but before the programmable core. During "
          "fragment shading this counter must be close to 100%. This indicates "
          "that the fragment front-end is able to keep up with the shader core "
          "shading performance. This counter commonly drops below 100% for "
          "three reasons:",
          "%") {}

bool G76_MaliFragFPKBUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragFPKBUtil, value);
}

G76_MaliCoreUtil::G76_MaliCoreUtil()
    : MaliMetricBase(
          "Execution core utilization",
          "This expression defines the percentage utilization of the "
          "programmable core, measuring cycles when the shader core contains "
          "at least one warp. A low utilization here indicates lost "
          "performance, because there are spare shader core cycles that are "
          "unused. In some use cases an idle core is unavoidable. For example, "
          "a clear color tile that contains no shaded geometry, or a shadow "
          "map that is resolved entirely using early ZS depth updates. Improve "
          "programmable core utilization by parallel processing of the "
          "non-fragment and fragment queues, running overlapping workloads "
          "from multiple render passes. Also aim to keep the FPK buffer "
          "utilization as high as possible, ensuring constant forward-pressure "
          "on fragment shading.",
          "%") {}

bool G76_MaliCoreUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliCoreUtil, value);
}

G76_MaliFragRastPrim::G76_MaliFragRastPrim()
    : MaliMetricBase(
          "Rasterized primitives",
          "This counter increments for every primitive entering the "
          "rasterization unit for each tile shaded. This increments per tile, "
          "which means that a single primitive that spans multiple tiles is "
          "counted multiple times. If you want to know the total number of "
          "primitives in the scene refer to the Total input primitives "
          "expression.",
          "") {}

bool G76_MaliFragRastPrim::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragRastPrim, value);
}

G76_MaliFragRastQd::G76_MaliFragRastQd()
    : MaliMetricBase(
          "Rasterized fine quads",
          "This counter increments for every fine quad generated by the "
          "rasterization phase. A fine quad covers a 2x2 pixel screen region. "
          "The quads generated have at least some coverage based on the "
          "current sample pattern, but can subsequently be killed by early ZS "
          "testing or hidden surface removal before they are shaded. In this "
          "GPU, this counter has an erratum which causes an over count by 2x "
          "when using 8x MSAA, and by 4x when using 16x MSAA.",
          "") {}

bool G76_MaliFragRastQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragRastQd, value);
}

G76_MaliFragShadedQd::G76_MaliFragShadedQd()
    : MaliMetricBase(
          "Shaded coarse quads",
          "This expression defines the number of 2x2 fragment quads that are "
          "spawned as executing threads in the shader core. This expression is "
          "an approximation assuming that all spawned fragment warps contain a "
          "full set of quads. Comparing the total number of warps against the "
          "Full warps counter can indicate how close this approximation is.",
          "") {}

bool G76_MaliFragShadedQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragShadedQd, value);
}

G76_MaliFragEZSTestQd::G76_MaliFragEZSTestQd()
    : MaliMetricBase(
          "Early ZS tested quads",
          "This counter increments for every quad undergoing early depth and "
          "stencil testing. For maximum performance, this number must be close "
          "to the total number of input quads. We want as many of the input "
          "quads as possible to be subject to early ZS testing because early "
          "ZS testing is significantly more efficient than late ZS testing, "
          "which only kills threads after they have been shaded.",
          "") {}

bool G76_MaliFragEZSTestQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSTestQd, value);
}

G76_MaliFragEZSKillQd::G76_MaliFragEZSKillQd()
    : MaliMetricBase(
          "Early ZS killed quads",
          "This counter increments for every quad killed by early depth and "
          "stencil testing. Quads killed at this stage are killed before "
          "shading, so a high percentage here is not generally a performance "
          "problem. However, it can indicate an opportunity to use software "
          "culling techniques such as portal culling to avoid sending occluded "
          "geometry to the GPU.",
          "%") {}

bool G76_MaliFragEZSKillQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSKillQd, value);
}

G76_MaliFragEZSUpdateQd::G76_MaliFragEZSUpdateQd()
    : MaliMetricBase(
          "Early ZS updated quads",
          "This counter increments for every quad undergoing early depth and "
          "stencil testing that can update the framebuffer. Quads that have a "
          "depth value that depends on shader behavior, or those that have "
          "indeterminate coverage because of use of alpha-to-coverage or "
          "discard statements in the shader, might be early ZS tested but can "
          "not do an early ZS update. For maximum performance, this number "
          "must be close to the total number of input quads. Aim to maximize "
          "the number of quads that are capable of doing an early ZS update.",
          "") {}

bool G76_MaliFragEZSUpdateQd::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSUpdateQd, value);
}

G76_MaliFragFPKKillQd::G76_MaliFragFPKKillQd()
    : MaliMetricBase(
          "FPK HSR killed quads",
          "This expression defines the number of quads that are killed by the "
          "Forward Pixel Kill (FPK) hidden surface removal scheme. It is good "
          "practice to sort opaque geometry so that the geometry is rendered "
          "front-to-back with depth testing enabled. This enables more "
          "geometry to be killed by early ZS testing instead of FPK, which "
          "removes the work earlier in the pipeline. Quads killed at this "
          "stage are killed before shading, so a high percentage here is not "
          "generally a performance problem. However, it can indicate an "
          "opportunity to use software culling techniques such as portal "
          "culling to avoid sending occluded geometry to the GPU.",
          "") {}

bool G76_MaliFragFPKKillQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragFPKKillQd, value);
}

G76_MaliFragLZSKillQd::G76_MaliFragLZSKillQd()
    : MaliMetricBase("Late ZS killed quads",
                     "This counter increments for every quad killed by late "
                     "depth and stencil testing.",
                     "") {}

bool G76_MaliFragLZSKillQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragLZSKillQd, value);
}

G76_MaliFragLZSTestQd::G76_MaliFragLZSTestQd()
    : MaliMetricBase("Late ZS tested quads",
                     "This counter increments for every quad undergoing "
                     "late depth and stencil testing.",
                     "") {}

bool G76_MaliFragLZSTestQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragLZSTestQd, value);
}

G76_MaliFragEZSKillRate::G76_MaliFragEZSKillRate()
    : MaliMetricBase(
          "Early ZS kill rate",
          "This expression defines the percentage of rasterized quads that are "
          "killed by early depth and stencil testing. Quads killed at this "
          "stage are killed before shading, so a high percentage here is not "
          "generally a performance problem. However, it can indicate an "
          "opportunity to use software culling techniques such as portal "
          "culling to avoid sending occluded geometry to the GPU.",
          "%") {}

bool G76_MaliFragEZSKillRate::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSKillRate, value);
}

G76_MaliFragEZSTestRate::G76_MaliFragEZSTestRate()
    : MaliMetricBase(
          "Early ZS test rate",
          "This expression defines the percentage of rasterized quads that "
          "were subjected to early depth and stencil testing. To achieve the "
          "best early test rates, enable depth testing, and avoid draw calls "
          "with modifiable coverage or draw calls with fragment shader "
          "programs that write to their depth value.",
          "%") {}

bool G76_MaliFragEZSTestRate::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSTestRate, value);
}

G76_MaliFragEZSUpdateRate::G76_MaliFragEZSUpdateRate()
    : MaliMetricBase(
          "Early ZS update rate",
          "This expression defines the percentage of rasterized quads that "
          "update the framebuffer during early depth and stencil testing. To "
          "achieve the best early test rates, enable depth testing, and avoid "
          "draw calls with modifiable coverage or draw calls with fragment "
          "shader programs that write to their depth value.",
          "%") {}

bool G76_MaliFragEZSUpdateRate::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSUpdateRate, value);
}

G76_MaliFragOpaqueQdRate::G76_MaliFragOpaqueQdRate()
    : MaliMetricBase("Occluding quad rate",
                     "This expression defines the percentage of rasterized "
                     "quads that survive early depth and stencil testing "
                     "that are valid hidden surface removal occluders.",
                     "%") {}

bool G76_MaliFragOpaqueQdRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragOpaqueQdRate, value);
}

G76_MaliFragFPKKillRate::G76_MaliFragFPKKillRate()
    : MaliMetricBase(
          "FPK HSR kill rate",
          "This expression defines the percentage of rasterized quads that are "
          "killed by the Forward Pixel Kill (FPK) hidden surface removal "
          "scheme. Quads killed at this stage are killed before shading, so a "
          "high percentage here is not generally a performance problem. "
          "However, it can indicate an opportunity to use software culling "
          "techniques such as portal culling to avoid sending occluded "
          "geometry to the GPU.",
          "%") {}

bool G76_MaliFragFPKKillRate::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliFragFPKKillRate, value);
}

G76_MaliFragLZSKillRate::G76_MaliFragLZSKillRate()
    : MaliMetricBase(
          "Late ZS kill rate",
          "This expression defines the percentage of rasterized quads that are "
          "killed by late depth and stencil testing. Quads killed by late ZS "
          "testing run at least some of their fragment program before being "
          "killed. A high percentage of fragments being killed by ZS can be a "
          "source of redundant processing. You achieve the lowest late test "
          "rates by avoiding draw calls with modifiable coverage, or with "
          "shader programs that write to their depth value or that have "
          "memory-visible side-effects. The driver uses a late ZS update and "
          "kill sequence to preload a depth or stencil attachment at the start "
          "of a render pass, which is needed if the render pass does not start "
          "from a cleared value. Always start from a cleared value whenever "
          "possible.",
          "%") {}

bool G76_MaliFragLZSKillRate::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliFragLZSKillRate, value);
}

G76_MaliFragLZSTestRate::G76_MaliFragLZSTestRate()
    : MaliMetricBase(
          "Late ZS test rate",
          "This expression defines the percentage of rasterized quads that are "
          "tested by late depth and stencil testing. A high percentage of "
          "fragments performing a late ZS update can cause slow performance, "
          "even if fragments are not killed. Younger fragments cannot complete "
          "early ZS until all older fragments at the same coordinate have "
          "completed their late ZS operations, which can cause stalls. You "
          "achieve the lowest late test rates by avoiding draw calls with "
          "modifiable coverage,, or with shader programs that write to their "
          "depth value or that have memory-visible side-effects",
          "%") {}

bool G76_MaliFragLZSTestRate::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliFragLZSTestRate, value);
}

G76_MaliFragTransparentQd::G76_MaliFragTransparentQd()
    : MaliMetricBase(
          "Non-occluding quads",
          "This expression defines the number of quads that are not candidates "
          "for being hidden surface removal occluders. To be eligible, a quad "
          "must be guaranteed to be opaque and resolvable at early ZS. Draw "
          "calls that use blending, shader discard, alpha-to-coverage, "
          "programmable depth, or programmable tile buffer access can not be "
          "occluders. Aim to minimize the number of transparent quads by "
          "disabling blending when it is not required.",
          "") {}

bool G76_MaliFragTransparentQd::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliFragTransparentQd, value);
}

G76_MaliFragOpaqueQd::G76_MaliFragOpaqueQd()
    : MaliMetricBase(
          "Occluding quads",
          "This counter increments for every quad that is a valid occluder for "
          "hidden surface removal. To be a candidate occluder, a quad must be "
          "guaranteed to be opaque and have fulled resolved at early ZS. Draw "
          "calls that use blending, shader discard, alpha-to-coverage, "
          "programmable depth, or programmable tile buffer access can not be "
          "occluders.",
          "") {}

bool G76_MaliFragOpaqueQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragOpaqueQd, value);
}

G76_MaliFragPartWarpRate::G76_MaliFragPartWarpRate()
    : MaliMetricBase(
          "Partial coverage rate",
          "This expression defines the percentage of warps quads that contain "
          "fragment samples with no coverage. A high percentage can indicate "
          "that the content has a high density of small triangles, which are "
          "expensive to process. To avoid this, use mesh level-of-detail "
          "algorithms to select simpler meshes as objects move further from "
          "the camera.",
          "%") {}

bool G76_MaliFragPartWarpRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragPartWarpRate, value);
}

G76_MaliFragTileKillRate::G76_MaliFragTileKillRate()
    : MaliMetricBase(
          "Unchanged tile kill rate",
          "This expression defines the percentage of tiles that are killed by "
          "the transaction elimination CRC check because the content of a tile "
          "matches the content already stored in memory. A high percentage of "
          "tile writes being killed indicates that a significant part of the "
          "framebuffer is static from frame to frame. Consider using scissor "
          "rectangles to reduce the area that is redrawn. To help manage the "
          "partial frame updates for window surfaces consider using the EGL "
          "extensions such as:",
          "%") {}

bool G76_MaliFragTileKillRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragTileKillRate, value);
}

G76_MaliALUUtil::G76_MaliALUUtil()
    : MaliMetricBase(
          "Arithmetic unit utilization",
          "This expression defines the percentage utilization of the "
          "arithmetic unit in the programmable core. The most effective "
          "technique for reducing arithmetic load is reducing the complexity "
          "of your shader programs. Using narrower 8 and 16-bit data types can "
          "also help, as it allows multiple operations to be processed in "
          "parallel.",
          "%") {}

bool G76_MaliALUUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliALUUtil, value);
}

G76_MaliLSUtil::G76_MaliLSUtil()
    : MaliMetricBase(
          "Load/store unit utilization",
          "This expression defines the percentage utilization of the "
          "load/store unit. The load/store unit is used for general-purpose "
          "memory accesses, including vertex attribute access, buffer access, "
          "work group shared memory access, and stack access. This unit also "
          "implements imageLoad/Store and atomic access functionality. For "
          "traditional graphics content the most significant contributor to "
          "load/store usage is vertex data. Arm recommends simplifying mesh "
          "complexity, using fewer triangles, fewer vertices, and fewer bytes "
          "per vertex. Shaders that spill to stack are also expensive, as any "
          "spilling is multiplied by the large number of parallel threads that "
          "are running. You can use the Mali Offline Compiler to check your "
          "shaders for spilling.",
          "%") {}

bool G76_MaliLSUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSUtil, value);
}

G76_MaliVarUtil::G76_MaliVarUtil()
    : MaliMetricBase(
          "Varying unit utilization",
          "This expression defines the percentage utilization of the varying "
          "unit. The most effective technique for reducing varying load is "
          "reducing the number of interpolated values read by the fragment "
          "shading. Increasing shader usage of 16-bit input variables also "
          "helps, as they can be interpolated as twice the speed of 32-bit "
          "variables.",
          "%") {}

bool G76_MaliVarUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliVarUtil, value);
}

G76_MaliTexUtil::G76_MaliTexUtil()
    : MaliMetricBase(
          "Texture unit utilization",
          "This expression defines the percentage utilization of the texturing "
          "unit. The most effective technique for reducing texturing unit load "
          "is reducing the number of texture samples read by your shaders. "
          "Using 32bpp color formats, and the ASTC decode mode extensions to "
          "select a 32bpp intermediate precision, can reduce cache access "
          "cost. Using simpler texture filters can reduce filtering cost. "
          "Using a 16bit per component sampler result can reduce data return "
          "cost.",
          "%") {}

bool G76_MaliTexUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexUtil, value);
}

G76_MaliNonFragWarp::G76_MaliNonFragWarp()
    : MaliMetricBase(
          "Non-fragment warps",
          "This counter increments for every created non-fragment warp. For "
          "this GPU, a warp contains 8 threads. For compute shaders, to ensure "
          "full utilization of the warp capacity, work groups must be a "
          "multiple of warp size.",
          "") {}

bool G76_MaliNonFragWarp::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragWarp, value);
}

G76_MaliFragWarp::G76_MaliFragWarp()
    : MaliMetricBase(
          "Fragment warps",
          "This counter increments for every created fragment warp. For this "
          "GPU, a warp contains 8 threads. Fragment warps are populated with "
          "fragment quads, where each quad corresponds to a 2x2 fragment "
          "region from a single triangle. Threads in a quad which correspond "
          "to a sample point outside of the triangle still consume shader "
          "resource, which makes small triangles disproportionately "
          "expensive.",
          "") {}

bool G76_MaliFragWarp::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragWarp, value);
}

G76_MaliCoreFullWarp::G76_MaliCoreFullWarp()
    : MaliMetricBase(
          "Full warps",
          "This counter increments for every warp that has a full thread slot "
          "allocation. Note that allocated thread slots might not contain a "
          "running thread if the workload cannot fill the whole allocation. If "
          "many warps are not fully allocated then performance is reduced. "
          "Fully allocated warps are more likely if:",
          "%") {}

bool G76_MaliCoreFullWarp::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliCoreFullWarp, value);
}

G76_MaliFragPartWarp::G76_MaliFragPartWarp()
    : MaliMetricBase(
          "Partial fragment warps",
          "This counter increments for every created fragment warp containing "
          "helper threads that do not correspond to a hit sample point. "
          "Partial coverage in a fragment quad occurs if any of its sample "
          "points span the edge of a triangle, or if one or more covered "
          "sample points fail an early ZS test. Partial coverage in a warp "
          "occurs if any quads it contains have partial coverage.",
          "") {}

bool G76_MaliFragPartWarp::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragPartWarp, value);
}

G76_MaliCoreAllRegsWarp::G76_MaliCoreAllRegsWarp()
    : MaliMetricBase(
          "All register warps",
          "This counter increments for every warp that requires more than 32 "
          "registers. Threads which require more than 32 registers consume two "
          "thread slots in the register file, halving the number of threads "
          "that can be concurrently active in the shader core. Reduction in "
          "thread count can impact the ability of the shader core to keep "
          "functional units busy, and means that performance is more likely to "
          "be impacted by stalls caused by cache misses. Aim to minimize the "
          "number of threads requiring more than 32 registers, by using "
          "simpler shader programs and lower precision data types.",
          "") {}

bool G76_MaliCoreAllRegsWarp::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliCoreAllRegsWarp, value);
}

G76_MaliNonFragThread::G76_MaliNonFragThread()
    : MaliMetricBase(
          "Non-fragment threads",
          "This expression defines the number of non-fragment threads started. "
          "The expression is an approximation, based on the assumption that "
          "all warps are fully populated with threads. The Full warps counter "
          "can give some indication of warp occupancy.",
          "") {}

bool G76_MaliNonFragThread::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragThread, value);
}

G76_MaliFragThread::G76_MaliFragThread()
    : MaliMetricBase(
          "Fragment threads",
          "This expression defines the number of fragment threads started. "
          "This expression is an approximation, based on the assumption that "
          "all warps are fully populated with threads. The Partial fragment "
          "warps and Full warps counters can give some indication of how close "
          "this approximation is.",
          "") {}

bool G76_MaliFragThread::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragThread, value);
}

G76_MaliCoreFullWarpRate::G76_MaliCoreFullWarpRate()
    : MaliMetricBase(
          "Full warp rate",
          "This expression defines the percentage of warps that have a full "
          "thread slot allocation. Note that allocated thread slots might not "
          "contain a running thread if the workload cannot fill the whole "
          "allocation. If a high percentage of warps are not fully allocated "
          "then performance is reduced. Fully allocated warps are more likely "
          "if:",
          "%") {}

bool G76_MaliCoreFullWarpRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliCoreFullWarpRate, value);
}

G76_MaliCoreAllRegsWarpRate::G76_MaliCoreAllRegsWarpRate()
    : MaliMetricBase(
          "All registers warp rate",
          "This expression defines the percentage of warps that use more than "
          "32 registers, requiring the full register allocation of 64 "
          "registers. Warps that require more than 32 registers halve the peak "
          "thread occupancy of the shader core, and can make shader "
          "performance more sensitive to cache misses and memory stalls.",
          "%") {}

bool G76_MaliCoreAllRegsWarpRate::get_computed_value(double &value,
                                                     double timespan) {
  (void)timespan;
  return read_counter(MaliCoreAllRegsWarpRate, value);
}

G76_MaliEngDivergedInstrRate::G76_MaliEngDivergedInstrRate()
    : MaliMetricBase(
          "Warp divergence rate",
          "This expression defines the percentage of instructions that have "
          "control flow divergence across the warp. Control flow divergence "
          "can reduce performance, because only some lanes of the warp are "
          "active while diverged. Minimize divergence by using warp-uniform "
          "branch decisions for conditional checks and loop limits.",
          "%") {}

bool G76_MaliEngDivergedInstrRate::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliEngDivergedInstrRate, value);
}

G76_MaliALUIssueCy::G76_MaliALUIssueCy()
    : MaliMetricBase("Arithmetic unit issues",
                     "This expression defines the number of cycles that the "
                     "arithmetic unit was busy processing work.",
                     "") {}

bool G76_MaliALUIssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliALUIssueCy, value);
}

G76_MaliEngInstr::G76_MaliEngInstr()
    : MaliMetricBase(
          "Executed instructions",
          "This counter increments for every instruction that the shader core "
          "processes per warp. All instructions are single cycle issue.",
          "") {}

bool G76_MaliEngInstr::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliEngInstr, value);
}

G76_MaliEngDivergedInstr::G76_MaliEngDivergedInstr()
    : MaliMetricBase(
          "Diverged instructions",
          "This counter increments for every instruction the programmable core "
          "processes per warp where there is control flow divergence across "
          "the warp. Control flow divergence erodes arithmetic processing "
          "efficiency because it implies some threads in the warp are idle "
          "because they did not take the current control path through the "
          "code. Aim to minimize control flow divergence when designing shader "
          "effects. The load/store unit in the shader core handles all generic "
          "read/write data access, including access to vertex attributes, "
          "buffers, images, workgroup local storage, and program stack. "
          "Performance counters in this section show the breakdown of "
          "performed load/store cache accesses, showing whether accesses are "
          "using an entire cache line or just using part of one.",
          "") {}

bool G76_MaliEngDivergedInstr::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliEngDivergedInstr, value);
}

G76_MaliLSIssueCy::G76_MaliLSIssueCy()
    : MaliMetricBase(
          "Load/store unit issues",
          "This expression defines the total number of load/store cache access "
          "cycles. This counter ignores secondary effects such as cache "
          "misses, so provides the minimum possible cycle usage.",
          "") {}

bool G76_MaliLSIssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSIssueCy, value);
}

G76_MaliLSRdCy::G76_MaliLSRdCy()
    : MaliMetricBase("Reads",
                     "This expression defines the total number of "
                     "load/store read cycles.",
                     "cycles") {}

bool G76_MaliLSRdCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSRdCy, value);
}

G76_MaliLSWrCy::G76_MaliLSWrCy()
    : MaliMetricBase("Writes",
                     "This expression defines the total number of "
                     "load/store write cycles.",
                     "cycles") {}

bool G76_MaliLSWrCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSWrCy, value);
}

G76_MaliLSAtomic::G76_MaliLSAtomic()
    : MaliMetricBase(
          "Atomic accesses",
          "This counter increments for every atomic access. Atomic memory "
          "accesses are typically multicycle operations per thread in a warp, "
          "so they are exceptionally expensive. Minimize the use of atomics in "
          "performance critical code. The varying unit in the shader core "
          "handles all vertex data interpolation in fragment shaders. "
          "Performance counters in this section show the breakdown of "
          "performed interpolation operations.",
          "") {}

bool G76_MaliLSAtomic::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSAtomic, value);
}

G76_MaliVarIssueCy::G76_MaliVarIssueCy()
    : MaliMetricBase(
          "Varying unit issues",
          "This expression defines the total number of cycles when the varying "
          "interpolator is issuing operations.",
          "cycles") {}

bool G76_MaliVarIssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliVarIssueCy, value);
}

G76_MaliVar16IssueCy::G76_MaliVar16IssueCy()
    : MaliMetricBase("16-bit interpolation issues",
                     "This counter increments for every 16-bit "
                     "interpolation cycle processed by the varying unit.",
                     "cycles") {}

bool G76_MaliVar16IssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliVar16IssueCy, value);
}

G76_MaliVar32IssueCy::G76_MaliVar32IssueCy()
    : MaliMetricBase(
          "32-bit interpolation issues",
          "This counter increments for every 32-bit interpolation cycle "
          "processed by the varying unit. 32-bit interpolation is half the "
          "performance of 16-bit interpolation, so if content is varying bound "
          "consider reducing precision of varying inputs to fragment "
          "shaders.",
          "cycles") {}

bool G76_MaliVar32IssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliVar32IssueCy, value);
}

G76_MaliTexSample::G76_MaliTexSample()
    : MaliMetricBase(
          "Texture samples",
          "This expression defines the number of texture samples made.", "") {}

bool G76_MaliTexSample::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexSample, value);
}

G76_MaliTexQuads::G76_MaliTexQuads()
    : MaliMetricBase("Texture requests",
                     "This counter increments for every quad-width texture "
                     "operation processed by the texture unit.",
                     "") {}

bool G76_MaliTexQuads::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexQuads, value);
}

G76_MaliTexQuadPass::G76_MaliTexQuadPass()
    : MaliMetricBase("Texture issues",
                     "This counter increments for every quad-width "
                     "filtering pass. A single texture operation is split "
                     "into multiple bilinear passes for:",
                     "") {}

bool G76_MaliTexQuadPass::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexQuadPass, value);
}

G76_MaliTexQuadPassDescMiss::G76_MaliTexQuadPassDescMiss()
    : MaliMetricBase(
          "Descriptor misses",
          "This counter increments for every quad-width filtering pass that "
          "misses in the resource or sampler descriptor cache. A high miss "
          "rate in the descriptor cache can indicate:",
          "") {}

bool G76_MaliTexQuadPassDescMiss::get_computed_value(double &value,
                                                     double timespan) {
  (void)timespan;
  return read_counter(MaliTexQuadPassDescMiss, value);
}

G76_MaliTexQuadPassMip::G76_MaliTexQuadPassMip()
    : MaliMetricBase(
          "Mipmapped texture issues",
          "This counter increments for every quad-width filtering pass that "
          "uses a mipmapped texture. For applications rendering a 3D scene, "
          "Arm recommends using mipmaps as much as possible to improve both "
          "image quality and performance.",
          "") {}

bool G76_MaliTexQuadPassMip::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliTexQuadPassMip, value);
}

G76_MaliTexQuadPassTri::G76_MaliTexQuadPassTri()
    : MaliMetricBase("Trilinear filtered issues",
                     "This counter increments for every quad-width "
                     "filtering pass that uses a trilinear filter.",
                     "") {}

bool G76_MaliTexQuadPassTri::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliTexQuadPassTri, value);
}

G76_MaliTexIssueCy::G76_MaliTexIssueCy()
    : MaliMetricBase("Texture unit issues",
                     "This expression measures the number of cycles the "
                     "texture unit was busy processing work.",
                     "cycles") {}

bool G76_MaliTexIssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexIssueCy, value);
}

G76_MaliTexFiltIssueCy::G76_MaliTexFiltIssueCy()
    : MaliMetricBase(
          "Filtering active",
          "This counter increments for every texture filtering issue cycle. "
          "This GPU can do 2x 2D bilinear texture samples per clock. More "
          "complex filtering operations are composed of multiple 2D bilinear "
          "samples, and take proportionally more filtering time to complete. "
          "Anisotropic filtering makes up to MAX_ANISOTROPY filtered "
          "subsamples of the current base filter type. For example, using "
          "trilinear filtering with a MAX_ANISOTROPY of 3 will require up to 6 "
          "bilinear filters.",
          "cycles") {}

bool G76_MaliTexFiltIssueCy::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliTexFiltIssueCy, value);
}

G76_MaliTexCacheCompressFetchRate::G76_MaliTexCacheCompressFetchRate()
    : MaliMetricBase(
          "Compressed line fetch rate",
          "This expression defines the percentage of texture line fetches that "
          "are from textures using API block compression, such as ASTC or "
          "ETC2. Texture compression significantly reduces memory bandwidth "
          "consumption, so aim to maximize this percentage by compressing all "
          "offline-authored texture assets. However, note that this counter "
          "does not include texture data fetches from framebuffers compressed "
          "with AFBC lossless compression.",
          "%") {}

bool G76_MaliTexCacheCompressFetchRate::get_computed_value(double &value,
                                                           double timespan) {
  (void)timespan;
  return read_counter(MaliTexCacheCompressFetchRate, value);
}

G76_MaliTexMipInstrRate::G76_MaliTexMipInstrRate()
    : MaliMetricBase(
          "Mipmapped sample rate",
          "This expression defines the percentage of texture operations "
          "accessing mipmapped textures. Mipmapping significantly improves "
          "image quality and memory bandwidth in 3D scenes with variable "
          "object view distance. Aim to enable mipmapping for all "
          "offline-authored texture assets in 3D content.",
          "%") {}

bool G76_MaliTexMipInstrRate::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliTexMipInstrRate, value);
}

G76_MaliTexTriInstrRate::G76_MaliTexTriInstrRate()
    : MaliMetricBase(
          "Trilinear sample rate",
          "This expression defines the percentage of texture operations using "
          "trilinear filtering. Trilinear samples are twice the cost of simple "
          "bilinear samples.",
          "%") {}

bool G76_MaliTexTriInstrRate::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliTexTriInstrRate, value);
}

G76_MaliTexCPI::G76_MaliTexCPI()
    : MaliMetricBase(
          "Texture CPI",
          "This expression defines the average number of texture filtering "
          "cycles per instruction. For texture-limited content that has a CPI "
          "higher than the optimal throughout of this core (2 samples per "
          "cycle), consider using simpler texture filters. See Texture unit "
          "issue cycles for details of the expected performance for different "
          "types of operation.",
          "") {}

bool G76_MaliTexCPI::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexCPI, value);
}

G76_MaliTexCacheUtil::G76_MaliTexCacheUtil()
    : MaliMetricBase("Cache utilization",
                     "This expression defines the percentage utilization of "
                     "the texturing unit cache lookup path.",
                     "%") {}

bool G76_MaliTexCacheUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexCacheUtil, value);
}

G76_MaliTexCacheLookup::G76_MaliTexCacheLookup()
    : MaliMetricBase(
          "Cache lookup",
          "This counter increments for every texture cache lookup cycle. A "
          "high number of cache lookups per pass can indicate a poor access "
          "pattern, that sparsely samples texels from a high resolution "
          "texture. This normally occurs for 3D content that has failed to use "
          "mipmaps, and so accesses the high resolution level 0 surface when "
          "an object is distant from the camera.",
          "") {}

bool G76_MaliTexCacheLookup::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliTexCacheLookup, value);
}

G76_MaliTexCacheFetch::G76_MaliTexCacheFetch()
    : MaliMetricBase("Line fetches",
                     "This counter increments for every texture line fetch "
                     "from the L2 cache.",
                     "") {}

bool G76_MaliTexCacheFetch::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexCacheFetch, value);
}

G76_MaliTexCacheCompressFetch::G76_MaliTexCacheCompressFetch()
    : MaliMetricBase(
          "Compressed line fetches",
          "This counter increments for every texture line fetch from the L2 "
          "cache that is a block compressed texture. Note that this counter "
          "excludes lines compressed using the AFBC lossless compression "
          "scheme. In addition to the main units, covered in earlier sections, "
          "the shader core has several other units that can be measured. "
          "Performance counters in this section show the workload on these "
          "other units.",
          "") {}

bool G76_MaliTexCacheCompressFetch::get_computed_value(double &value,
                                                       double timespan) {
  (void)timespan;
  return read_counter(MaliTexCacheCompressFetch, value);
}

G76_MaliSCBusFFEL2RdBy::G76_MaliSCBusFFEL2RdBy()
    : MaliMetricBase(
          "Fragment front-end bytes",
          "This expression defines the total number of bytes read from the L2 "
          "memory system by the fragment front-end.",
          "bytes") {}

bool G76_MaliSCBusFFEL2RdBy::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusFFEL2RdBy, value);
}

G76_MaliSCBusLSL2RdBy::G76_MaliSCBusLSL2RdBy()
    : MaliMetricBase(
          "Load/store unit bytes",
          "This expression defines the total number of bytes read from the L2 "
          "memory system by the load/store unit.",
          "bytes") {}

bool G76_MaliSCBusLSL2RdBy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSL2RdBy, value);
}

G76_MaliSCBusTexL2RdBy::G76_MaliSCBusTexL2RdBy()
    : MaliMetricBase("Texture unit bytes",
                     "This expression defines the total number of bytes "
                     "read from the L2 memory system by the texture unit.",
                     "bytes") {}

bool G76_MaliSCBusTexL2RdBy::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTexL2RdBy, value);
}

G76_MaliSCBusFFEExtRdBy::G76_MaliSCBusFFEExtRdBy()
    : MaliMetricBase(
          "Fragment front-end bytes",
          "This expression defines the total number of bytes read from the "
          "external memory system by the fragment front-end.",
          "bytes") {}

bool G76_MaliSCBusFFEExtRdBy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusFFEExtRdBy, value);
}

G76_MaliSCBusLSExtRdBy::G76_MaliSCBusLSExtRdBy()
    : MaliMetricBase(
          "Load/store unit bytes",
          "This expression defines the total number of bytes read from the "
          "external memory system by the load/store unit.",
          "bytes") {}

bool G76_MaliSCBusLSExtRdBy::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSExtRdBy, value);
}

G76_MaliSCBusTexExtRdBy::G76_MaliSCBusTexExtRdBy()
    : MaliMetricBase(
          "Texture unit bytes",
          "This expression defines the total number of bytes read from the "
          "external memory system by the texture unit.",
          "bytes") {}

bool G76_MaliSCBusTexExtRdBy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTexExtRdBy, value);
}

G76_MaliSCBusLSWrBy::G76_MaliSCBusLSWrBy()
    : MaliMetricBase(
          "Load/store unit bytes",
          "This expression defines the total number of bytes written to the L2 "
          "memory system by the load/store unit.",
          "bytes") {}

bool G76_MaliSCBusLSWrBy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSWrBy, value);
}

G76_MaliSCBusTileWrBy::G76_MaliSCBusTileWrBy()
    : MaliMetricBase(
          "Tile unit bytes",
          "This expression defines the total number of bytes written to the L2 "
          "memory system by the tile write-back unit.",
          "bytes") {}

bool G76_MaliSCBusTileWrBy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTileWrBy, value);
}

G76_MaliSCBusLSL2RdByPerRd::G76_MaliSCBusLSL2RdByPerRd()
    : MaliMetricBase(
          "L2 read bytes/cy",
          "This expression defines the average number of bytes read from the "
          "L2 memory system by the load/store unit per read cycle. This metric "
          "gives some idea how effectively data is being cached in the L1 "
          "load/store cache. If more bytes are being requested per access than "
          "you would expect for the data layout you are using, review your "
          "data layout and access patterns.",
          "") {}

bool G76_MaliSCBusLSL2RdByPerRd::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSL2RdByPerRd, value);
}

G76_MaliSCBusLSWrByPerWr::G76_MaliSCBusLSWrByPerWr()
    : MaliMetricBase(
          "L2 write bytes/cy",
          "This expression defines the average number of bytes written to the "
          "L2 memory system by the load/store unit per write cycle. If more "
          "bytes are being written per access than you would expect for the "
          "data layout you are using, review your data layout and access "
          "patterns to improve cache locality.",
          "") {}

bool G76_MaliSCBusLSWrByPerWr::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSWrByPerWr, value);
}

G76_MaliSCBusLSExtRdByPerRd::G76_MaliSCBusLSExtRdByPerRd()
    : MaliMetricBase(
          "External read bytes/cy",
          "This expression defines the average number of bytes read from the "
          "external memory system by the load/store unit per read cycle. This "
          "metric indicates how effectively data is being cached in the L2 "
          "cache. If more bytes are being requested per access than you would "
          "expect for the data layout you are using, review your data layout "
          "and access patterns.",
          "") {}

bool G76_MaliSCBusLSExtRdByPerRd::get_computed_value(double &value,
                                                     double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSExtRdByPerRd, value);
}

G76_MaliSCBusTexL2RdByPerRd::G76_MaliSCBusTexL2RdByPerRd()
    : MaliMetricBase(
          "L2 read bytes/cy",
          "This expression defines the average number of bytes read from the "
          "L2 memory system by the texture unit per filtering cycle. This "
          "metric indicates how effectively textures are being cached in the "
          "L1 texture cache. If more bytes are being requested per access than "
          "you would expect for the format you are using, review your texture "
          "settings. Arm recommends:",
          "") {}

bool G76_MaliSCBusTexL2RdByPerRd::get_computed_value(double &value,
                                                     double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTexL2RdByPerRd, value);
}

G76_MaliSCBusTexExtRdByPerRd::G76_MaliSCBusTexExtRdByPerRd()
    : MaliMetricBase(
          "External read bytes/cy",
          "This expression defines the average number of bytes read from the "
          "external memory system by the texture unit per filtering cycle. "
          "This metric indicates how effectively textures are being cached in "
          "the L2 cache. If more bytes are being requested per access than you "
          "would expect for the format you are using, review your texture "
          "settings. Arm recommends:",
          "") {}

bool G76_MaliSCBusTexExtRdByPerRd::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTexExtRdByPerRd, value);
}

G76_MaliSCBusTileWrBPerPx::G76_MaliSCBusTileWrBPerPx()
    : MaliMetricBase(
          "External write bytes/px",
          "This expression defines the average number of bytes written to the "
          "L2 memory system by the tile unit per output pixel. If more bytes "
          "are being written per pixel than expected, Arm recommends:",
          "") {}

bool G76_MaliSCBusTileWrBPerPx::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTileWrBPerPx, value);
}

G76_MaliGeomPosShadTask::G76_MaliGeomPosShadTask()
    : MaliMetricBase(
          "Position shading requests",
          "This counter increments for every position shading request in the "
          "tiler geometry flow. Position shading runs the first part of the "
          "vertex shader, computing the position required to perform clipping "
          "and culling. A vertex that has been evicted from the post-transform "
          "cache must be reshaded if used again, so your index buffers must "
          "have good spatial locality of index reuse. Each request contains 4 "
          "vertices. Note that not all types of draw call use this tiler "
          "workflow, so this counter might not account for all submitted "
          "geometry.",
          "") {}

bool G76_MaliGeomPosShadTask::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliGeomPosShadTask, value);
}

G76_MaliGeomVarShadTask::G76_MaliGeomVarShadTask()
    : MaliMetricBase(
          "Varying shading requests",
          "This counter increments for every varying shading request in the "
          "tiler geometry flow. Varying shading runs the second part of the "
          "vertex shader, for any primitive that survives clipping and "
          "culling. The same vertex is shaded multiple times if it has been "
          "evicted from the post-transform cache before reuse occurs. Keep "
          "good spatial locality of index reuse in your index buffers. Each "
          "request contains 4 vertices. Note that not all types of draw call "
          "use this tiler workflow, so this counter might not account for all "
          "submitted geometry.",
          "") {}

bool G76_MaliGeomVarShadTask::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliGeomVarShadTask, value);
}

G76_MaliTilerPosCacheHitRate::G76_MaliTilerPosCacheHitRate()
    : MaliMetricBase(
          "Position read hit rate",
          "This expression defines the percentage hit rate of the tiler "
          "position cache used for the index-driven vertex shading pipeline.",
          "%") {}

bool G76_MaliTilerPosCacheHitRate::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliTilerPosCacheHitRate, value);
}

G76_MaliTilerVarCacheHitRate::G76_MaliTilerVarCacheHitRate()
    : MaliMetricBase(
          "Varying read hit rate",
          "This expression defines the percentage hit rate of the tiler "
          "varying cache used for the index-driven vertex shading pipeline.",
          "%") {}

bool G76_MaliTilerVarCacheHitRate::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliTilerVarCacheHitRate, value);
}

G76_MaliL2CacheRdLookup::G76_MaliL2CacheRdLookup()
    : MaliMetricBase(
          "Read lookups",
          "This counter increments for every L2 cache read lookup made.", "") {}

bool G76_MaliL2CacheRdLookup::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliL2CacheRdLookup, value);
}

G76_MaliL2CacheWrLookup::G76_MaliL2CacheWrLookup()
    : MaliMetricBase(
          "Write lookups",
          "This counter increments for every L2 cache write lookup made.", "") {
}

bool G76_MaliL2CacheWrLookup::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliL2CacheWrLookup, value);
}

G76_MaliL2CacheRdMissRate::G76_MaliL2CacheRdMissRate()
    : MaliMetricBase("Read miss rate",
                     "This expression defines the percentage of internal L2 "
                     "cache reads that result in an external read.",
                     "%") {}

bool G76_MaliL2CacheRdMissRate::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliL2CacheRdMissRate, value);
}

G76_MaliL2CacheWrMissRate::G76_MaliL2CacheWrMissRate()
    : MaliMetricBase("Write miss rate",
                     "This expression defines the percentage of internal L2 "
                     "cache writes that result in an external write.",
                     "%") {}

bool G76_MaliL2CacheWrMissRate::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliL2CacheWrMissRate, value);
}

G76Metrics::G76Metrics() {
  {
    MaliMetricsLabel metric_group("GPU Cycles", "GPU Cycles");
    metric_group.add_metric(std::make_unique<G76_MaliGPUActiveCy>());
    metric_group.add_metric(std::make_unique<G76_MaliNonFragQueueActiveCy>());
    metric_group.add_metric(std::make_unique<G76_MaliFragQueueActiveCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("GPU Utilization", "GPU Utilization");
    metric_group.add_metric(std::make_unique<G76_MaliNonFragQueueUtil>());
    metric_group.add_metric(std::make_unique<G76_MaliFragQueueUtil>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("External Bus Bytes", "External Bus Bytes");
    metric_group.add_metric(std::make_unique<G76_MaliExtBusRdBy>());
    metric_group.add_metric(std::make_unique<G76_MaliExtBusWrBy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("External Bus Bandwidth",
                                  "External Bus Bandwidth");
    metric_group.add_metric(std::make_unique<G76_MaliExtBusRdBPS>());
    metric_group.add_metric(std::make_unique<G76_MaliExtBusWrBPS>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("External Bus Stall Rate",
                                  "External Bus Stall Rate");
    metric_group.add_metric(std::make_unique<G76_MaliExtBusRdStallRate>());
    metric_group.add_metric(std::make_unique<G76_MaliExtBusWrStallRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("External Bus Read Latency",
                                  "External Bus Read Latency");
    metric_group.add_metric(std::make_unique<G76_MaliExtBusRdLat0>());
    metric_group.add_metric(std::make_unique<G76_MaliExtBusRdLat128>());
    metric_group.add_metric(std::make_unique<G76_MaliExtBusRdLat192>());
    metric_group.add_metric(std::make_unique<G76_MaliExtBusRdLat256>());
    metric_group.add_metric(std::make_unique<G76_MaliExtBusRdLat320>());
    metric_group.add_metric(std::make_unique<G76_MaliExtBusRdLat384>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Input Primitives", "Input Primitives");
    metric_group.add_metric(std::make_unique<G76_MaliGeomTotalPrim>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Primitive Culling", "Primitive Culling");
    metric_group.add_metric(std::make_unique<G76_MaliGeomVisiblePrim>());
    metric_group.add_metric(std::make_unique<G76_MaliGeomTotalCullPrim>());
    metric_group.add_metric(
        std::make_unique<G76_MaliGeomFaceXYPlaneCullPrim>());
    metric_group.add_metric(std::make_unique<G76_MaliGeomZPlaneCullPrim>());
    metric_group.add_metric(std::make_unique<G76_MaliGeomSampleCullPrim>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Primitive Culling Rate",
                                  "Primitive Culling Rate");
    metric_group.add_metric(std::make_unique<G76_MaliGeomVisibleRate>());
    metric_group.add_metric(
        std::make_unique<G76_MaliGeomFaceXYPlaneCullRate>());
    metric_group.add_metric(std::make_unique<G76_MaliGeomZPlaneCullRate>());
    metric_group.add_metric(std::make_unique<G76_MaliGeomSampleCullRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Geometry Threads", "Geometry Threads");
    metric_group.add_metric(std::make_unique<G76_MaliGeomPosShadThread>());
    metric_group.add_metric(std::make_unique<G76_MaliGeomVarShadThread>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Geometry Efficiency", "Geometry Efficiency");
    metric_group.add_metric(
        std::make_unique<G76_MaliGeomPosShadThreadPerPrim>());
    metric_group.add_metric(
        std::make_unique<G76_MaliGeomVarShadThreadPerPrim>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Output pixels", "Output pixels");
    metric_group.add_metric(std::make_unique<G76_MaliGPUPix>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Overdraw", "Overdraw");
    metric_group.add_metric(std::make_unique<G76_MaliFragOverdraw>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Average Workload Cost",
                                  "Average Workload Cost");
    metric_group.add_metric(std::make_unique<G76_MaliGPUCyPerPix>());
    metric_group.add_metric(std::make_unique<G76_MaliNonFragThroughputCy>());
    metric_group.add_metric(std::make_unique<G76_MaliFragThroughputCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core Cycles", "Shader Core Cycles");
    metric_group.add_metric(std::make_unique<G76_MaliNonFragActiveCy>());
    metric_group.add_metric(std::make_unique<G76_MaliFragActiveCy>());
    metric_group.add_metric(std::make_unique<G76_MaliFragFPKActiveCy>());
    metric_group.add_metric(std::make_unique<G76_MaliCoreActiveCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core Utilization",
                                  "Shader Core Utilization");
    metric_group.add_metric(std::make_unique<G76_MaliNonFragUtil>());
    metric_group.add_metric(std::make_unique<G76_MaliFragUtil>());
    metric_group.add_metric(std::make_unique<G76_MaliFragFPKBUtil>());
    metric_group.add_metric(std::make_unique<G76_MaliCoreUtil>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment Primitives", "Fragment Primitives");
    metric_group.add_metric(std::make_unique<G76_MaliFragRastPrim>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment Quads", "Fragment Quads");
    metric_group.add_metric(std::make_unique<G76_MaliFragRastQd>());
    metric_group.add_metric(std::make_unique<G76_MaliFragShadedQd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment ZS Quads", "Fragment ZS Quads");
    metric_group.add_metric(std::make_unique<G76_MaliFragEZSTestQd>());
    metric_group.add_metric(std::make_unique<G76_MaliFragEZSKillQd>());
    metric_group.add_metric(std::make_unique<G76_MaliFragEZSUpdateQd>());
    metric_group.add_metric(std::make_unique<G76_MaliFragFPKKillQd>());
    metric_group.add_metric(std::make_unique<G76_MaliFragLZSKillQd>());
    metric_group.add_metric(std::make_unique<G76_MaliFragLZSTestQd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("ZS Unit Test Rate", "ZS Unit Test Rate");
    metric_group.add_metric(std::make_unique<G76_MaliFragEZSKillRate>());
    metric_group.add_metric(std::make_unique<G76_MaliFragEZSTestRate>());
    metric_group.add_metric(std::make_unique<G76_MaliFragEZSUpdateRate>());
    metric_group.add_metric(std::make_unique<G76_MaliFragOpaqueQdRate>());
    metric_group.add_metric(std::make_unique<G76_MaliFragFPKKillRate>());
    metric_group.add_metric(std::make_unique<G76_MaliFragLZSKillRate>());
    metric_group.add_metric(std::make_unique<G76_MaliFragLZSTestRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment FPK HSR Quads",
                                  "Fragment FPK HSR Quads");
    metric_group.add_metric(std::make_unique<G76_MaliFragTransparentQd>());
    metric_group.add_metric(std::make_unique<G76_MaliFragOpaqueQd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment Workload Properties",
                                  "Fragment Workload Properties");
    metric_group.add_metric(std::make_unique<G76_MaliFragPartWarpRate>());
    metric_group.add_metric(std::make_unique<G76_MaliFragTileKillRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core Unit Utilization",
                                  "Shader Core Unit Utilization");
    metric_group.add_metric(std::make_unique<G76_MaliALUUtil>());
    metric_group.add_metric(std::make_unique<G76_MaliLSUtil>());
    metric_group.add_metric(std::make_unique<G76_MaliVarUtil>());
    metric_group.add_metric(std::make_unique<G76_MaliTexUtil>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Warps", "Shader Warps");
    metric_group.add_metric(std::make_unique<G76_MaliNonFragWarp>());
    metric_group.add_metric(std::make_unique<G76_MaliFragWarp>());
    metric_group.add_metric(std::make_unique<G76_MaliCoreFullWarp>());
    metric_group.add_metric(std::make_unique<G76_MaliFragPartWarp>());
    metric_group.add_metric(std::make_unique<G76_MaliCoreAllRegsWarp>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Threads", "Shader Threads");
    metric_group.add_metric(std::make_unique<G76_MaliNonFragThread>());
    metric_group.add_metric(std::make_unique<G76_MaliFragThread>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Workload Properties",
                                  "Shader Workload Properties");
    metric_group.add_metric(std::make_unique<G76_MaliCoreFullWarpRate>());
    metric_group.add_metric(std::make_unique<G76_MaliCoreAllRegsWarpRate>());
    metric_group.add_metric(std::make_unique<G76_MaliEngDivergedInstrRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("ALU Cycles", "ALU Cycles");
    metric_group.add_metric(std::make_unique<G76_MaliALUIssueCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("ALU Instructions", "ALU Instructions");
    metric_group.add_metric(std::make_unique<G76_MaliEngInstr>());
    metric_group.add_metric(std::make_unique<G76_MaliEngDivergedInstr>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Load/Store Unit Cycles",
                                  "Load/Store Unit Cycles");
    metric_group.add_metric(std::make_unique<G76_MaliLSIssueCy>());
    metric_group.add_metric(std::make_unique<G76_MaliLSRdCy>());
    metric_group.add_metric(std::make_unique<G76_MaliLSWrCy>());
    metric_group.add_metric(std::make_unique<G76_MaliLSAtomic>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Varying Unit Cycles", "Varying Unit Cycles");
    metric_group.add_metric(std::make_unique<G76_MaliVarIssueCy>());
    metric_group.add_metric(std::make_unique<G76_MaliVar16IssueCy>());
    metric_group.add_metric(std::make_unique<G76_MaliVar32IssueCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Requests",
                                  "Texture Unit Requests");
    metric_group.add_metric(std::make_unique<G76_MaliTexSample>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Quads", "Texture Unit Quads");
    metric_group.add_metric(std::make_unique<G76_MaliTexQuads>());
    metric_group.add_metric(std::make_unique<G76_MaliTexQuadPass>());
    metric_group.add_metric(std::make_unique<G76_MaliTexQuadPassDescMiss>());
    metric_group.add_metric(std::make_unique<G76_MaliTexQuadPassMip>());
    metric_group.add_metric(std::make_unique<G76_MaliTexQuadPassTri>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Cycles", "Texture Unit Cycles");
    metric_group.add_metric(std::make_unique<G76_MaliTexIssueCy>());
    metric_group.add_metric(std::make_unique<G76_MaliTexFiltIssueCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Usage Rate",
                                  "Texture Unit Usage Rate");
    metric_group.add_metric(
        std::make_unique<G76_MaliTexCacheCompressFetchRate>());
    metric_group.add_metric(std::make_unique<G76_MaliTexMipInstrRate>());
    metric_group.add_metric(std::make_unique<G76_MaliTexTriInstrRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit CPI", "Texture Unit CPI");
    metric_group.add_metric(std::make_unique<G76_MaliTexCPI>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Utilization",
                                  "Texture Unit Utilization");
    metric_group.add_metric(std::make_unique<G76_MaliTexCacheUtil>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Cache Cycles",
                                  "Texture Unit Cache Cycles");
    metric_group.add_metric(std::make_unique<G76_MaliTexCacheLookup>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Cache", "Texture Unit Cache");
    metric_group.add_metric(std::make_unique<G76_MaliTexCacheFetch>());
    metric_group.add_metric(std::make_unique<G76_MaliTexCacheCompressFetch>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core L2 Read Bytes",
                                  "Shader Core L2 Read Bytes");
    metric_group.add_metric(std::make_unique<G76_MaliSCBusFFEL2RdBy>());
    metric_group.add_metric(std::make_unique<G76_MaliSCBusLSL2RdBy>());
    metric_group.add_metric(std::make_unique<G76_MaliSCBusTexL2RdBy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core External Read Bytes",
                                  "Shader Core External Read Bytes");
    metric_group.add_metric(std::make_unique<G76_MaliSCBusFFEExtRdBy>());
    metric_group.add_metric(std::make_unique<G76_MaliSCBusLSExtRdBy>());
    metric_group.add_metric(std::make_unique<G76_MaliSCBusTexExtRdBy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core L2 Write Bytes",
                                  "Shader Core L2 Write Bytes");
    metric_group.add_metric(std::make_unique<G76_MaliSCBusLSWrBy>());
    metric_group.add_metric(std::make_unique<G76_MaliSCBusTileWrBy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Load/Store Unit Bytes/Cycle",
                                  "Load/Store Unit Bytes/Cycle");
    metric_group.add_metric(std::make_unique<G76_MaliSCBusLSL2RdByPerRd>());
    metric_group.add_metric(std::make_unique<G76_MaliSCBusLSWrByPerWr>());
    metric_group.add_metric(std::make_unique<G76_MaliSCBusLSExtRdByPerRd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Bytes/Cycle",
                                  "Texture Unit Bytes/Cycle");
    metric_group.add_metric(std::make_unique<G76_MaliSCBusTexL2RdByPerRd>());
    metric_group.add_metric(std::make_unique<G76_MaliSCBusTexExtRdByPerRd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Tile Unit Bytes/Pixel",
                                  "Tile Unit Bytes/Pixel");
    metric_group.add_metric(std::make_unique<G76_MaliSCBusTileWrBPerPx>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Tiler Shading Requests",
                                  "Tiler Shading Requests");
    metric_group.add_metric(std::make_unique<G76_MaliGeomPosShadTask>());
    metric_group.add_metric(std::make_unique<G76_MaliGeomVarShadTask>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Vertex Cache Hit Rate",
                                  "Vertex Cache Hit Rate");
    metric_group.add_metric(std::make_unique<G76_MaliTilerPosCacheHitRate>());
    metric_group.add_metric(std::make_unique<G76_MaliTilerVarCacheHitRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("L2 Cache Lookups", "L2 Cache Lookups");
    metric_group.add_metric(std::make_unique<G76_MaliL2CacheRdLookup>());
    metric_group.add_metric(std::make_unique<G76_MaliL2CacheWrLookup>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("L2 Cache Miss Rate", "L2 Cache Miss Rate");
    metric_group.add_metric(std::make_unique<G76_MaliL2CacheRdMissRate>());
    metric_group.add_metric(std::make_unique<G76_MaliL2CacheWrMissRate>());
    labels_.push_back(std::move(metric_group));
  }
}
