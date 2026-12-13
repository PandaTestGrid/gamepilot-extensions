#include "mali_g71_metrics.h"

#include <utility>

G71_MaliGPUActiveCy::G71_MaliGPUActiveCy()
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

bool G71_MaliGPUActiveCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliGPUActiveCy, value);
}

G71_MaliNonFragQueueActiveCy::G71_MaliNonFragQueueActiveCy()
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

bool G71_MaliNonFragQueueActiveCy::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragQueueActiveCy, value);
}

G71_MaliFragQueueActiveCy::G71_MaliFragQueueActiveCy()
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

bool G71_MaliFragQueueActiveCy::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliFragQueueActiveCy, value);
}

G71_MaliNonFragQueueUtil::G71_MaliNonFragQueueUtil()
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

bool G71_MaliNonFragQueueUtil::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragQueueUtil, value);
}

G71_MaliFragQueueUtil::G71_MaliFragQueueUtil()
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

bool G71_MaliFragQueueUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragQueueUtil, value);
}

G71_MaliExtBusRdBy::G71_MaliExtBusRdBy()
    : MaliMetricBase("Read bytes",
                     "This expression defines the total "
                     "output read bandwidth for the GPU.",
                     "bytes") {}

bool G71_MaliExtBusRdBy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdBy, value);
}

G71_MaliExtBusWrBy::G71_MaliExtBusWrBy()
    : MaliMetricBase("Write bytes",
                     "This expression defines the total "
                     "output write bandwidth for the GPU.",
                     "bytes") {}

bool G71_MaliExtBusWrBy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusWrBy, value);
}

G71_MaliExtBusRdBPS::G71_MaliExtBusRdBPS()
    : MaliMetricBase(
          "Read bandwidth",
          "This expression defines the total output read bandwidth for the "
          "GPU, measured in bytes per second.",
          "bytes/s") {}

bool G71_MaliExtBusRdBPS::get_computed_value(double &value, double timespan) {
  double read_bytes = 0.0;
  if (!read_counter(MaliExtBusRdBy, read_bytes)) {
    return false;
  }
  value = read_bytes / timespan;
  return true;
}

G71_MaliExtBusWrBPS::G71_MaliExtBusWrBPS()
    : MaliMetricBase(
          "Write bandwidth",
          "This expression defines the total output write bandwidth for the "
          "GPU, measured in bytes per second.",
          "bytes/s") {}

bool G71_MaliExtBusWrBPS::get_computed_value(double &value, double timespan) {
  double write_bytes = 0.0;
  if (!read_counter(MaliExtBusWrBy, write_bytes)) {
    return false;
  }
  value = write_bytes / timespan;
  return true;
}

G71_MaliExtBusRdStallRate::G71_MaliExtBusRdStallRate()
    : MaliMetricBase("Read stall rate",
                     "This expression defines the percentage of GPU cycles "
                     "with a memory stall on an external read transaction. "
                     "Stall rates can be reduced by reducing the size of "
                     "data resources, such as buffers or textures.",
                     "%") {}

bool G71_MaliExtBusRdStallRate::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdStallRate, value);
}

G71_MaliExtBusWrStallRate::G71_MaliExtBusWrStallRate()
    : MaliMetricBase("Write stall rate",
                     "This expression defines the percentage of GPU cycles "
                     "with a memory stall on an external write transaction. "
                     "Stall rates can be reduced by reducing geometry "
                     "complexity, or the size of framebuffers in memory.",
                     "%") {}

bool G71_MaliExtBusWrStallRate::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusWrStallRate, value);
}

G71_MaliExtBusRdLat0::G71_MaliExtBusRdLat0()
    : MaliMetricBase(
          "0-127 cycles",
          "This counter increments for every data beat that is returned "
          "between 0 and 127 cycles after the read transaction started. This "
          "latency is considered a fast access response speed.",
          "cycles") {}

bool G71_MaliExtBusRdLat0::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat0, value);
}

G71_MaliExtBusRdLat128::G71_MaliExtBusRdLat128()
    : MaliMetricBase(
          "128-191 cycles",
          "This counter increments for every data beat that is returned "
          "between 128 and 191 cycles after the read transaction started. This "
          "latency is considered a normal access response speed.",
          "cycles") {}

bool G71_MaliExtBusRdLat128::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat128, value);
}

G71_MaliExtBusRdLat192::G71_MaliExtBusRdLat192()
    : MaliMetricBase(
          "192-255 cycles",
          "This counter increments for every data beat that is returned "
          "between 192 and 255 cycles after the read transaction started. This "
          "latency is considered a normal access response speed.",
          "cycles") {}

bool G71_MaliExtBusRdLat192::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat192, value);
}

G71_MaliExtBusRdLat256::G71_MaliExtBusRdLat256()
    : MaliMetricBase(
          "256-319 cycles",
          "This counter increments for every data beat that is returned "
          "between 256 and 319 cycles after the read transaction started. This "
          "latency is considered a slow access response speed.",
          "cycles") {}

bool G71_MaliExtBusRdLat256::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat256, value);
}

G71_MaliExtBusRdLat320::G71_MaliExtBusRdLat320()
    : MaliMetricBase(
          "320-383 cycles",
          "This counter increments for every data beat that is returned "
          "between 320 and 383 cycles after the read transaction started. This "
          "latency is considered a slow access response speed.",
          "cycles") {}

bool G71_MaliExtBusRdLat320::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat320, value);
}

G71_MaliExtBusRdLat384::G71_MaliExtBusRdLat384()
    : MaliMetricBase(
          "384+ cycles",
          "This expression increments for every read beat that is returned at "
          "least 384 cycles after the transaction started. This latency is "
          "considered a very slow access response speed.",
          "cycles") {}

bool G71_MaliExtBusRdLat384::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat384, value);
}

G71_MaliGeomTotalPrim::G71_MaliGeomTotalPrim()
    : MaliMetricBase(
          "Input primitives",
          "This expression defines the total number of input primitives to the "
          "rendering process. High complexity geometry is one of the most "
          "expensive inputs to the GPU, because vertices are much larger than "
          "compressed texels. Optimize your geometry to minimize mesh "
          "complexity, using dynamic level-of-detail and normal maps to reduce "
          "the number of primitives required.",
          "") {}

bool G71_MaliGeomTotalPrim::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliGeomTotalPrim, value);
}

G71_MaliGeomVisiblePrim::G71_MaliGeomVisiblePrim()
    : MaliMetricBase(
          "Visible primitives",
          "This counter increments for every visible primitive that survives "
          "all culling stages. All fragments of the primitive might be "
          "occluded by other primitives closer to the camera, and so produce "
          "no visible output.",
          "") {}

bool G71_MaliGeomVisiblePrim::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliGeomVisiblePrim, value);
}

G71_MaliGeomTotalCullPrim::G71_MaliGeomTotalCullPrim()
    : MaliMetricBase(
          "Culled primitives",
          "This expression defines the number of primitives that were culled "
          "during the rendering process, for any reason. For efficient 3D "
          "content, it is expected that only 50% of primitives are visible "
          "because back-face culling is used to remove half of each model.",
          "") {}

bool G71_MaliGeomTotalCullPrim::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliGeomTotalCullPrim, value);
}

G71_MaliGeomFaceXYPlaneCullPrim::G71_MaliGeomFaceXYPlaneCullPrim()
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

bool G71_MaliGeomFaceXYPlaneCullPrim::get_computed_value(double &value,
                                                         double timespan) {
  (void)timespan;
  return read_counter(MaliGeomFaceXYPlaneCullPrim, value);
}

G71_MaliGeomZPlaneCullPrim::G71_MaliGeomZPlaneCullPrim()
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

bool G71_MaliGeomZPlaneCullPrim::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliGeomZPlaneCullPrim, value);
}

G71_MaliGeomSampleCullPrim::G71_MaliGeomSampleCullPrim()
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

bool G71_MaliGeomSampleCullPrim::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliGeomSampleCullPrim, value);
}

G71_MaliGeomVisibleRate::G71_MaliGeomVisibleRate()
    : MaliMetricBase(
          "Visible primitive rate",
          "This expression defines the percentage of primitives that are "
          "visible after culling. For efficient 3D content, it is expected "
          "that only 50% of primitives are visible because back-face culling "
          "is used to remove half of each model.",
          "%") {}

bool G71_MaliGeomVisibleRate::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliGeomVisibleRate, value);
}

G71_MaliGeomFaceXYPlaneCullRate::G71_MaliGeomFaceXYPlaneCullRate()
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

bool G71_MaliGeomFaceXYPlaneCullRate::get_computed_value(double &value,
                                                         double timespan) {
  (void)timespan;
  return read_counter(MaliGeomFaceXYPlaneCullRate, value);
}

G71_MaliGeomZPlaneCullRate::G71_MaliGeomZPlaneCullRate()
    : MaliMetricBase(
          "Z plane culled primitive rate",
          "This expression defines the percentage of primitives entering the Z "
          "plane culling test that are culled by it. Primitives that are "
          "closer than the frustum near clip plane, or further away than the "
          "frustum far clip plane, are culled by this stage. Seeing a "
          "significant proportion of triangles culled at this stage can be "
          "indicative of insufficient application software culling.",
          "%") {}

bool G71_MaliGeomZPlaneCullRate::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliGeomZPlaneCullRate, value);
}

G71_MaliGeomSampleCullRate::G71_MaliGeomSampleCullRate()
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

bool G71_MaliGeomSampleCullRate::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliGeomSampleCullRate, value);
}

G71_MaliGeomPosShadThread::G71_MaliGeomPosShadThread()
    : MaliMetricBase("Position shading threads",
                     "This expression defines the number of position shader "
                     "thread invocations.",
                     "") {}

bool G71_MaliGeomPosShadThread::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliGeomPosShadThread, value);
}

G71_MaliGeomVarShadThread::G71_MaliGeomVarShadThread()
    : MaliMetricBase("Varying shading threads",
                     "This expression defines the number of varying shader "
                     "thread invocations.",
                     "") {}

bool G71_MaliGeomVarShadThread::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliGeomVarShadThread, value);
}

G71_MaliGeomPosShadThreadPerPrim::G71_MaliGeomPosShadThreadPerPrim()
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

bool G71_MaliGeomPosShadThreadPerPrim::get_computed_value(double &value,
                                                          double timespan) {
  (void)timespan;
  return read_counter(MaliGeomPosShadThreadPerPrim, value);
}

G71_MaliGeomVarShadThreadPerPrim::G71_MaliGeomVarShadThreadPerPrim()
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

bool G71_MaliGeomVarShadThreadPerPrim::get_computed_value(double &value,
                                                          double timespan) {
  (void)timespan;
  return read_counter(MaliGeomVarShadThreadPerPrim, value);
}

G71_MaliGPUPix::G71_MaliGPUPix()
    : MaliMetricBase(
          "Pixels",
          "This expression defines the total number of pixels that are shaded "
          "by the GPU, including on-screen and off-screen render passes. This "
          "measure can be a slight overestimate because it assumes all pixels "
          "in each active 32 x 32 pixel region are shaded. If the rendered "
          "region does not align with 32 pixel aligned boundaries, then this "
          "metric includes pixels that are not actually shaded.",
          "") {}

bool G71_MaliGPUPix::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliGPUPix, value);
}

G71_MaliFragOverdraw::G71_MaliFragOverdraw()
    : MaliMetricBase(
          "Fragments/pixel",
          "This expression computes the number of fragments shaded per output "
          "pixel. GPU processing cost per pixel accumulates with the layer "
          "count. High overdraw can build up to a significant processing cost, "
          "especially when rendering to a high-resolution framebuffer. "
          "Minimize overdraw by rendering opaque objects front-to-back and "
          "minimizing use of blended transparent layers.",
          "") {}

bool G71_MaliFragOverdraw::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragOverdraw, value);
}

G71_MaliGPUCyPerPix::G71_MaliGPUCyPerPix()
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

bool G71_MaliGPUCyPerPix::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliGPUCyPerPix, value);
}

G71_MaliNonFragThroughputCy::G71_MaliNonFragThroughputCy()
    : MaliMetricBase(
          "Shader cycles/non-fragment thread",
          "This expression defines the average number of shader core cycles "
          "per non-fragment thread. This measurement captures the overall "
          "shader core throughput, not the shader processing cost. It will be "
          "impacted by cycles lost to stalls that could not be hidden by other "
          "processing. In addition, it will be impacted by any fragment "
          "workloads that are running concurrently in the shader core.",
          "") {}

bool G71_MaliNonFragThroughputCy::get_computed_value(double &value,
                                                     double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragThroughputCy, value);
}

G71_MaliFragThroughputCy::G71_MaliFragThroughputCy()
    : MaliMetricBase(
          "Shader cycles/fragment thread",
          "This expression defines the average number of shader core cycles "
          "per fragment thread. This measurement captures the overall shader "
          "core throughput, not the shader processing cost. It will be "
          "impacted by cycles lost to stalls that could not be hidden by other "
          "processing. In addition, it will be impacted by any fragment "
          "workloads that are running concurrently in the shader core.",
          "") {}

bool G71_MaliFragThroughputCy::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragThroughputCy, value);
}

G71_MaliNonFragActiveCy::G71_MaliNonFragActiveCy()
    : MaliMetricBase(
          "Non-fragment active",
          "This counter increments every clock cycle when the shader core is "
          "processing some non-fragment workload. Active processing includes "
          "any cycle that non-fragment work is queued in the fixed-function "
          "front-end or programmable core.",
          "cycles") {}

bool G71_MaliNonFragActiveCy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragActiveCy, value);
}

G71_MaliFragActiveCy::G71_MaliFragActiveCy()
    : MaliMetricBase(
          "Fragment active",
          "This counter increments every clock cycle when the shader core is "
          "processing some fragment workload. Active processing includes any "
          "cycle that fragment work is running anywhere in the fixed-function "
          "front-end, fixed-function back-end, or programmable core.",
          "cycles") {}

bool G71_MaliFragActiveCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragActiveCy, value);
}

G71_MaliFragFPKActiveCy::G71_MaliFragFPKActiveCy()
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

bool G71_MaliFragFPKActiveCy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliFragFPKActiveCy, value);
}

G71_MaliCoreActiveCy::G71_MaliCoreActiveCy()
    : MaliMetricBase(
          "Execution core active",
          "This counter increments every clock cycle when the shader core is "
          "processing at least one warp. Note that this counter does not "
          "provide detailed information about how the functional units are "
          "utilized inside the shader core, but simply gives an indication "
          "that something was running.",
          "cycles") {}

bool G71_MaliCoreActiveCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliCoreActiveCy, value);
}

G71_MaliNonFragUtil::G71_MaliNonFragUtil()
    : MaliMetricBase(
          "Non-fragment utilization",
          "This expression defines the percentage utilization of the shader "
          "core non-fragment path. This counter measures any cycle that a "
          "non-fragment workload is active in the fixed-function front-end or "
          "programmable core.",
          "%") {}

bool G71_MaliNonFragUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragUtil, value);
}

G71_MaliFragUtil::G71_MaliFragUtil()
    : MaliMetricBase(
          "Fragment utilization",
          "This expression defines the percentage utilization of the shader "
          "core fragment path. This counter measures any cycle that a fragment "
          "workload is active in the fixed-function front-end, fixed-function "
          "back-end, or programmable core.",
          "%") {}

bool G71_MaliFragUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragUtil, value);
}

G71_MaliFragFPKBUtil::G71_MaliFragFPKBUtil()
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

bool G71_MaliFragFPKBUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragFPKBUtil, value);
}

G71_MaliCoreUtil::G71_MaliCoreUtil()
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

bool G71_MaliCoreUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliCoreUtil, value);
}

G71_MaliFragRastPrim::G71_MaliFragRastPrim()
    : MaliMetricBase(
          "Rasterized primitives",
          "This counter increments for every primitive entering the "
          "rasterization unit for each tile shaded. This increments per tile, "
          "which means that a single primitive that spans multiple tiles is "
          "counted multiple times. If you want to know the total number of "
          "primitives in the scene refer to the Total input primitives "
          "expression.",
          "") {}

bool G71_MaliFragRastPrim::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragRastPrim, value);
}

G71_MaliFragRastQd::G71_MaliFragRastQd()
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

bool G71_MaliFragRastQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragRastQd, value);
}

G71_MaliFragShadedQd::G71_MaliFragShadedQd()
    : MaliMetricBase(
          "Shaded coarse quads",
          "This expression defines the number of 2x2 fragment quads that are "
          "spawned as executing threads in the shader core.",
          "") {}

bool G71_MaliFragShadedQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragShadedQd, value);
}

G71_MaliFragEZSTestQd::G71_MaliFragEZSTestQd()
    : MaliMetricBase(
          "Early ZS tested quads",
          "This counter increments for every quad undergoing early depth and "
          "stencil testing. For maximum performance, this number must be close "
          "to the total number of input quads. We want as many of the input "
          "quads as possible to be subject to early ZS testing because early "
          "ZS testing is significantly more efficient than late ZS testing, "
          "which only kills threads after they have been shaded.",
          "") {}

bool G71_MaliFragEZSTestQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSTestQd, value);
}

G71_MaliFragEZSKillQd::G71_MaliFragEZSKillQd()
    : MaliMetricBase(
          "Early ZS killed quads",
          "This counter increments for every quad killed by early depth and "
          "stencil testing. Quads killed at this stage are killed before "
          "shading, so a high percentage here is not generally a performance "
          "problem. However, it can indicate an opportunity to use software "
          "culling techniques such as portal culling to avoid sending occluded "
          "geometry to the GPU.",
          "%") {}

bool G71_MaliFragEZSKillQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSKillQd, value);
}

G71_MaliFragEZSUpdateQd::G71_MaliFragEZSUpdateQd()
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

bool G71_MaliFragEZSUpdateQd::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSUpdateQd, value);
}

G71_MaliFragFPKKillQd::G71_MaliFragFPKKillQd()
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

bool G71_MaliFragFPKKillQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragFPKKillQd, value);
}

G71_MaliFragLZSKillQd::G71_MaliFragLZSKillQd()
    : MaliMetricBase("Late ZS killed quads",
                     "This counter increments for every quad killed by late "
                     "depth and stencil testing.",
                     "") {}

bool G71_MaliFragLZSKillQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragLZSKillQd, value);
}

G71_MaliFragLZSTestQd::G71_MaliFragLZSTestQd()
    : MaliMetricBase("Late ZS tested quads",
                     "This counter increments for every quad undergoing "
                     "late depth and stencil testing.",
                     "") {}

bool G71_MaliFragLZSTestQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragLZSTestQd, value);
}

G71_MaliFragEZSKillRate::G71_MaliFragEZSKillRate()
    : MaliMetricBase(
          "Early ZS kill rate",
          "This expression defines the percentage of rasterized quads that are "
          "killed by early depth and stencil testing. Quads killed at this "
          "stage are killed before shading, so a high percentage here is not "
          "generally a performance problem. However, it can indicate an "
          "opportunity to use software culling techniques such as portal "
          "culling to avoid sending occluded geometry to the GPU.",
          "%") {}

bool G71_MaliFragEZSKillRate::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSKillRate, value);
}

G71_MaliFragEZSTestRate::G71_MaliFragEZSTestRate()
    : MaliMetricBase(
          "Early ZS test rate",
          "This expression defines the percentage of rasterized quads that "
          "were subjected to early depth and stencil testing. To achieve the "
          "best early test rates, enable depth testing, and avoid draw calls "
          "with modifiable coverage or draw calls with fragment shader "
          "programs that write to their depth value.",
          "%") {}

bool G71_MaliFragEZSTestRate::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSTestRate, value);
}

G71_MaliFragEZSUpdateRate::G71_MaliFragEZSUpdateRate()
    : MaliMetricBase(
          "Early ZS update rate",
          "This expression defines the percentage of rasterized quads that "
          "update the framebuffer during early depth and stencil testing. To "
          "achieve the best early test rates, enable depth testing, and avoid "
          "draw calls with modifiable coverage or draw calls with fragment "
          "shader programs that write to their depth value.",
          "%") {}

bool G71_MaliFragEZSUpdateRate::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSUpdateRate, value);
}

G71_MaliFragOpaqueQdRate::G71_MaliFragOpaqueQdRate()
    : MaliMetricBase("Occluding quad rate",
                     "This expression defines the percentage of rasterized "
                     "quads that survive early depth and stencil testing "
                     "that are valid hidden surface removal occluders.",
                     "%") {}

bool G71_MaliFragOpaqueQdRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragOpaqueQdRate, value);
}

G71_MaliFragFPKKillRate::G71_MaliFragFPKKillRate()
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

bool G71_MaliFragFPKKillRate::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliFragFPKKillRate, value);
}

G71_MaliFragLZSKillRate::G71_MaliFragLZSKillRate()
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

bool G71_MaliFragLZSKillRate::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliFragLZSKillRate, value);
}

G71_MaliFragLZSTestRate::G71_MaliFragLZSTestRate()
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

bool G71_MaliFragLZSTestRate::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliFragLZSTestRate, value);
}

G71_MaliFragTransparentQd::G71_MaliFragTransparentQd()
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

bool G71_MaliFragTransparentQd::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliFragTransparentQd, value);
}

G71_MaliFragOpaqueQd::G71_MaliFragOpaqueQd()
    : MaliMetricBase(
          "Occluding quads",
          "This counter increments for every quad that is a valid occluder for "
          "hidden surface removal. To be a candidate occluder, a quad must be "
          "guaranteed to be opaque and have fulled resolved at early ZS. Draw "
          "calls that use blending, shader discard, alpha-to-coverage, "
          "programmable depth, or programmable tile buffer access can not be "
          "occluders.",
          "") {}

bool G71_MaliFragOpaqueQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragOpaqueQd, value);
}

G71_MaliFragPartWarpRate::G71_MaliFragPartWarpRate()
    : MaliMetricBase(
          "Partial coverage rate",
          "This expression defines the percentage of warps quads that contain "
          "fragment samples with no coverage. A high percentage can indicate "
          "that the content has a high density of small triangles, which are "
          "expensive to process. To avoid this, use mesh level-of-detail "
          "algorithms to select simpler meshes as objects move further from "
          "the camera.",
          "%") {}

bool G71_MaliFragPartWarpRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragPartWarpRate, value);
}

G71_MaliFragTileKillRate::G71_MaliFragTileKillRate()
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

bool G71_MaliFragTileKillRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragTileKillRate, value);
}

G71_MaliALUUtil::G71_MaliALUUtil()
    : MaliMetricBase(
          "Arithmetic unit utilization",
          "This expression defines the percentage utilization of the "
          "arithmetic unit in the programmable core. The most effective "
          "technique for reducing arithmetic load is reducing the complexity "
          "of your shader programs. Using narrower 8 and 16-bit data types can "
          "also help, as it allows multiple operations to be processed in "
          "parallel.",
          "%") {}

bool G71_MaliALUUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliALUUtil, value);
}

G71_MaliLSUtil::G71_MaliLSUtil()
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

bool G71_MaliLSUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSUtil, value);
}

G71_MaliVarUtil::G71_MaliVarUtil()
    : MaliMetricBase(
          "Varying unit utilization",
          "This expression defines the percentage utilization of the varying "
          "unit. The most effective technique for reducing varying load is "
          "reducing the number of interpolated values read by the fragment "
          "shading. Increasing shader usage of 16-bit input variables also "
          "helps, as they can be interpolated as twice the speed of 32-bit "
          "variables.",
          "%") {}

bool G71_MaliVarUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliVarUtil, value);
}

G71_MaliTexUtil::G71_MaliTexUtil()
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

bool G71_MaliTexUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexUtil, value);
}

G71_MaliNonFragWarp::G71_MaliNonFragWarp()
    : MaliMetricBase(
          "Non-fragment warps",
          "This counter increments for every created non-fragment warp. For "
          "this GPU, a warp contains 4 threads. For compute shaders, to ensure "
          "full utilization of the warp capacity, work groups must be a "
          "multiple of warp size.",
          "") {}

bool G71_MaliNonFragWarp::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragWarp, value);
}

G71_MaliFragWarp::G71_MaliFragWarp()
    : MaliMetricBase(
          "Fragment warps",
          "This counter increments for every created fragment warp. For this "
          "GPU, a warp contains 4 threads. Fragment warps are populated with "
          "fragment quads, where each quad corresponds to a 2x2 fragment "
          "region from a single triangle. Threads in a quad which correspond "
          "to a sample point outside of the triangle still consume shader "
          "resource, which makes small triangles disproportionately "
          "expensive.",
          "") {}

bool G71_MaliFragWarp::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragWarp, value);
}

G71_MaliFragPartWarp::G71_MaliFragPartWarp()
    : MaliMetricBase(
          "Partial fragment warps",
          "This counter increments for every created fragment warp containing "
          "helper threads that do not correspond to a hit sample point. "
          "Partial coverage in a fragment quad occurs if any of its sample "
          "points span the edge of a triangle, or if one or more covered "
          "sample points fail an early ZS test. Partial coverage in a warp "
          "occurs if any quads it contains have partial coverage.",
          "") {}

bool G71_MaliFragPartWarp::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragPartWarp, value);
}

G71_MaliNonFragThread::G71_MaliNonFragThread()
    : MaliMetricBase("Non-fragment threads",
                     "This expression defines the number of non-fragment "
                     "threads started.",
                     "") {}

bool G71_MaliNonFragThread::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragThread, value);
}

G71_MaliFragThread::G71_MaliFragThread()
    : MaliMetricBase(
          "Fragment threads",
          "This expression defines the number of fragment threads started. "
          "This expression is an approximation, based on the assumption that "
          "all warps are fully populated with threads. The Partial fragment "
          "warps counter can indicate how close this approximation is.",
          "") {}

bool G71_MaliFragThread::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragThread, value);
}

G71_MaliEngDivergedInstrRate::G71_MaliEngDivergedInstrRate()
    : MaliMetricBase(
          "Warp divergence rate",
          "This expression defines the percentage of instructions that have "
          "control flow divergence across the warp. Control flow divergence "
          "can reduce performance, because only some lanes of the warp are "
          "active while diverged. Minimize divergence by using warp-uniform "
          "branch decisions for conditional checks and loop limits.",
          "%") {}

bool G71_MaliEngDivergedInstrRate::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliEngDivergedInstrRate, value);
}

G71_MaliALUIssueCy::G71_MaliALUIssueCy()
    : MaliMetricBase("Arithmetic unit issues",
                     "This expression defines the number of cycles that the "
                     "arithmetic unit was busy processing work.",
                     "") {}

bool G71_MaliALUIssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliALUIssueCy, value);
}

G71_MaliEngInstr::G71_MaliEngInstr()
    : MaliMetricBase(
          "Executed instructions",
          "This counter increments for every instruction that the shader core "
          "processes per warp. All instructions are single cycle issue.",
          "") {}

bool G71_MaliEngInstr::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliEngInstr, value);
}

G71_MaliEngDivergedInstr::G71_MaliEngDivergedInstr()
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

bool G71_MaliEngDivergedInstr::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliEngDivergedInstr, value);
}

G71_MaliLSIssueCy::G71_MaliLSIssueCy()
    : MaliMetricBase(
          "Load/store unit issues",
          "This expression defines the total number of load/store cache access "
          "cycles. This counter ignores secondary effects such as cache "
          "misses, so provides the minimum possible cycle usage.",
          "") {}

bool G71_MaliLSIssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSIssueCy, value);
}

G71_MaliLSRdCy::G71_MaliLSRdCy()
    : MaliMetricBase("Reads",
                     "This expression defines the total number of "
                     "load/store read cycles.",
                     "cycles") {}

bool G71_MaliLSRdCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSRdCy, value);
}

G71_MaliLSWrCy::G71_MaliLSWrCy()
    : MaliMetricBase("Writes",
                     "This expression defines the total number of "
                     "load/store write cycles.",
                     "cycles") {}

bool G71_MaliLSWrCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSWrCy, value);
}

G71_MaliLSAtomic::G71_MaliLSAtomic()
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

bool G71_MaliLSAtomic::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSAtomic, value);
}

G71_MaliVarIssueCy::G71_MaliVarIssueCy()
    : MaliMetricBase(
          "Varying unit issues",
          "This expression defines the total number of cycles when the varying "
          "interpolator is issuing operations.",
          "cycles") {}

bool G71_MaliVarIssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliVarIssueCy, value);
}

G71_MaliVar16IssueCy::G71_MaliVar16IssueCy()
    : MaliMetricBase("16-bit interpolation issues",
                     "This counter increments for every 16-bit "
                     "interpolation cycle processed by the varying unit.",
                     "cycles") {}

bool G71_MaliVar16IssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliVar16IssueCy, value);
}

G71_MaliVar32IssueCy::G71_MaliVar32IssueCy()
    : MaliMetricBase(
          "32-bit interpolation issues",
          "This counter increments for every 32-bit interpolation cycle "
          "processed by the varying unit. 32-bit interpolation is half the "
          "performance of 16-bit interpolation, so if content is varying bound "
          "consider reducing precision of varying inputs to fragment "
          "shaders.",
          "cycles") {}

bool G71_MaliVar32IssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliVar32IssueCy, value);
}

G71_MaliTexSample::G71_MaliTexSample()
    : MaliMetricBase(
          "Texture samples",
          "This expression defines the number of texture samples made.", "") {}

bool G71_MaliTexSample::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexSample, value);
}

G71_MaliTex3DInstr::G71_MaliTex3DInstr()
    : MaliMetricBase(
          "3D texture requests",
          "This counter increments for every texture operation acting on a 3D "
          "texture. 3D filtering is half the performance of 2D filtering.",
          "instr") {}

bool G71_MaliTex3DInstr::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTex3DInstr, value);
}

G71_MaliTexCompressInstr::G71_MaliTexCompressInstr()
    : MaliMetricBase(
          "Compressed texture requests",
          "This counter increments for every texture operation acting on a "
          "compressed texture. Lossy texture compression, such as ASTC and "
          "ETC, provides a significant reduction in texture size and "
          "bandwidth, improving performance and reducing memory power "
          "consumption. Note that this counter excludes textures compressed "
          "using AFBC lossless framebuffer compression.",
          "instr") {}

bool G71_MaliTexCompressInstr::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliTexCompressInstr, value);
}

G71_MaliTexMipInstr::G71_MaliTexMipInstr()
    : MaliMetricBase(
          "Mipmapped texture requests",
          "This counter increments for every texture operation that acts on a "
          "mipmapped texture. Mipmapping improves texturing quality for 3D "
          "scenes by providing some pre-filtering for minified texture "
          "samples. It also improves performance because it reduces pressure "
          "on texture caches. Aim to use mipmapping for all texturing "
          "operations in a 3D scene that read from static input textures.",
          "instr") {}

bool G71_MaliTexMipInstr::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexMipInstr, value);
}

G71_MaliTexTriInstr::G71_MaliTexTriInstr()
    : MaliMetricBase(
          "Trilinear filtered requests",
          "This counter increments for every texture operation that uses a "
          "trilinear texture filter. Trilinear filtering is half the "
          "performance of bilinear filtering.",
          "instr") {}

bool G71_MaliTexTriInstr::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexTriInstr, value);
}

G71_MaliTexIssueCy::G71_MaliTexIssueCy()
    : MaliMetricBase("Texture unit issues",
                     "This expression measures the number of cycles the "
                     "texture unit was busy processing work.",
                     "cycles") {}

bool G71_MaliTexIssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexIssueCy, value);
}

G71_MaliTexFiltIssueCy::G71_MaliTexFiltIssueCy()
    : MaliMetricBase(
          "Filtering active",
          "This counter increments for every texture filtering issue cycle. "
          "This GPU can do 1x 2D bilinear texture samples per clock. More "
          "complex filtering operations are composed of multiple 2D bilinear "
          "samples, and take proportionally more filtering time to complete. "
          "The costs per sample are: Anisotropic filtering makes multiple "
          "filtered subsamples which are combined to make the final output "
          "sample color. For a filter with MAX_ANISOTROPY of N, up to N times "
          "the cycles of the base filter are required.",
          "cycles") {}

bool G71_MaliTexFiltIssueCy::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliTexFiltIssueCy, value);
}

G71_MaliTex3DInstrRate::G71_MaliTex3DInstrRate()
    : MaliMetricBase("3D sample rate",
                     "This expression defines the percentage of texture "
                     "operations accessing 3D textures.",
                     "%") {}

bool G71_MaliTex3DInstrRate::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliTex3DInstrRate, value);
}

G71_MaliTexCompressInstrRate::G71_MaliTexCompressInstrRate()
    : MaliMetricBase(
          "Compressed sample rate",
          "This expression defines the percentage of texture operations "
          "accessing compressed textures. Note that compressed textures in "
          "this instance means API-level compression, such as ETC and ASTC. "
          "The AFBC lossless framebuffer compression is not included.",
          "%") {}

bool G71_MaliTexCompressInstrRate::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliTexCompressInstrRate, value);
}

G71_MaliTexMipInstrRate::G71_MaliTexMipInstrRate()
    : MaliMetricBase(
          "Mipmapped sample rate",
          "This expression defines the percentage of texture operations "
          "accessing mipmapped textures. Mipmapping significantly improves "
          "image quality and memory bandwidth in 3D scenes with variable "
          "object view distance. Aim to enable mipmapping for all "
          "offline-authored texture assets in 3D content.",
          "%") {}

bool G71_MaliTexMipInstrRate::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliTexMipInstrRate, value);
}

G71_MaliTexTriInstrRate::G71_MaliTexTriInstrRate()
    : MaliMetricBase(
          "Trilinear sample rate",
          "This expression defines the percentage of texture operations using "
          "trilinear filtering. Trilinear samples are twice the cost of simple "
          "bilinear samples.",
          "%") {}

bool G71_MaliTexTriInstrRate::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliTexTriInstrRate, value);
}

G71_MaliTexCPI::G71_MaliTexCPI()
    : MaliMetricBase(
          "Texture CPI",
          "This expression defines the average number of texture filtering "
          "cycles per instruction. For texture-limited content that has a CPI "
          "higher than the optimal throughout of this core (1 samples per "
          "cycle), consider using simpler texture filters. See Texture unit "
          "issue cycles for details of the expected performance for different "
          "types of operation.",
          "") {}

bool G71_MaliTexCPI::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexCPI, value);
}

G71_MaliSCBusFFEL2RdBy::G71_MaliSCBusFFEL2RdBy()
    : MaliMetricBase(
          "Fragment front-end bytes",
          "This expression defines the total number of bytes read from the L2 "
          "memory system by the fragment front-end.",
          "bytes") {}

bool G71_MaliSCBusFFEL2RdBy::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusFFEL2RdBy, value);
}

G71_MaliSCBusLSL2RdBy::G71_MaliSCBusLSL2RdBy()
    : MaliMetricBase(
          "Load/store unit bytes",
          "This expression defines the total number of bytes read from the L2 "
          "memory system by the load/store unit.",
          "bytes") {}

bool G71_MaliSCBusLSL2RdBy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSL2RdBy, value);
}

G71_MaliSCBusTexL2RdBy::G71_MaliSCBusTexL2RdBy()
    : MaliMetricBase("Texture unit bytes",
                     "This expression defines the total number of bytes "
                     "read from the L2 memory system by the texture unit.",
                     "bytes") {}

bool G71_MaliSCBusTexL2RdBy::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTexL2RdBy, value);
}

G71_MaliSCBusFFEExtRdBy::G71_MaliSCBusFFEExtRdBy()
    : MaliMetricBase(
          "Fragment front-end bytes",
          "This expression defines the total number of bytes read from the "
          "external memory system by the fragment front-end.",
          "bytes") {}

bool G71_MaliSCBusFFEExtRdBy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusFFEExtRdBy, value);
}

G71_MaliSCBusLSExtRdBy::G71_MaliSCBusLSExtRdBy()
    : MaliMetricBase(
          "Load/store unit bytes",
          "This expression defines the total number of bytes read from the "
          "external memory system by the load/store unit.",
          "bytes") {}

bool G71_MaliSCBusLSExtRdBy::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSExtRdBy, value);
}

G71_MaliSCBusTexExtRdBy::G71_MaliSCBusTexExtRdBy()
    : MaliMetricBase(
          "Texture unit bytes",
          "This expression defines the total number of bytes read from the "
          "external memory system by the texture unit.",
          "bytes") {}

bool G71_MaliSCBusTexExtRdBy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTexExtRdBy, value);
}

G71_MaliSCBusLSWrBy::G71_MaliSCBusLSWrBy()
    : MaliMetricBase(
          "Load/store unit bytes",
          "This expression defines the total number of bytes written to the L2 "
          "memory system by the load/store unit.",
          "bytes") {}

bool G71_MaliSCBusLSWrBy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSWrBy, value);
}

G71_MaliSCBusTileWrBy::G71_MaliSCBusTileWrBy()
    : MaliMetricBase(
          "Tile unit bytes",
          "This expression defines the total number of bytes written to the L2 "
          "memory system by the tile write-back unit.",
          "bytes") {}

bool G71_MaliSCBusTileWrBy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTileWrBy, value);
}

G71_MaliSCBusOtherWrBy::G71_MaliSCBusOtherWrBy()
    : MaliMetricBase(
          "Other unit bytes",
          "This expression defines the number of write beats sent by any unit "
          "that is not identified as a specific data source.",
          "bytes") {}

bool G71_MaliSCBusOtherWrBy::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusOtherWrBy, value);
}

G71_MaliSCBusLSL2RdByPerRd::G71_MaliSCBusLSL2RdByPerRd()
    : MaliMetricBase(
          "L2 read bytes/cy",
          "This expression defines the average number of bytes read from the "
          "L2 memory system by the load/store unit per read cycle. This metric "
          "gives some idea how effectively data is being cached in the L1 "
          "load/store cache. If more bytes are being requested per access than "
          "you would expect for the data layout you are using, review your "
          "data layout and access patterns.",
          "") {}

bool G71_MaliSCBusLSL2RdByPerRd::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSL2RdByPerRd, value);
}

G71_MaliSCBusLSWrByPerWr::G71_MaliSCBusLSWrByPerWr()
    : MaliMetricBase(
          "L2 write bytes/cy",
          "This expression defines the average number of bytes written to the "
          "L2 memory system by the load/store unit per write cycle. If more "
          "bytes are being written per access than you would expect for the "
          "data layout you are using, review your data layout and access "
          "patterns to improve cache locality.",
          "") {}

bool G71_MaliSCBusLSWrByPerWr::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSWrByPerWr, value);
}

G71_MaliSCBusLSExtRdByPerRd::G71_MaliSCBusLSExtRdByPerRd()
    : MaliMetricBase(
          "External read bytes/cy",
          "This expression defines the average number of bytes read from the "
          "external memory system by the load/store unit per read cycle. This "
          "metric indicates how effectively data is being cached in the L2 "
          "cache. If more bytes are being requested per access than you would "
          "expect for the data layout you are using, review your data layout "
          "and access patterns.",
          "") {}

bool G71_MaliSCBusLSExtRdByPerRd::get_computed_value(double &value,
                                                     double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSExtRdByPerRd, value);
}

G71_MaliSCBusTexL2RdByPerRd::G71_MaliSCBusTexL2RdByPerRd()
    : MaliMetricBase(
          "L2 read bytes/cy",
          "This expression defines the average number of bytes read from the "
          "L2 memory system by the texture unit per filtering cycle. This "
          "metric indicates how effectively textures are being cached in the "
          "L1 texture cache. If more bytes are being requested per access than "
          "you would expect for the format you are using, review your texture "
          "settings. Arm recommends:",
          "") {}

bool G71_MaliSCBusTexL2RdByPerRd::get_computed_value(double &value,
                                                     double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTexL2RdByPerRd, value);
}

G71_MaliSCBusTexExtRdByPerRd::G71_MaliSCBusTexExtRdByPerRd()
    : MaliMetricBase(
          "External read bytes/cy",
          "This expression defines the average number of bytes read from the "
          "external memory system by the texture unit per filtering cycle. "
          "This metric indicates how effectively textures are being cached in "
          "the L2 cache. If more bytes are being requested per access than you "
          "would expect for the format you are using, review your texture "
          "settings. Arm recommends:",
          "") {}

bool G71_MaliSCBusTexExtRdByPerRd::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTexExtRdByPerRd, value);
}

G71_MaliSCBusTileWrBPerPx::G71_MaliSCBusTileWrBPerPx()
    : MaliMetricBase(
          "External write bytes/px",
          "This expression defines the average number of bytes written to the "
          "L2 memory system by the tile unit per output pixel. If more bytes "
          "are being written per pixel than expected, Arm recommends:",
          "") {}

bool G71_MaliSCBusTileWrBPerPx::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTileWrBPerPx, value);
}

G71_MaliGeomPosShadTask::G71_MaliGeomPosShadTask()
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

bool G71_MaliGeomPosShadTask::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliGeomPosShadTask, value);
}

G71_MaliGeomVarShadTask::G71_MaliGeomVarShadTask()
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

bool G71_MaliGeomVarShadTask::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliGeomVarShadTask, value);
}

G71_MaliTilerPosCacheHitRate::G71_MaliTilerPosCacheHitRate()
    : MaliMetricBase(
          "Position read hit rate",
          "This expression defines the percentage hit rate of the tiler "
          "position cache used for the index-driven vertex shading pipeline.",
          "%") {}

bool G71_MaliTilerPosCacheHitRate::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliTilerPosCacheHitRate, value);
}

G71_MaliTilerVarCacheHitRate::G71_MaliTilerVarCacheHitRate()
    : MaliMetricBase(
          "Varying read hit rate",
          "This expression defines the percentage hit rate of the tiler "
          "varying cache used for the index-driven vertex shading pipeline.",
          "%") {}

bool G71_MaliTilerVarCacheHitRate::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliTilerVarCacheHitRate, value);
}

G71_MaliL2CacheRdLookup::G71_MaliL2CacheRdLookup()
    : MaliMetricBase(
          "Read lookups",
          "This counter increments for every L2 cache read lookup made.", "") {}

bool G71_MaliL2CacheRdLookup::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliL2CacheRdLookup, value);
}

G71_MaliL2CacheWrLookup::G71_MaliL2CacheWrLookup()
    : MaliMetricBase(
          "Write lookups",
          "This counter increments for every L2 cache write lookup made.", "") {
}

bool G71_MaliL2CacheWrLookup::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliL2CacheWrLookup, value);
}

G71_MaliL2CacheRdMissRate::G71_MaliL2CacheRdMissRate()
    : MaliMetricBase("Read miss rate",
                     "This expression defines the percentage of internal L2 "
                     "cache reads that result in an external read.",
                     "%") {}

bool G71_MaliL2CacheRdMissRate::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliL2CacheRdMissRate, value);
}

G71_MaliL2CacheWrMissRate::G71_MaliL2CacheWrMissRate()
    : MaliMetricBase("Write miss rate",
                     "This expression defines the percentage of internal L2 "
                     "cache writes that result in an external write.",
                     "%") {}

bool G71_MaliL2CacheWrMissRate::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliL2CacheWrMissRate, value);
}

G71Metrics::G71Metrics() {
  {
    MaliMetricsLabel metric_group("GPU Cycles", "GPU Cycles");
    metric_group.add_metric(std::make_unique<G71_MaliGPUActiveCy>());
    metric_group.add_metric(std::make_unique<G71_MaliNonFragQueueActiveCy>());
    metric_group.add_metric(std::make_unique<G71_MaliFragQueueActiveCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("GPU Utilization", "GPU Utilization");
    metric_group.add_metric(std::make_unique<G71_MaliNonFragQueueUtil>());
    metric_group.add_metric(std::make_unique<G71_MaliFragQueueUtil>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("External Bus Bytes", "External Bus Bytes");
    metric_group.add_metric(std::make_unique<G71_MaliExtBusRdBy>());
    metric_group.add_metric(std::make_unique<G71_MaliExtBusWrBy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("External Bus Bandwidth",
                                  "External Bus Bandwidth");
    metric_group.add_metric(std::make_unique<G71_MaliExtBusRdBPS>());
    metric_group.add_metric(std::make_unique<G71_MaliExtBusWrBPS>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("External Bus Stall Rate",
                                  "External Bus Stall Rate");
    metric_group.add_metric(std::make_unique<G71_MaliExtBusRdStallRate>());
    metric_group.add_metric(std::make_unique<G71_MaliExtBusWrStallRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("External Bus Read Latency",
                                  "External Bus Read Latency");
    metric_group.add_metric(std::make_unique<G71_MaliExtBusRdLat0>());
    metric_group.add_metric(std::make_unique<G71_MaliExtBusRdLat128>());
    metric_group.add_metric(std::make_unique<G71_MaliExtBusRdLat192>());
    metric_group.add_metric(std::make_unique<G71_MaliExtBusRdLat256>());
    metric_group.add_metric(std::make_unique<G71_MaliExtBusRdLat320>());
    metric_group.add_metric(std::make_unique<G71_MaliExtBusRdLat384>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Input Primitives", "Input Primitives");
    metric_group.add_metric(std::make_unique<G71_MaliGeomTotalPrim>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Primitive Culling", "Primitive Culling");
    metric_group.add_metric(std::make_unique<G71_MaliGeomVisiblePrim>());
    metric_group.add_metric(std::make_unique<G71_MaliGeomTotalCullPrim>());
    metric_group.add_metric(
        std::make_unique<G71_MaliGeomFaceXYPlaneCullPrim>());
    metric_group.add_metric(std::make_unique<G71_MaliGeomZPlaneCullPrim>());
    metric_group.add_metric(std::make_unique<G71_MaliGeomSampleCullPrim>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Primitive Culling Rate",
                                  "Primitive Culling Rate");
    metric_group.add_metric(std::make_unique<G71_MaliGeomVisibleRate>());
    metric_group.add_metric(
        std::make_unique<G71_MaliGeomFaceXYPlaneCullRate>());
    metric_group.add_metric(std::make_unique<G71_MaliGeomZPlaneCullRate>());
    metric_group.add_metric(std::make_unique<G71_MaliGeomSampleCullRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Geometry Threads", "Geometry Threads");
    metric_group.add_metric(std::make_unique<G71_MaliGeomPosShadThread>());
    metric_group.add_metric(std::make_unique<G71_MaliGeomVarShadThread>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Geometry Efficiency", "Geometry Efficiency");
    metric_group.add_metric(
        std::make_unique<G71_MaliGeomPosShadThreadPerPrim>());
    metric_group.add_metric(
        std::make_unique<G71_MaliGeomVarShadThreadPerPrim>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Output pixels", "Output pixels");
    metric_group.add_metric(std::make_unique<G71_MaliGPUPix>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Overdraw", "Overdraw");
    metric_group.add_metric(std::make_unique<G71_MaliFragOverdraw>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Average Workload Cost",
                                  "Average Workload Cost");
    metric_group.add_metric(std::make_unique<G71_MaliGPUCyPerPix>());
    metric_group.add_metric(std::make_unique<G71_MaliNonFragThroughputCy>());
    metric_group.add_metric(std::make_unique<G71_MaliFragThroughputCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core Cycles", "Shader Core Cycles");
    metric_group.add_metric(std::make_unique<G71_MaliNonFragActiveCy>());
    metric_group.add_metric(std::make_unique<G71_MaliFragActiveCy>());
    metric_group.add_metric(std::make_unique<G71_MaliFragFPKActiveCy>());
    metric_group.add_metric(std::make_unique<G71_MaliCoreActiveCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core Utilization",
                                  "Shader Core Utilization");
    metric_group.add_metric(std::make_unique<G71_MaliNonFragUtil>());
    metric_group.add_metric(std::make_unique<G71_MaliFragUtil>());
    metric_group.add_metric(std::make_unique<G71_MaliFragFPKBUtil>());
    metric_group.add_metric(std::make_unique<G71_MaliCoreUtil>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment Primitives", "Fragment Primitives");
    metric_group.add_metric(std::make_unique<G71_MaliFragRastPrim>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment Quads", "Fragment Quads");
    metric_group.add_metric(std::make_unique<G71_MaliFragRastQd>());
    metric_group.add_metric(std::make_unique<G71_MaliFragShadedQd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment ZS Quads", "Fragment ZS Quads");
    metric_group.add_metric(std::make_unique<G71_MaliFragEZSTestQd>());
    metric_group.add_metric(std::make_unique<G71_MaliFragEZSKillQd>());
    metric_group.add_metric(std::make_unique<G71_MaliFragEZSUpdateQd>());
    metric_group.add_metric(std::make_unique<G71_MaliFragFPKKillQd>());
    metric_group.add_metric(std::make_unique<G71_MaliFragLZSKillQd>());
    metric_group.add_metric(std::make_unique<G71_MaliFragLZSTestQd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("ZS Unit Test Rate", "ZS Unit Test Rate");
    metric_group.add_metric(std::make_unique<G71_MaliFragEZSKillRate>());
    metric_group.add_metric(std::make_unique<G71_MaliFragEZSTestRate>());
    metric_group.add_metric(std::make_unique<G71_MaliFragEZSUpdateRate>());
    metric_group.add_metric(std::make_unique<G71_MaliFragOpaqueQdRate>());
    metric_group.add_metric(std::make_unique<G71_MaliFragFPKKillRate>());
    metric_group.add_metric(std::make_unique<G71_MaliFragLZSKillRate>());
    metric_group.add_metric(std::make_unique<G71_MaliFragLZSTestRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment FPK HSR Quads",
                                  "Fragment FPK HSR Quads");
    metric_group.add_metric(std::make_unique<G71_MaliFragTransparentQd>());
    metric_group.add_metric(std::make_unique<G71_MaliFragOpaqueQd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment Workload Properties",
                                  "Fragment Workload Properties");
    metric_group.add_metric(std::make_unique<G71_MaliFragPartWarpRate>());
    metric_group.add_metric(std::make_unique<G71_MaliFragTileKillRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core Unit Utilization",
                                  "Shader Core Unit Utilization");
    metric_group.add_metric(std::make_unique<G71_MaliALUUtil>());
    metric_group.add_metric(std::make_unique<G71_MaliLSUtil>());
    metric_group.add_metric(std::make_unique<G71_MaliVarUtil>());
    metric_group.add_metric(std::make_unique<G71_MaliTexUtil>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Warps", "Shader Warps");
    metric_group.add_metric(std::make_unique<G71_MaliNonFragWarp>());
    metric_group.add_metric(std::make_unique<G71_MaliFragWarp>());
    metric_group.add_metric(std::make_unique<G71_MaliFragPartWarp>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Threads", "Shader Threads");
    metric_group.add_metric(std::make_unique<G71_MaliNonFragThread>());
    metric_group.add_metric(std::make_unique<G71_MaliFragThread>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Workload Properties",
                                  "Shader Workload Properties");
    metric_group.add_metric(std::make_unique<G71_MaliEngDivergedInstrRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("ALU Cycles", "ALU Cycles");
    metric_group.add_metric(std::make_unique<G71_MaliALUIssueCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("ALU Instructions", "ALU Instructions");
    metric_group.add_metric(std::make_unique<G71_MaliEngInstr>());
    metric_group.add_metric(std::make_unique<G71_MaliEngDivergedInstr>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Load/Store Unit Cycles",
                                  "Load/Store Unit Cycles");
    metric_group.add_metric(std::make_unique<G71_MaliLSIssueCy>());
    metric_group.add_metric(std::make_unique<G71_MaliLSRdCy>());
    metric_group.add_metric(std::make_unique<G71_MaliLSWrCy>());
    metric_group.add_metric(std::make_unique<G71_MaliLSAtomic>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Varying Unit Cycles", "Varying Unit Cycles");
    metric_group.add_metric(std::make_unique<G71_MaliVarIssueCy>());
    metric_group.add_metric(std::make_unique<G71_MaliVar16IssueCy>());
    metric_group.add_metric(std::make_unique<G71_MaliVar32IssueCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Requests",
                                  "Texture Unit Requests");
    metric_group.add_metric(std::make_unique<G71_MaliTexSample>());
    metric_group.add_metric(std::make_unique<G71_MaliTex3DInstr>());
    metric_group.add_metric(std::make_unique<G71_MaliTexCompressInstr>());
    metric_group.add_metric(std::make_unique<G71_MaliTexMipInstr>());
    metric_group.add_metric(std::make_unique<G71_MaliTexTriInstr>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Cycles", "Texture Unit Cycles");
    metric_group.add_metric(std::make_unique<G71_MaliTexIssueCy>());
    metric_group.add_metric(std::make_unique<G71_MaliTexFiltIssueCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Usage Rate",
                                  "Texture Unit Usage Rate");
    metric_group.add_metric(std::make_unique<G71_MaliTex3DInstrRate>());
    metric_group.add_metric(std::make_unique<G71_MaliTexCompressInstrRate>());
    metric_group.add_metric(std::make_unique<G71_MaliTexMipInstrRate>());
    metric_group.add_metric(std::make_unique<G71_MaliTexTriInstrRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit CPI", "Texture Unit CPI");
    metric_group.add_metric(std::make_unique<G71_MaliTexCPI>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core L2 Read Bytes",
                                  "Shader Core L2 Read Bytes");
    metric_group.add_metric(std::make_unique<G71_MaliSCBusFFEL2RdBy>());
    metric_group.add_metric(std::make_unique<G71_MaliSCBusLSL2RdBy>());
    metric_group.add_metric(std::make_unique<G71_MaliSCBusTexL2RdBy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core External Read Bytes",
                                  "Shader Core External Read Bytes");
    metric_group.add_metric(std::make_unique<G71_MaliSCBusFFEExtRdBy>());
    metric_group.add_metric(std::make_unique<G71_MaliSCBusLSExtRdBy>());
    metric_group.add_metric(std::make_unique<G71_MaliSCBusTexExtRdBy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core L2 Write Bytes",
                                  "Shader Core L2 Write Bytes");
    metric_group.add_metric(std::make_unique<G71_MaliSCBusLSWrBy>());
    metric_group.add_metric(std::make_unique<G71_MaliSCBusTileWrBy>());
    metric_group.add_metric(std::make_unique<G71_MaliSCBusOtherWrBy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Load/Store Unit Bytes/Cycle",
                                  "Load/Store Unit Bytes/Cycle");
    metric_group.add_metric(std::make_unique<G71_MaliSCBusLSL2RdByPerRd>());
    metric_group.add_metric(std::make_unique<G71_MaliSCBusLSWrByPerWr>());
    metric_group.add_metric(std::make_unique<G71_MaliSCBusLSExtRdByPerRd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Bytes/Cycle",
                                  "Texture Unit Bytes/Cycle");
    metric_group.add_metric(std::make_unique<G71_MaliSCBusTexL2RdByPerRd>());
    metric_group.add_metric(std::make_unique<G71_MaliSCBusTexExtRdByPerRd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Tile Unit Bytes/Pixel",
                                  "Tile Unit Bytes/Pixel");
    metric_group.add_metric(std::make_unique<G71_MaliSCBusTileWrBPerPx>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Tiler Shading Requests",
                                  "Tiler Shading Requests");
    metric_group.add_metric(std::make_unique<G71_MaliGeomPosShadTask>());
    metric_group.add_metric(std::make_unique<G71_MaliGeomVarShadTask>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Vertex Cache Hit Rate",
                                  "Vertex Cache Hit Rate");
    metric_group.add_metric(std::make_unique<G71_MaliTilerPosCacheHitRate>());
    metric_group.add_metric(std::make_unique<G71_MaliTilerVarCacheHitRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("L2 Cache Lookups", "L2 Cache Lookups");
    metric_group.add_metric(std::make_unique<G71_MaliL2CacheRdLookup>());
    metric_group.add_metric(std::make_unique<G71_MaliL2CacheWrLookup>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("L2 Cache Miss Rate", "L2 Cache Miss Rate");
    metric_group.add_metric(std::make_unique<G71_MaliL2CacheRdMissRate>());
    metric_group.add_metric(std::make_unique<G71_MaliL2CacheWrMissRate>());
    labels_.push_back(std::move(metric_group));
  }
}
