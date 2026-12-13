#include "mali_g715_metrics.h"

#include <utility>

G715_MaliGPUActiveCy::G715_MaliGPUActiveCy()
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

bool G715_MaliGPUActiveCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliGPUActiveCy, value);
}

G715_MaliGPUAnyQueueActiveCy::G715_MaliGPUAnyQueueActiveCy()
    : MaliMetricBase(
          "Any queue active",
          "This counter increments every clock cycle when any GPU command "
          "queue is active with work for the tiler or shader cores.",
          "cycles") {}

bool G715_MaliGPUAnyQueueActiveCy::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliGPUAnyQueueActiveCy, value);
}

G715_MaliCompQueueActiveCy::G715_MaliCompQueueActiveCy()
    : MaliMetricBase(
          "Compute queue active",
          "This expression increments every clock cycle when the command "
          "stream compute queue has at least one task issued for processing.",
          "cycles") {}

bool G715_MaliCompQueueActiveCy::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliCompQueueActiveCy, value);
}

G715_MaliVertQueueActiveCy::G715_MaliVertQueueActiveCy()
    : MaliMetricBase(
          "Vertex queue active",
          "This expression increments every clock cycle when the command "
          "stream vertex queue has at least one task issued for processing.",
          "cycles") {}

bool G715_MaliVertQueueActiveCy::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliVertQueueActiveCy, value);
}

G715_MaliFragQueueActiveCy::G715_MaliFragQueueActiveCy()
    : MaliMetricBase("Fragment queue active",
                     "This expression increments every clock cycle when "
                     "the command stream fragment queue has at least one "
                     "task issued for processing.",
                     "cycles") {}

bool G715_MaliFragQueueActiveCy::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliFragQueueActiveCy, value);
}

G715_MaliCompQueueUtil::G715_MaliCompQueueUtil()
    : MaliMetricBase(
          "Compute queue utilization",
          "This expression defines the compute queue utilization compared "
          "against the GPU active cycles. For GPU bound content, it is "
          "expected that the GPU queues process work in parallel. The dominant "
          "queue must be close to 100% utilized to get the best performance. "
          "If no queue is dominant, but the GPU is fully utilized, then a "
          "serialization or dependency problem might be preventing queue "
          "overlap.",
          "%") {}

bool G715_MaliCompQueueUtil::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliCompQueueUtil, value);
}

G715_MaliVertQueueUtil::G715_MaliVertQueueUtil()
    : MaliMetricBase(
          "Vertex queue utilization",
          "This expression defines the vertex queue utilization compared "
          "against the GPU active cycles. For GPU bound content, it is "
          "expected that the GPU queues process work in parallel. The dominant "
          "queue must be close to 100% utilized to get the best performance. "
          "If no queue is dominant, but the GPU is fully utilized, then a "
          "serialization or dependency problem might be preventing queue "
          "overlap.",
          "%") {}

bool G715_MaliVertQueueUtil::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliVertQueueUtil, value);
}

G715_MaliFragQueueUtil::G715_MaliFragQueueUtil()
    : MaliMetricBase(
          "Fragment queue utilization",
          "This expression defines the fragment queue utilization compared "
          "against the GPU active cycles. For GPU bound content, it is "
          "expected that the GPU queues process work in parallel. The dominant "
          "queue must be close to 100% utilized to get the best performance. "
          "If no queue is dominant, but the GPU is fully utilized, then a "
          "serialization or dependency problem might be preventing scheduling "
          "overlap.",
          "%") {}

bool G715_MaliFragQueueUtil::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliFragQueueUtil, value);
}

G715_MaliExtBusRdBy::G715_MaliExtBusRdBy()
    : MaliMetricBase("Read bytes",
                     "This expression defines the total "
                     "output read bandwidth for the GPU.",
                     "bytes") {}

bool G715_MaliExtBusRdBy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdBy, value);
}

G715_MaliExtBusWrBy::G715_MaliExtBusWrBy()
    : MaliMetricBase("Write bytes",
                     "This expression defines the total "
                     "output write bandwidth for the GPU.",
                     "bytes") {}

bool G715_MaliExtBusWrBy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusWrBy, value);
}

G715_MaliExtBusRdBPS::G715_MaliExtBusRdBPS()
    : MaliMetricBase(
          "Read bandwidth",
          "This expression defines the total output read bandwidth for the "
          "GPU, measured in bytes per second.",
          "bytes/s") {}

bool G715_MaliExtBusRdBPS::get_computed_value(double &value, double timespan) {
  double read_bytes = 0.0;
  if (!read_counter(MaliExtBusRdBy, read_bytes)) {
    return false;
  }
  value = read_bytes / timespan;
  return true;
}

G715_MaliExtBusWrBPS::G715_MaliExtBusWrBPS()
    : MaliMetricBase(
          "Write bandwidth",
          "This expression defines the total output write bandwidth for the "
          "GPU, measured in bytes per second.",
          "bytes/s") {}

bool G715_MaliExtBusWrBPS::get_computed_value(double &value, double timespan) {
  double write_bytes = 0.0;
  if (!read_counter(MaliExtBusWrBy, write_bytes)) {
    return false;
  }
  value = write_bytes / timespan;
  return true;
}

G715_MaliExtBusRdStallRate::G715_MaliExtBusRdStallRate()
    : MaliMetricBase("Read stall rate",
                     "This expression defines the percentage of GPU cycles "
                     "with a memory stall on an external read transaction. "
                     "Stall rates can be reduced by reducing the size of "
                     "data resources, such as buffers or textures.",
                     "%") {}

bool G715_MaliExtBusRdStallRate::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdStallRate, value);
}

G715_MaliExtBusWrStallRate::G715_MaliExtBusWrStallRate()
    : MaliMetricBase(
          "Write stall rate",
          "This expression defines the percentage of GPU cycles with a memory "
          "stall on an external write transaction. Stall rates can be reduced "
          "by reducing geometry complexity, or the size of framebuffers in "
          "memory.",
          "%") {}

bool G715_MaliExtBusWrStallRate::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusWrStallRate, value);
}

G715_MaliExtBusRdLat0::G715_MaliExtBusRdLat0()
    : MaliMetricBase(
          "0-127 cycles",
          "This counter increments for every data beat that is returned "
          "between 0 and 127 cycles after the read transaction started. This "
          "latency is considered a fast access response speed.",
          "cycles") {}

bool G715_MaliExtBusRdLat0::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat0, value);
}

G715_MaliExtBusRdLat128::G715_MaliExtBusRdLat128()
    : MaliMetricBase(
          "128-191 cycles",
          "This counter increments for every data beat that is returned "
          "between 128 and 191 cycles after the read transaction started. This "
          "latency is considered a normal access response speed.",
          "cycles") {}

bool G715_MaliExtBusRdLat128::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat128, value);
}

G715_MaliExtBusRdLat192::G715_MaliExtBusRdLat192()
    : MaliMetricBase(
          "192-255 cycles",
          "This counter increments for every data beat that is returned "
          "between 192 and 255 cycles after the read transaction started. This "
          "latency is considered a normal access response speed.",
          "cycles") {}

bool G715_MaliExtBusRdLat192::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat192, value);
}

G715_MaliExtBusRdLat256::G715_MaliExtBusRdLat256()
    : MaliMetricBase(
          "256-319 cycles",
          "This counter increments for every data beat that is returned "
          "between 256 and 319 cycles after the read transaction started. This "
          "latency is considered a slow access response speed.",
          "cycles") {}

bool G715_MaliExtBusRdLat256::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat256, value);
}

G715_MaliExtBusRdLat320::G715_MaliExtBusRdLat320()
    : MaliMetricBase(
          "320-383 cycles",
          "This counter increments for every data beat that is returned "
          "between 320 and 383 cycles after the read transaction started. This "
          "latency is considered a slow access response speed.",
          "cycles") {}

bool G715_MaliExtBusRdLat320::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat320, value);
}

G715_MaliExtBusRdLat384::G715_MaliExtBusRdLat384()
    : MaliMetricBase(
          "384+ cycles",
          "This expression increments for every read beat that is returned at "
          "least 384 cycles after the transaction started. This latency is "
          "considered a very slow access response speed.",
          "cycles") {}

bool G715_MaliExtBusRdLat384::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat384, value);
}

G715_MaliGeomTotalPrim::G715_MaliGeomTotalPrim()
    : MaliMetricBase(
          "Input primitives",
          "This expression defines the total number of input primitives to the "
          "rendering process. High complexity geometry is one of the most "
          "expensive inputs to the GPU, because vertices are much larger than "
          "compressed texels. Optimize your geometry to minimize mesh "
          "complexity, using dynamic level-of-detail and normal maps to reduce "
          "the number of primitives required.",
          "") {}

bool G715_MaliGeomTotalPrim::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliGeomTotalPrim, value);
}

G715_MaliGeomVisiblePrim::G715_MaliGeomVisiblePrim()
    : MaliMetricBase(
          "Visible primitives",
          "This counter increments for every visible primitive that survives "
          "all culling stages. All fragments of the primitive might be "
          "occluded by other primitives closer to the camera, and so produce "
          "no visible output.",
          "") {}

bool G715_MaliGeomVisiblePrim::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliGeomVisiblePrim, value);
}

G715_MaliGeomTotalCullPrim::G715_MaliGeomTotalCullPrim()
    : MaliMetricBase(
          "Culled primitives",
          "This expression defines the number of primitives that were culled "
          "during the rendering process, for any reason. For efficient 3D "
          "content, it is expected that only 50% of primitives are visible "
          "because back-face culling is used to remove half of each model.",
          "") {}

bool G715_MaliGeomTotalCullPrim::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliGeomTotalCullPrim, value);
}

G715_MaliGeomFaceCullPrim::G715_MaliGeomFaceCullPrim()
    : MaliMetricBase(
          "Facing test culled primitives",
          "This counter increments for every primitive culled by the facing "
          "test. For an arbitrary 3D scene we would expect approximately half "
          "of the triangles to be back-facing. If you see a significantly "
          "lower percentage than this, check that the facing test is properly "
          "enabled.",
          "") {}

bool G715_MaliGeomFaceCullPrim::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliGeomFaceCullPrim, value);
}

G715_MaliGeomPlaneCullPrim::G715_MaliGeomPlaneCullPrim()
    : MaliMetricBase(
          "Frustum test culled primitives",
          "This counter increments for every primitive culled by testing "
          "against the view frustum clip planes. If significant numbers of "
          "triangles are culled by this test, Arm recommends reviewing "
          "application culling and batching. Test draw call bounding boxes "
          "against the frustum to cull draws that are completely "
          "out-of-frustum. Reduce the size of static batches to reduce the "
          "bounding volume of each batch, enabling better culling.",
          "") {}

bool G715_MaliGeomPlaneCullPrim::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliGeomPlaneCullPrim, value);
}

G715_MaliGeomSampleCullPrim::G715_MaliGeomSampleCullPrim()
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

bool G715_MaliGeomSampleCullPrim::get_computed_value(double &value,
                                                     double timespan) {
  (void)timespan;
  return read_counter(MaliGeomSampleCullPrim, value);
}

G715_MaliGeomVisibleRate::G715_MaliGeomVisibleRate()
    : MaliMetricBase(
          "Visible primitive rate",
          "This expression defines the percentage of primitives that are "
          "visible after culling. For efficient 3D content, it is expected "
          "that only 50% of primitives are visible because back-face culling "
          "is used to remove half of each model.",
          "%") {}

bool G715_MaliGeomVisibleRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliGeomVisibleRate, value);
}

G715_MaliGeomFaceCullRate::G715_MaliGeomFaceCullRate()
    : MaliMetricBase(
          "Facing culled primitive rate",
          "This expression defines the percentage of primitives entering the "
          "facing test that are culled by it. Back-facing triangles that are "
          "inside the frustum are culled by this stage. For efficient 3D "
          "content, it is expected that 50% of primitives are culled by the "
          "facing test. If you see a significantly lower percentage, check "
          "that the facing test is properly enabled.",
          "%") {}

bool G715_MaliGeomFaceCullRate::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliGeomFaceCullRate, value);
}

G715_MaliGeomPlaneCullRate::G715_MaliGeomPlaneCullRate()
    : MaliMetricBase(
          "Frustum culled primitive rate",
          "This expression defines the percentage of primitives entering the "
          "frustum test that are culled by it. Primitives that are outside of "
          "the view frustum are culled by this stage. If a significant "
          "percentage of triangles are culled by this test we recommend "
          "reviewing application culling and batching. Test draw call bounding "
          "boxes against the frustum to cull draws that are completely "
          "out-of-frustum. Reduce the size of static batches to reduce the "
          "bounding volume of each batch, enabling better culling.",
          "%") {}

bool G715_MaliGeomPlaneCullRate::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliGeomPlaneCullRate, value);
}

G715_MaliGeomSampleCullRate::G715_MaliGeomSampleCullRate()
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

bool G715_MaliGeomSampleCullRate::get_computed_value(double &value,
                                                     double timespan) {
  (void)timespan;
  return read_counter(MaliGeomSampleCullRate, value);
}

G715_MaliGeomPosShadThread::G715_MaliGeomPosShadThread()
    : MaliMetricBase("Position shading threads",
                     "This expression defines the number of position "
                     "shader thread invocations.",
                     "") {}

bool G715_MaliGeomPosShadThread::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliGeomPosShadThread, value);
}

G715_MaliGeomVarShadThread::G715_MaliGeomVarShadThread()
    : MaliMetricBase("Varying shading threads",
                     "This expression defines the number of varying shader "
                     "thread invocations.",
                     "") {}

bool G715_MaliGeomVarShadThread::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliGeomVarShadThread, value);
}

G715_MaliGeomPosShadThreadPerPrim::G715_MaliGeomPosShadThreadPerPrim()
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

bool G715_MaliGeomPosShadThreadPerPrim::get_computed_value(double &value,
                                                           double timespan) {
  (void)timespan;
  return read_counter(MaliGeomPosShadThreadPerPrim, value);
}

G715_MaliGeomVarShadThreadPerPrim::G715_MaliGeomVarShadThreadPerPrim()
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

bool G715_MaliGeomVarShadThreadPerPrim::get_computed_value(double &value,
                                                           double timespan) {
  (void)timespan;
  return read_counter(MaliGeomVarShadThreadPerPrim, value);
}

G715_MaliGPUPix::G715_MaliGPUPix()
    : MaliMetricBase(
          "Pixels",
          "This expression defines the total number of pixels that are shaded "
          "by the GPU, including on-screen and off-screen render passes. This "
          "measure can be a slight overestimate because it assumes all pixels "
          "in each active 32 x 32 pixel region are shaded. If the rendered "
          "region does not align with 32 pixel aligned boundaries, then this "
          "metric includes pixels that are not actually shaded.",
          "") {}

bool G715_MaliGPUPix::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliGPUPix, value);
}

G715_MaliFragOverdraw::G715_MaliFragOverdraw()
    : MaliMetricBase(
          "Fragments/pixel",
          "This expression computes the number of fragments shaded per output "
          "pixel. GPU processing cost per pixel accumulates with the layer "
          "count. High overdraw can build up to a significant processing cost, "
          "especially when rendering to a high-resolution framebuffer. "
          "Minimize overdraw by rendering opaque objects front-to-back and "
          "minimizing use of blended transparent layers.",
          "") {}

bool G715_MaliFragOverdraw::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragOverdraw, value);
}

G715_MaliGPUCyPerPix::G715_MaliGPUCyPerPix()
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

bool G715_MaliGPUCyPerPix::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliGPUCyPerPix, value);
}

G715_MaliNonFragThroughputCy::G715_MaliNonFragThroughputCy()
    : MaliMetricBase(
          "Shader cycles/non-fragment thread",
          "This expression defines the average number of shader core cycles "
          "per non-fragment thread. This measurement captures the overall "
          "shader core throughput, not the shader processing cost. It will be "
          "impacted by cycles lost to stalls that could not be hidden by other "
          "processing. In addition, it will be impacted by any fragment "
          "workloads that are running concurrently in the shader core.",
          "") {}

bool G715_MaliNonFragThroughputCy::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragThroughputCy, value);
}

G715_MaliFragThroughputCy::G715_MaliFragThroughputCy()
    : MaliMetricBase(
          "Shader cycles/fragment thread",
          "This expression defines the average number of shader core cycles "
          "per fragment thread. This measurement captures the overall shader "
          "core throughput, not the shader processing cost. It will be "
          "impacted by cycles lost to stalls that could not be hidden by other "
          "processing. In addition, it will be impacted by any fragment "
          "workloads that are running concurrently in the shader core.",
          "") {}

bool G715_MaliFragThroughputCy::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliFragThroughputCy, value);
}

G715_MaliAnyActiveCy::G715_MaliAnyActiveCy()
    : MaliMetricBase(
          "Any workload active",
          "This counter increments every clock cycle when the shader core is "
          "processing any type of workload, irrespective of which queue the "
          "workload came from. This counter is particularly useful in high-end "
          "GPU configurations where it can indicate the shader core clock "
          "rate. This rate can be lower than the GPU top-level clock rate.",
          "cycles") {}

bool G715_MaliAnyActiveCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliAnyActiveCy, value);
}

G715_MaliNonFragActiveCy::G715_MaliNonFragActiveCy()
    : MaliMetricBase(
          "Non-fragment active",
          "This counter increments every clock cycle when the shader core is "
          "processing some non-fragment workload. Active processing includes "
          "any cycle that non-fragment work is queued in the fixed-function "
          "front-end or programmable core.",
          "cycles") {}

bool G715_MaliNonFragActiveCy::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragActiveCy, value);
}

G715_MaliFragActiveCy::G715_MaliFragActiveCy()
    : MaliMetricBase(
          "Fragment active",
          "This counter increments every clock cycle when the shader core is "
          "processing some fragment workload. Active processing includes any "
          "cycle that fragment work is running anywhere in the fixed-function "
          "front-end, fixed-function back-end, or programmable core.",
          "cycles") {}

bool G715_MaliFragActiveCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragActiveCy, value);
}

G715_MaliFragFPKActiveCy::G715_MaliFragFPKActiveCy()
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

bool G715_MaliFragFPKActiveCy::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragFPKActiveCy, value);
}

G715_MaliCoreActiveCy::G715_MaliCoreActiveCy()
    : MaliMetricBase(
          "Execution core active",
          "This counter increments every clock cycle when the shader core is "
          "processing at least one warp. Note that this counter does not "
          "provide detailed information about how the functional units are "
          "utilized inside the shader core, but simply gives an indication "
          "that something was running.",
          "cycles") {}

bool G715_MaliCoreActiveCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliCoreActiveCy, value);
}

G715_MaliNonFragUtil::G715_MaliNonFragUtil()
    : MaliMetricBase(
          "Non-fragment utilization",
          "This expression defines the percentage utilization of the shader "
          "core non-fragment path. This counter measures any cycle that a "
          "non-fragment workload is active in the fixed-function front-end or "
          "programmable core.",
          "%") {}

bool G715_MaliNonFragUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragUtil, value);
}

G715_MaliFragUtil::G715_MaliFragUtil()
    : MaliMetricBase(
          "Fragment utilization",
          "This expression defines the percentage utilization of the shader "
          "core fragment path. This counter measures any cycle that a fragment "
          "workload is active in the fixed-function front-end, fixed-function "
          "back-end, or programmable core.",
          "%") {}

bool G715_MaliFragUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragUtil, value);
}

G715_MaliFragFPKBUtil::G715_MaliFragFPKBUtil()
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

bool G715_MaliFragFPKBUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragFPKBUtil, value);
}

G715_MaliCoreUtil::G715_MaliCoreUtil()
    : MaliMetricBase(
          "Execution core utilization",
          "This expression defines the percentage utilization of the "
          "programmable core, measuring cycles when the shader core contains "
          "at least one warp. A low utilization here indicates lost "
          "performance, because there are spare shader core cycles that are "
          "unused. In some use cases an idle core is unavoidable. For example, "
          "a clear color tile that contains no shaded geometry, or a shadow "
          "map that is resolved entirely using early ZS depth updates. Improve "
          "programmable core utilization by parallel processing of the GPU "
          "work queues, running overlapping workloads from multiple render "
          "passes. Also aim to keep the FPK buffer utilization as high as "
          "possible, ensuring constant forward-pressure on fragment shading.",
          "%") {}

bool G715_MaliCoreUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliCoreUtil, value);
}

G715_MaliAnyUtil::G715_MaliAnyUtil()
    : MaliMetricBase(
          "Shader core clock ratio",
          "This expression defines the percentage usage of the shader core, "
          "relative to the top-level GPU clock. To improve energy efficiency, "
          "some systems clock the shader cores at a lower frequency than the "
          "GPU top-level components. In these systems, the maximum achievable "
          "usage value is the clock ratio between the GPU top-level clock and "
          "the shader clock. For example, a GPU with an 800MHz top-level clock "
          "and a 400MHz shader clock can achieve a maximum usage of 50%.",
          "%") {}

bool G715_MaliAnyUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliAnyUtil, value);
}

G715_MaliFragRastPrim::G715_MaliFragRastPrim()
    : MaliMetricBase(
          "Rasterized primitives",
          "This counter increments for every primitive entering the "
          "rasterization unit for each tile shaded. This increments per tile, "
          "which means that a single primitive that spans multiple tiles is "
          "counted multiple times. If you want to know the total number of "
          "primitives in the scene refer to the Total input primitives "
          "expression.",
          "") {}

bool G715_MaliFragRastPrim::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragRastPrim, value);
}

G715_MaliFragRastQd::G715_MaliFragRastQd()
    : MaliMetricBase(
          "Rasterized fine quads",
          "This counter increments for every fine quad generated by the "
          "rasterization phase. A fine quad covers a 2x2 pixel screen region. "
          "The quads generated have at least some coverage based on the "
          "current sample pattern, but can subsequently be killed by early ZS "
          "testing or hidden surface removal before they are shaded.",
          "") {}

bool G715_MaliFragRastQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragRastQd, value);
}

G715_MaliFragRastPartQd::G715_MaliFragRastPartQd()
    : MaliMetricBase(
          "Partial rasterized fine quads",
          "This counter increments for every rasterized fine quad containing "
          "pixels that have no active sample points. Partial coverage occurs "
          "when any of sample points span the edge of a triangle. Note that a "
          "non-partial fine quad can become partial before shading if some "
          "samples fail early ZS testing. This change is not visible in this "
          "counter.",
          "") {}

bool G715_MaliFragRastPartQd::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliFragRastPartQd, value);
}

G715_MaliFragRastCoarseQd::G715_MaliFragRastCoarseQd()
    : MaliMetricBase(
          "Rasterized coarse quads",
          "This counter increments for every coarse quad generated by the "
          "rasterization phase. A coarse quad covers a 2x2 block of fragment "
          "threads. The quads generated have at least some coverage based on "
          "the current sample pattern, but can subsequently be killed by early "
          "ZS testing or hidden surface removal before they are shaded. There "
          "are more coarse quads than fine quads if the application is using "
          "sample-rate shading when rendering to multi-sampled framebuffers. "
          "There are fewer coarse quads than fine quads if the application is "
          "using variable rate shading to reduce the fragment density and "
          "shade multiple pixels per fragment.",
          "") {}

bool G715_MaliFragRastCoarseQd::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliFragRastCoarseQd, value);
}

G715_MaliFragShadedQd::G715_MaliFragShadedQd()
    : MaliMetricBase(
          "Shaded coarse quads",
          "This expression defines the number of 2x2 fragment quads that are "
          "spawned as executing threads in the shader core. This expression is "
          "an approximation assuming that all spawned fragment warps contain a "
          "full set of quads. Comparing the total number of warps against the "
          "Full warps counter can indicate how close this approximation is.",
          "") {}

bool G715_MaliFragShadedQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragShadedQd, value);
}

G715_MaliFragEZSTestQd::G715_MaliFragEZSTestQd()
    : MaliMetricBase(
          "Early ZS tested quads",
          "This counter increments for every quad undergoing early depth and "
          "stencil testing. For maximum performance, this number must be close "
          "to the total number of input quads. We want as many of the input "
          "quads as possible to be subject to early ZS testing because early "
          "ZS testing is significantly more efficient than late ZS testing, "
          "which only kills threads after they have been shaded.",
          "") {}

bool G715_MaliFragEZSTestQd::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSTestQd, value);
}

G715_MaliFragEZSKillQd::G715_MaliFragEZSKillQd()
    : MaliMetricBase(
          "Early ZS killed quads",
          "This counter increments for every quad killed by early depth and "
          "stencil testing. Quads killed at this stage are killed before "
          "shading, so a high percentage here is not generally a performance "
          "problem. However, it can indicate an opportunity to use software "
          "culling techniques such as portal culling to avoid sending occluded "
          "geometry to the GPU.",
          "%") {}

bool G715_MaliFragEZSKillQd::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSKillQd, value);
}

G715_MaliFragEZSUpdateQd::G715_MaliFragEZSUpdateQd()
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

bool G715_MaliFragEZSUpdateQd::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSUpdateQd, value);
}

G715_MaliFragFPKKillQd::G715_MaliFragFPKKillQd()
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

bool G715_MaliFragFPKKillQd::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliFragFPKKillQd, value);
}

G715_MaliFragLZSKillQd::G715_MaliFragLZSKillQd()
    : MaliMetricBase("Late ZS killed quads",
                     "This counter increments for every quad killed by "
                     "late depth and stencil testing.",
                     "") {}

bool G715_MaliFragLZSKillQd::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliFragLZSKillQd, value);
}

G715_MaliFragLZSTestQd::G715_MaliFragLZSTestQd()
    : MaliMetricBase("Late ZS tested quads",
                     "This counter increments for every quad undergoing "
                     "late depth and stencil testing.",
                     "") {}

bool G715_MaliFragLZSTestQd::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliFragLZSTestQd, value);
}

G715_MaliFragEZSKillRate::G715_MaliFragEZSKillRate()
    : MaliMetricBase(
          "Early ZS kill rate",
          "This expression defines the percentage of rasterized quads that are "
          "killed by early depth and stencil testing. Quads killed at this "
          "stage are killed before shading, so a high percentage here is not "
          "generally a performance problem. However, it can indicate an "
          "opportunity to use software culling techniques such as portal "
          "culling to avoid sending occluded geometry to the GPU.",
          "%") {}

bool G715_MaliFragEZSKillRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSKillRate, value);
}

G715_MaliFragEZSTestRate::G715_MaliFragEZSTestRate()
    : MaliMetricBase(
          "Early ZS test rate",
          "This expression defines the percentage of rasterized quads that "
          "were subjected to early depth and stencil testing. To achieve the "
          "best early test rates, enable depth testing, and avoid draw calls "
          "with modifiable coverage or draw calls with fragment shader "
          "programs that write to their depth value.",
          "%") {}

bool G715_MaliFragEZSTestRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSTestRate, value);
}

G715_MaliFragEZSUpdateRate::G715_MaliFragEZSUpdateRate()
    : MaliMetricBase(
          "Early ZS update rate",
          "This expression defines the percentage of rasterized quads that "
          "update the framebuffer during early depth and stencil testing. To "
          "achieve the best early test rates, enable depth testing, and avoid "
          "draw calls with modifiable coverage or draw calls with fragment "
          "shader programs that write to their depth value.",
          "%") {}

bool G715_MaliFragEZSUpdateRate::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSUpdateRate, value);
}

G715_MaliFragOpaqueQdRate::G715_MaliFragOpaqueQdRate()
    : MaliMetricBase("Occluding quad rate",
                     "This expression defines the percentage of rasterized "
                     "quads that survive early depth and stencil testing "
                     "that are valid hidden surface removal occluders.",
                     "%") {}

bool G715_MaliFragOpaqueQdRate::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliFragOpaqueQdRate, value);
}

G715_MaliFragFPKKillRate::G715_MaliFragFPKKillRate()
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

bool G715_MaliFragFPKKillRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragFPKKillRate, value);
}

G715_MaliFragLZSKillRate::G715_MaliFragLZSKillRate()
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

bool G715_MaliFragLZSKillRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragLZSKillRate, value);
}

G715_MaliFragLZSTestRate::G715_MaliFragLZSTestRate()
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

bool G715_MaliFragLZSTestRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragLZSTestRate, value);
}

G715_MaliFragTransparentQd::G715_MaliFragTransparentQd()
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

bool G715_MaliFragTransparentQd::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliFragTransparentQd, value);
}

G715_MaliFragOpaqueQd::G715_MaliFragOpaqueQd()
    : MaliMetricBase(
          "Occluding quads",
          "This counter increments for every quad that is a valid occluder for "
          "hidden surface removal. To be a candidate occluder, a quad must be "
          "guaranteed to be opaque and have fulled resolved at early ZS. Draw "
          "calls that use blending, shader discard, alpha-to-coverage, "
          "programmable depth, or programmable tile buffer access can not be "
          "occluders.",
          "") {}

bool G715_MaliFragOpaqueQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragOpaqueQd, value);
}

G715_MaliFragShadRate::G715_MaliFragShadRate()
    : MaliMetricBase(
          "Shading rate",
          "This expression defines the percentage of coarse quads generated "
          "relative to the number of fine quads that were rasterized. Coarse "
          "quads cover a 2x2 fragment region. Fine quads cover a 2x2 pixel "
          "region. The fragment shading rate is lower than 100% if the "
          "application uses variable-rate shading to reduce shading rate. The "
          "fragment shading rate is higher than 100% if the application uses "
          "sample-rate shading to increase shading rate for a multi-sampled "
          "render.",
          "%") {}

bool G715_MaliFragShadRate::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragShadRate, value);
}

G715_MaliFragRastPartQdRate::G715_MaliFragRastPartQdRate()
    : MaliMetricBase(
          "Partial coverage rate",
          "This expression defines the percentage of fragment quads that "
          "contain samples with no coverage. A high percentage can indicate "
          "that the content has a high density of small triangles, which are "
          "expensive to process. To avoid this, use mesh level-of-detail "
          "algorithms to select simpler meshes as objects move further from "
          "the camera.",
          "%") {}

bool G715_MaliFragRastPartQdRate::get_computed_value(double &value,
                                                     double timespan) {
  (void)timespan;
  return read_counter(MaliFragRastPartQdRate, value);
}

G715_MaliFragTileKillRate::G715_MaliFragTileKillRate()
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

bool G715_MaliFragTileKillRate::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliFragTileKillRate, value);
}

G715_MaliALUUtil::G715_MaliALUUtil()
    : MaliMetricBase(
          "Arithmetic unit utilization",
          "This expression defines the percentage utilization of the "
          "arithmetic unit in the programmable core. The most effective "
          "technique for reducing arithmetic load is reducing the complexity "
          "of your shader programs. Using narrower 8 and 16-bit data types can "
          "also help, as it allows multiple operations to be processed in "
          "parallel.",
          "%") {}

bool G715_MaliALUUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliALUUtil, value);
}

G715_MaliLSUtil::G715_MaliLSUtil()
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

bool G715_MaliLSUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSUtil, value);
}

G715_MaliVarUtil::G715_MaliVarUtil()
    : MaliMetricBase(
          "Varying unit utilization",
          "This expression defines the percentage utilization of the varying "
          "unit. The most effective technique for reducing varying load is "
          "reducing the number of interpolated values read by the fragment "
          "shading. Increasing shader usage of 16-bit input variables also "
          "helps, as they can be interpolated as twice the speed of 32-bit "
          "variables.",
          "%") {}

bool G715_MaliVarUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliVarUtil, value);
}

G715_MaliTexUtil::G715_MaliTexUtil()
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

bool G715_MaliTexUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexUtil, value);
}

G715_MaliRTUUtil::G715_MaliRTUUtil()
    : MaliMetricBase(
          "Ray tracing unit utilization",
          "This expression defines the percentage utilization of the ray "
          "tracing unit. The most effective technique for reducing ray tracing "
          "load is reducing the amount of geometry in the acceleration "
          "structure, and ensuring that rays issued in each warp are spatially "
          "coherent.",
          "%") {}

bool G715_MaliRTUUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUUtil, value);
}

G715_MaliNonFragWarp::G715_MaliNonFragWarp()
    : MaliMetricBase(
          "Non-fragment warps",
          "This counter increments for every created non-fragment warp. For "
          "this GPU, a warp contains 16 threads. For compute shaders, to "
          "ensure full utilization of the warp capacity, work groups must be a "
          "multiple of warp size.",
          "") {}

bool G715_MaliNonFragWarp::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragWarp, value);
}

G715_MaliFragWarp::G715_MaliFragWarp()
    : MaliMetricBase(
          "Fragment warps",
          "This counter increments for every created fragment warp. For this "
          "GPU, a warp contains 16 threads. Fragment warps are populated with "
          "fragment quads, where each quad corresponds to a 2x2 fragment "
          "region from a single triangle. Threads in a quad which correspond "
          "to a sample point outside of the triangle still consume shader "
          "resource, which makes small triangles disproportionately "
          "expensive.",
          "") {}

bool G715_MaliFragWarp::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragWarp, value);
}

G715_MaliCoreFullWarp::G715_MaliCoreFullWarp()
    : MaliMetricBase(
          "Full warps",
          "This counter increments for every warp that has a full thread slot "
          "allocation. Note that allocated thread slots might not contain a "
          "running thread if the workload cannot fill the whole allocation. If "
          "many warps are not fully allocated then performance is reduced. "
          "Fully allocated warps are more likely if:",
          "") {}

bool G715_MaliCoreFullWarp::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliCoreFullWarp, value);
}

G715_MaliCoreAllRegsWarp::G715_MaliCoreAllRegsWarp()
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

bool G715_MaliCoreAllRegsWarp::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliCoreAllRegsWarp, value);
}

G715_MaliNonFragThread::G715_MaliNonFragThread()
    : MaliMetricBase(
          "Non-fragment threads",
          "This expression defines the number of non-fragment threads started. "
          "The expression is an approximation, based on the assumption that "
          "all warps are fully populated with threads. The Full warps counter "
          "can give some indication of warp occupancy.",
          "") {}

bool G715_MaliNonFragThread::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragThread, value);
}

G715_MaliFragThread::G715_MaliFragThread()
    : MaliMetricBase(
          "Fragment threads",
          "This expression defines the number of fragment threads started. "
          "This counter assumes all 4 lanes in a coarse quad are active, so "
          "this counter includes helper threads and idle thread slots if a "
          "coarse quad has partial coverage.",
          "") {}

bool G715_MaliFragThread::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragThread, value);
}

G715_MaliCoreFragWarpOcc::G715_MaliCoreFragWarpOcc()
    : MaliMetricBase(
          "Fragment warp occupancy",
          "This expression measures the thread occupancy of the fragment warps "
          "in percent. Threads are counted as active if they are part of a "
          "coarse quad, even if they have no sample coverage.",
          "%") {}

bool G715_MaliCoreFragWarpOcc::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliCoreFragWarpOcc, value);
}

G715_MaliCoreFullWarpRate::G715_MaliCoreFullWarpRate()
    : MaliMetricBase(
          "Full warp rate",
          "This expression defines the percentage of warps that have a full "
          "thread slot allocation. Note that allocated thread slots might not "
          "contain a running thread if the workload cannot fill the whole "
          "allocation. If a high percentage of warps are not fully allocated "
          "then performance is reduced. Fully allocated warps are more likely "
          "if:",
          "%") {}

bool G715_MaliCoreFullWarpRate::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliCoreFullWarpRate, value);
}

G715_MaliCoreAllRegsWarpRate::G715_MaliCoreAllRegsWarpRate()
    : MaliMetricBase(
          "All registers warp rate",
          "This expression defines the percentage of warps that use more than "
          "32 registers, requiring the full register allocation of 64 "
          "registers. Warps that require more than 32 registers halve the peak "
          "thread occupancy of the shader core, and can make shader "
          "performance more sensitive to cache misses and memory stalls.",
          "%") {}

bool G715_MaliCoreAllRegsWarpRate::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliCoreAllRegsWarpRate, value);
}

G715_MaliEngDivergedInstrRate::G715_MaliEngDivergedInstrRate()
    : MaliMetricBase(
          "Warp divergence rate",
          "This expression defines the percentage of instructions that have "
          "control flow divergence across the warp.",
          "%") {}

bool G715_MaliEngDivergedInstrRate::get_computed_value(double &value,
                                                       double timespan) {
  (void)timespan;
  return read_counter(MaliEngDivergedInstrRate, value);
}

G715_MaliEngNarrowInstrRate::G715_MaliEngNarrowInstrRate()
    : MaliMetricBase(
          "Narrow arithmetic rate",
          "This expression defines the percentage of arithmetic instructions "
          "that operate on 8/16-bit types. These are more energy efficient, "
          "and require fewer registers for variable storage, than 32-bit "
          "operations.",
          "%") {}

bool G715_MaliEngNarrowInstrRate::get_computed_value(double &value,
                                                     double timespan) {
  (void)timespan;
  return read_counter(MaliEngNarrowInstrRate, value);
}

G715_MaliEngSWBlendRate::G715_MaliEngSWBlendRate()
    : MaliMetricBase(
          "Shader blend rate",
          "This expression defines the percentage of fragments that use "
          "shader-based blending, rather than the fixed-function blend path. "
          "These fragments are caused by the application using color formats, "
          "or advanced blend equations, which the fixed-function blend path "
          "does not support. Vulkan shaders that use software blending do not "
          "show up in this data, because the blend is inlined in to the main "
          "body of the shader program.",
          "%") {}

bool G715_MaliEngSWBlendRate::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliEngSWBlendRate, value);
}

G715_MaliALUIssueCy::G715_MaliALUIssueCy()
    : MaliMetricBase("Arithmetic unit issues",
                     "This expression defines the number of cycles that "
                     "the arithmetic unit was busy processing work.",
                     "") {}

bool G715_MaliALUIssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliALUIssueCy, value);
}

G715_MaliEngArithInstr::G715_MaliEngArithInstr()
    : MaliMetricBase(
          "Executed instructions",
          "This expression defines the number of total instructions issued to "
          "any of the arithmetic pipe types.",
          "") {}

bool G715_MaliEngArithInstr::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliEngArithInstr, value);
}

G715_MaliEngDivergedInstr::G715_MaliEngDivergedInstr()
    : MaliMetricBase(
          "Diverged instructions",
          "This counter increments for every instruction the programmable core "
          "processes per warp where there is control flow divergence across "
          "the warp. Control flow divergence erodes arithmetic processing "
          "efficiency because it implies some threads in the warp are idle "
          "because they did not take the current control path through the "
          "code. Aim to minimize control flow divergence when designing shader "
          "effects.",
          "") {}

bool G715_MaliEngDivergedInstr::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliEngDivergedInstr, value);
}

G715_MaliEngNarrowInstr::G715_MaliEngNarrowInstr()
    : MaliMetricBase("Narrow instructions",
                     "This counter increments for every instruction that "
                     "does 16-bit or narrower calculations.",
                     "") {}

bool G715_MaliEngNarrowInstr::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliEngNarrowInstr, value);
}

G715_MaliLSIssueCy::G715_MaliLSIssueCy()
    : MaliMetricBase(
          "Load/store unit issues",
          "This expression defines the total number of load/store cache access "
          "cycles. This counter ignores secondary effects such as cache "
          "misses, so provides the minimum possible cycle usage.",
          "") {}

bool G715_MaliLSIssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSIssueCy, value);
}

G715_MaliLSRdCy::G715_MaliLSRdCy()
    : MaliMetricBase("Reads",
                     "This expression defines the total number of "
                     "load/store read cycles.",
                     "cycles") {}

bool G715_MaliLSRdCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSRdCy, value);
}

G715_MaliLSWrCy::G715_MaliLSWrCy()
    : MaliMetricBase("Writes",
                     "This expression defines the total number "
                     "of load/store write cycles.",
                     "cycles") {}

bool G715_MaliLSWrCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSWrCy, value);
}

G715_MaliLSAtomic::G715_MaliLSAtomic()
    : MaliMetricBase(
          "Atomic accesses",
          "This counter increments for every atomic access. Atomic memory "
          "accesses are typically multicycle operations per thread in the "
          "warp, so they are exceptionally expensive. Minimize the use of "
          "atomics in performance critical code. For some types of atomic "
          "operation, it can be beneficial to perform a warp-wide reduction "
          "using subgroup operations and then use a single thread to update "
          "the atomic value. The varying unit in the shader core handles all "
          "vertex data interpolation in fragment shaders. Performance counters "
          "in this section show the breakdown of performed interpolation "
          "operations.",
          "") {}

bool G715_MaliLSAtomic::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSAtomic, value);
}

G715_MaliVarIssueCy::G715_MaliVarIssueCy()
    : MaliMetricBase(
          "Varying unit issues",
          "This expression defines the total number of cycles when the varying "
          "interpolator is issuing operations.",
          "cycles") {}

bool G715_MaliVarIssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliVarIssueCy, value);
}

G715_MaliVar16IssueCy::G715_MaliVar16IssueCy()
    : MaliMetricBase("16-bit interpolation issues",
                     "This counter increments for every 16-bit "
                     "interpolation cycle processed by the varying unit.",
                     "cycles") {}

bool G715_MaliVar16IssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliVar16IssueCy, value);
}

G715_MaliVar32IssueCy::G715_MaliVar32IssueCy()
    : MaliMetricBase(
          "32-bit interpolation issues",
          "This counter increments for every 32-bit interpolation cycle "
          "processed by the varying unit. 32-bit interpolation is half the "
          "performance of 16-bit interpolation, so if content is varying bound "
          "consider reducing precision of varying inputs to fragment "
          "shaders.",
          "cycles") {}

bool G715_MaliVar32IssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliVar32IssueCy, value);
}

G715_MaliTexSample::G715_MaliTexSample()
    : MaliMetricBase(
          "Texture samples",
          "This expression defines the number of texture samples made.", "") {}

bool G715_MaliTexSample::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexSample, value);
}

G715_MaliTexQuads::G715_MaliTexQuads()
    : MaliMetricBase("Texture requests",
                     "This counter increments for every quad-width texture "
                     "operation processed by the texture unit.",
                     "") {}

bool G715_MaliTexQuads::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexQuads, value);
}

G715_MaliTexIssueCy::G715_MaliTexIssueCy()
    : MaliMetricBase("Texture unit issues",
                     "This expression measures the number of cycles the "
                     "texture unit was busy processing work.",
                     "cycles") {}

bool G715_MaliTexIssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexIssueCy, value);
}

G715_MaliTexFiltIssueCy::G715_MaliTexFiltIssueCy()
    : MaliMetricBase(
          "Filtering active",
          "This counter increments for every texture filtering issue cycle. "
          "This GPU can do 8x 2D bilinear texture samples per clock. More "
          "complex filtering operations are composed of multiple 2D bilinear "
          "samples, and take proportionally more filtering time to complete. "
          "The scaling factors for more expensive operations are: Anisotropic "
          "filtering makes up to MAX_ANISOTROPY filtered subsamples of the "
          "current base filter type. For example, using trilinear filtering "
          "with a MAX_ANISOTROPY of 3 will require up to 6 bilinear filters.",
          "cycles") {}

bool G715_MaliTexFiltIssueCy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliTexFiltIssueCy, value);
}

G715_MaliTexFullBiFiltCy::G715_MaliTexFullBiFiltCy()
    : MaliMetricBase(
          "Full bilinear filtering active",
          "This counter increments for every clock cycle when the filtering "
          "unit data path is running full speed bilinear filtering. Filtering "
          "will run at half rate for formats that are stored in the cache at "
          "more than 32-bits per decompressed texel.",
          "cycles") {}

bool G715_MaliTexFullBiFiltCy::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliTexFullBiFiltCy, value);
}

G715_MaliTexFullTriFiltCy::G715_MaliTexFullTriFiltCy()
    : MaliMetricBase(
          "Full trilinear filtering active",
          "This counter increments for every clock cycle when the filtering "
          "unit data path is running full speed trilinear filtering. Filtering "
          "will run at half rate for formats that are stored in the cache at "
          "more than 32-bits per decompressed texel.",
          "cycles") {}

bool G715_MaliTexFullTriFiltCy::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliTexFullTriFiltCy, value);
}

G715_MaliTexDescStallCy::G715_MaliTexDescStallCy()
    : MaliMetricBase(
          "Descriptor stalls",
          "This counter increments for every clock cycle a quad is stalled on "
          "texture descriptor fetch. This might not correspond to a stall "
          "cycle in the filtering unit if there is enough work already "
          "buffered after the descriptor fetcher to hide the stall.",
          "cycles") {}

bool G715_MaliTexDescStallCy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliTexDescStallCy, value);
}

G715_MaliTexDataFetchStallCy::G715_MaliTexDataFetchStallCy()
    : MaliMetricBase(
          "Fetch queue stalls",
          "This counter increments for every clock cycle a quad is stalled on "
          "entering texture fetch because the fetch queue is full. This might "
          "not correspond to a stall cycle in the filtering unit if there is "
          "enough work already buffered to hide the stall.",
          "cycles") {}

bool G715_MaliTexDataFetchStallCy::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliTexDataFetchStallCy, value);
}

G715_MaliTexFiltStallCy::G715_MaliTexFiltStallCy()
    : MaliMetricBase(
          "Filtering unit stalls",
          "This counter increments for every clock cycle the filtering unit is "
          "idle and there is at least one quad present in the texture data "
          "fetch queue. A high stall rate here can be indicative of content "
          "which is failing to make good use of the texture cache. For "
          "example, under-sampling from a high resolution texture.",
          "cycles") {}

bool G715_MaliTexFiltStallCy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliTexFiltStallCy, value);
}

G715_MaliTexFiltFullRate::G715_MaliTexFiltFullRate()
    : MaliMetricBase(
          "Full speed filter rate",
          "This expression defines the percentage of texture filtering cycles "
          "using the full width of the texture filtering data path. Filtering "
          "will run at half rate for formats that are stored in the cache at "
          "more than 32-bits per decompressed texel. When using the ASTC "
          "texture format, use the decode mode extensions to opt-in to a "
          "32-bit per pixel intermediate format to ensure you can use the full "
          "filtering performance.",
          "%") {}

bool G715_MaliTexFiltFullRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliTexFiltFullRate, value);
}

G715_MaliTexCPI::G715_MaliTexCPI()
    : MaliMetricBase(
          "Texture CPI",
          "This expression defines the average number of texture filtering "
          "cycles per instruction. For texture-limited content that has a CPI "
          "higher than the optimal throughout of this core (8 samples per "
          "cycle), consider using simpler texture filters. See Texture unit "
          "issue cycles for details of the expected performance for different "
          "types of operation.",
          "") {}

bool G715_MaliTexCPI::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexCPI, value);
}

G715_MaliTexInBusUtil::G715_MaliTexInBusUtil()
    : MaliMetricBase(
          "Input bus utilization",
          "This expression defines the percentage load on the texture message "
          "input bus. If bus utilization is higher than the filtering unit "
          "utilization, your content might be limited by texture operation "
          "parameter passing. Requests that require more input parameters, "
          "such as 3D accesses, array accesses, and accesses using an explicit "
          "level-of-detail, place a higher load on the bus than basic 2D "
          "texture operations.",
          "%") {}

bool G715_MaliTexInBusUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexInBusUtil, value);
}

G715_MaliTexOutBusUtil::G715_MaliTexOutBusUtil()
    : MaliMetricBase(
          "Output bus utilization",
          "This expression defines the percentage load on the texture message "
          "output bus. If bus utilization is higher than the filtering unit "
          "utilization, your content might be limited by texture result "
          "return. Requests that require higher precision sampler return type "
          "place a higher load on the bus, so it is recommended to use a "
          "16-bit sampler precision whenever possible.",
          "%") {}

bool G715_MaliTexOutBusUtil::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliTexOutBusUtil, value);
}

G715_MaliRTUIssueCy::G715_MaliRTUIssueCy()
    : MaliMetricBase(
          "Ray tracing issues",
          "This expression defines the total number of cycles when the ray "
          "tracing unit was issuing work to a functional unit.",
          "cycles") {}

bool G715_MaliRTUIssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUIssueCy, value);
}

G715_MaliRTUBoxIssueCy::G715_MaliRTUBoxIssueCy()
    : MaliMetricBase(
          "Box tester issues",
          "This counter increments for every clock cycle the ray tracing unit "
          "issues a box intersection operation. If this counter is a high "
          "percentage of shader core active, then shader performance might be "
          "limited by acceleration structure traversal. The main workload for "
          "ray tracing is traversing the acceleration structure so this "
          "counter is expected to be high. If the counter is not high, and a "
          "significant number of rays are being used, it indicates that a "
          "bottleneck exists elsewhere.",
          "cycles") {}

bool G715_MaliRTUBoxIssueCy::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliRTUBoxIssueCy, value);
}

G715_MaliRTUTriIssueCy::G715_MaliRTUTriIssueCy()
    : MaliMetricBase(
          "Triangle tester issues",
          "This counter increments for every clock cycle the ray tracing unit "
          "issues a triangle intersection test. If this counter is a high "
          "percentage of shader core active, then shader performance might be "
          "limited by triangle testing. A good acceleration structure culls "
          "most triangles using box tests higher up the tree, so that rays do "
          "not need to be tested against them. If this counter is high it "
          "might indicate an issue with either geometry complexity or "
          "acceleration structure efficiency.",
          "cycles") {}

bool G715_MaliRTUTriIssueCy::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliRTUTriIssueCy, value);
}

G715_MaliRTURay::G715_MaliRTURay()
    : MaliMetricBase(
          "Started rays",
          "This counter increments for every ray that is started and tested "
          "against the root node in the acceleration structure.",
          "") {}

bool G715_MaliRTURay::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTURay, value);
}

G715_MaliRTUFirstHitTerm::G715_MaliRTUFirstHitTerm()
    : MaliMetricBase(
          "First hit terminated rays",
          "This counter increments for every ray that terminates on its first "
          "triangle hit. Rays that terminate on first hit are more efficient "
          "to process, as they do not need to keep testing to find the closest "
          "hit. First-hit tests are well suited to techniques that determine "
          "occlusion, such as shadow mapping. In these use cases you don't "
          "need to know which object is hit, just that an object was hit "
          "between the ray source and destination.",
          "") {}

bool G715_MaliRTUFirstHitTerm::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliRTUFirstHitTerm, value);
}

G715_MaliRTUMiss::G715_MaliRTUMiss()
    : MaliMetricBase(
          "Triangle misses",
          "This counter increments for every ray-triangle intersection test "
          "that does not intersect the triangle. Most triangles that a ray "
          "misses are expected to be culled by box tests during acceleration "
          "structure traversal, so if rays are triggering a high number of "
          "triangle intersection tests, try improving the acceleration "
          "structure quality. A high number for this counter might also "
          "indicate a programming error, such as using opaque triangles and "
          "requesting that opaque hits be culled.",
          "") {}

bool G715_MaliRTUMiss::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUMiss, value);
}

G715_MaliRTUTriBin1::G715_MaliRTUTriBin1()
    : MaliMetricBase(
          "Nodes with 1-4 rays",
          "This count increments for every triangle node tested when there are "
          "between 1 and 4 active rays in the warp. A high percentage of tests "
          "with low warp occupancy can indicate an issue with ray coherency. "
          "Try to group rays with similar origin, direction, and range "
          "together.",
          "") {}

bool G715_MaliRTUTriBin1::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUTriBin1, value);
}

G715_MaliRTUTriBin5::G715_MaliRTUTriBin5()
    : MaliMetricBase(
          "Nodes with 5-8 rays",
          "This count increments for every triangle node tested when there are "
          "between 5 and 8 active rays in the warp. A high percentage of tests "
          "with low warp occupancy can indicate an issue with ray coherency. "
          "Try to group rays with similar origin, direction, and range "
          "together.",
          "") {}

bool G715_MaliRTUTriBin5::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUTriBin5, value);
}

G715_MaliRTUTriBin9::G715_MaliRTUTriBin9()
    : MaliMetricBase(
          "Nodes with 9-12 rays",
          "This count increments for every triangle node tested when there are "
          "between 9 and 12 active rays in the warp. A high percentage of "
          "tests with low warp occupancy can indicate an issue with ray "
          "coherency. Try to group rays with similar origin, direction, and "
          "range together.",
          "") {}

bool G715_MaliRTUTriBin9::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUTriBin9, value);
}

G715_MaliRTUTriBin13::G715_MaliRTUTriBin13()
    : MaliMetricBase(
          "Nodes with 13-16 rays",
          "This count increments for every triangle node tested when there are "
          "between 13 and 16 active rays in the warp.",
          "") {}

bool G715_MaliRTUTriBin13::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUTriBin13, value);
}

G715_MaliRTUBoxBin1::G715_MaliRTUBoxBin1()
    : MaliMetricBase(
          "Nodes with 1-4 rays",
          "This count increments for every acceleration structure box node "
          "tested when there are between 1 and 4 active rays in the warp. A "
          "high percentage of tests with low warp occupancy can indicate an "
          "issue with ray coherency. Try to group rays with similar origin, "
          "direction, and range together.",
          "") {}

bool G715_MaliRTUBoxBin1::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUBoxBin1, value);
}

G715_MaliRTUBoxBin5::G715_MaliRTUBoxBin5()
    : MaliMetricBase(
          "Nodes with 5-8 rays",
          "This count increments for every acceleration structure box node "
          "tested when there are between 5 and 8 active rays in the warp. A "
          "high percentage of tests with low warp occupancy can indicate an "
          "issue with ray coherency. Try to group rays with similar origin, "
          "direction, and range together.",
          "") {}

bool G715_MaliRTUBoxBin5::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUBoxBin5, value);
}

G715_MaliRTUBoxBin9::G715_MaliRTUBoxBin9()
    : MaliMetricBase(
          "Nodes with 9-12 rays",
          "This count increments for every acceleration structure box node "
          "tested when there are between 9 and 12 active rays in the warp. A "
          "high percentage of tests with low warp occupancy can indicate an "
          "issue with ray coherency. Try to group rays with similar origin, "
          "direction, and range together.",
          "") {}

bool G715_MaliRTUBoxBin9::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUBoxBin9, value);
}

G715_MaliRTUBoxBin13::G715_MaliRTUBoxBin13()
    : MaliMetricBase(
          "Nodes with 13-16 rays",
          "This count increments for every acceleration structure box node "
          "tested when there are between 13 and 16 active rays in the warp.",
          "") {}

bool G715_MaliRTUBoxBin13::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUBoxBin13, value);
}

G715_MaliRTUBox::G715_MaliRTUBox()
    : MaliMetricBase(
          "Box tests",
          "This counter increments for every acceleration structure bounding "
          "box node tested. If this value is high then the ray tracing unit "
          "spent a lot of time traversing the acceleration structure. High "
          "node counts, acceleration structure inefficiency, and ray "
          "divergence across a warp can all cause the counter value to be "
          "high. Nodes have a variable duration that depends on the number of "
          "bounding boxes they contain, and the number of active rays in each "
          "warp.",
          "") {}

bool G715_MaliRTUBox::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUBox, value);
}

G715_MaliRTUOpaqueHit::G715_MaliRTUOpaqueHit()
    : MaliMetricBase("Opaque triangle hits",
                     "This counter increments for every ray intersection "
                     "with an opaque triangle.",
                     "") {}

bool G715_MaliRTUOpaqueHit::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUOpaqueHit, value);
}

G715_MaliRTUNonOpaqueHit::G715_MaliRTUNonOpaqueHit()
    : MaliMetricBase(
          "Non-opaque triangle hits",
          "This counter increments for every ray intersection with a "
          "non-opaque triangle. Non-opaque triangles are more expensive to "
          "process than opaque triangles, so Arm recommends using opaque "
          "triangles in acceleration structures.",
          "") {}

bool G715_MaliRTUNonOpaqueHit::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliRTUNonOpaqueHit, value);
}

G715_MaliSCBusFFEL2RdBy::G715_MaliSCBusFFEL2RdBy()
    : MaliMetricBase(
          "Fragment front-end bytes",
          "This expression defines the total number of bytes read from the L2 "
          "memory system by the fragment front-end.",
          "bytes") {}

bool G715_MaliSCBusFFEL2RdBy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusFFEL2RdBy, value);
}

G715_MaliSCBusLSL2RdBy::G715_MaliSCBusLSL2RdBy()
    : MaliMetricBase(
          "Load/store unit bytes",
          "This expression defines the total number of bytes read from the L2 "
          "memory system by the load/store unit.",
          "bytes") {}

bool G715_MaliSCBusLSL2RdBy::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSL2RdBy, value);
}

G715_MaliSCBusTexL2RdBy::G715_MaliSCBusTexL2RdBy()
    : MaliMetricBase(
          "Texture unit bytes",
          "This expression defines the total number of bytes read from the L2 "
          "memory system by the texture unit.",
          "bytes") {}

bool G715_MaliSCBusTexL2RdBy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTexL2RdBy, value);
}

G715_MaliSCBusFFEExtRdBy::G715_MaliSCBusFFEExtRdBy()
    : MaliMetricBase(
          "Fragment front-end bytes",
          "This expression defines the total number of bytes read from the "
          "external memory system by the fragment front-end.",
          "bytes") {}

bool G715_MaliSCBusFFEExtRdBy::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusFFEExtRdBy, value);
}

G715_MaliSCBusLSExtRdBy::G715_MaliSCBusLSExtRdBy()
    : MaliMetricBase(
          "Load/store unit bytes",
          "This expression defines the total number of bytes read from the "
          "external memory system by the load/store unit.",
          "bytes") {}

bool G715_MaliSCBusLSExtRdBy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSExtRdBy, value);
}

G715_MaliSCBusTexExtRdBy::G715_MaliSCBusTexExtRdBy()
    : MaliMetricBase(
          "Texture unit bytes",
          "This expression defines the total number of bytes read from the "
          "external memory system by the texture unit.",
          "bytes") {}

bool G715_MaliSCBusTexExtRdBy::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTexExtRdBy, value);
}

G715_MaliSCBusLSWrBy::G715_MaliSCBusLSWrBy()
    : MaliMetricBase(
          "Load/store unit bytes",
          "This expression defines the total number of bytes written to the L2 "
          "memory system by the load/store unit.",
          "bytes") {}

bool G715_MaliSCBusLSWrBy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSWrBy, value);
}

G715_MaliSCBusTileWrBy::G715_MaliSCBusTileWrBy()
    : MaliMetricBase(
          "Tile unit bytes",
          "This expression defines the total number of bytes written to the L2 "
          "memory system by the tile write-back unit.",
          "bytes") {}

bool G715_MaliSCBusTileWrBy::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTileWrBy, value);
}

G715_MaliSCBusLSL2RdByPerRd::G715_MaliSCBusLSL2RdByPerRd()
    : MaliMetricBase(
          "L2 read bytes/cy",
          "This expression defines the average number of bytes read from the "
          "L2 memory system by the load/store unit per read cycle. This metric "
          "gives some idea how effectively data is being cached in the L1 "
          "load/store cache. If more bytes are being requested per access than "
          "you would expect for the data layout you are using, review your "
          "data layout and access patterns.",
          "") {}

bool G715_MaliSCBusLSL2RdByPerRd::get_computed_value(double &value,
                                                     double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSL2RdByPerRd, value);
}

G715_MaliSCBusLSWrByPerWr::G715_MaliSCBusLSWrByPerWr()
    : MaliMetricBase(
          "L2 write bytes/cy",
          "This expression defines the average number of bytes written to the "
          "L2 memory system by the load/store unit per write cycle. If more "
          "bytes are being written per access than you would expect for the "
          "data layout you are using, review your data layout and access "
          "patterns to improve cache locality.",
          "") {}

bool G715_MaliSCBusLSWrByPerWr::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSWrByPerWr, value);
}

G715_MaliSCBusLSExtRdByPerRd::G715_MaliSCBusLSExtRdByPerRd()
    : MaliMetricBase(
          "External read bytes/cy",
          "This expression defines the average number of bytes read from the "
          "external memory system by the load/store unit per read cycle. This "
          "metric indicates how effectively data is being cached in the L2 "
          "cache. If more bytes are being requested per access than you would "
          "expect for the data layout you are using, review your data layout "
          "and access patterns.",
          "") {}

bool G715_MaliSCBusLSExtRdByPerRd::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSExtRdByPerRd, value);
}

G715_MaliSCBusTexL2RdByPerRd::G715_MaliSCBusTexL2RdByPerRd()
    : MaliMetricBase(
          "L2 read bytes/cy",
          "This expression defines the average number of bytes read from the "
          "L2 memory system by the texture unit per filtering cycle. This "
          "metric indicates how effectively textures are being cached in the "
          "L1 texture cache. If more bytes are being requested per access than "
          "you would expect for the format you are using, review your texture "
          "settings. Arm recommends:",
          "") {}

bool G715_MaliSCBusTexL2RdByPerRd::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTexL2RdByPerRd, value);
}

G715_MaliSCBusTexExtRdByPerRd::G715_MaliSCBusTexExtRdByPerRd()
    : MaliMetricBase(
          "External read bytes/cy",
          "This expression defines the average number of bytes read from the "
          "external memory system by the texture unit per filtering cycle. "
          "This metric indicates how effectively textures are being cached in "
          "the L2 cache. If more bytes are being requested per access than you "
          "would expect for the format you are using, review your texture "
          "settings. Arm recommends:",
          "") {}

bool G715_MaliSCBusTexExtRdByPerRd::get_computed_value(double &value,
                                                       double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTexExtRdByPerRd, value);
}

G715_MaliSCBusTileWrBPerPx::G715_MaliSCBusTileWrBPerPx()
    : MaliMetricBase(
          "External write bytes/px",
          "This expression defines the average number of bytes written to the "
          "L2 memory system by the tile unit per output pixel. If more bytes "
          "are being written per pixel than expected, Arm recommends:",
          "") {}

bool G715_MaliSCBusTileWrBPerPx::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTileWrBPerPx, value);
}

G715_MaliGeomPosShadTask::G715_MaliGeomPosShadTask()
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

bool G715_MaliGeomPosShadTask::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliGeomPosShadTask, value);
}

G715_MaliGeomVarShadTask::G715_MaliGeomVarShadTask()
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

bool G715_MaliGeomVarShadTask::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliGeomVarShadTask, value);
}

G715_MaliTilerVarCacheHitRate::G715_MaliTilerVarCacheHitRate()
    : MaliMetricBase(
          "Varying read hit rate",
          "This expression defines the percentage hit rate of the tiler "
          "varying cache used for the index-driven vertex shading pipeline.",
          "%") {}

bool G715_MaliTilerVarCacheHitRate::get_computed_value(double &value,
                                                       double timespan) {
  (void)timespan;
  return read_counter(MaliTilerVarCacheHitRate, value);
}

G715_MaliL2CacheRdLookup::G715_MaliL2CacheRdLookup()
    : MaliMetricBase(
          "Read lookups",
          "This counter increments for every L2 cache read lookup made.", "") {}

bool G715_MaliL2CacheRdLookup::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliL2CacheRdLookup, value);
}

G715_MaliL2CacheWrLookup::G715_MaliL2CacheWrLookup()
    : MaliMetricBase(
          "Write lookups",
          "This counter increments for every L2 cache write lookup made.", "") {
}

bool G715_MaliL2CacheWrLookup::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliL2CacheWrLookup, value);
}

G715_MaliL2CacheRdMissRate::G715_MaliL2CacheRdMissRate()
    : MaliMetricBase("Read miss rate",
                     "This expression defines the percentage of internal "
                     "L2 cache reads that result in an external read.",
                     "%") {}

bool G715_MaliL2CacheRdMissRate::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliL2CacheRdMissRate, value);
}

G715_MaliL2CacheWrMissRate::G715_MaliL2CacheWrMissRate()
    : MaliMetricBase("Write miss rate",
                     "This expression defines the percentage of internal "
                     "L2 cache writes that result in an external write.",
                     "%") {}

bool G715_MaliL2CacheWrMissRate::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliL2CacheWrMissRate, value);
}

G715Metrics::G715Metrics() {
  {
    MaliMetricsLabel metric_group("GPU Cycles", "GPU Cycles");
    metric_group.add_metric(std::make_unique<G715_MaliGPUActiveCy>());
    metric_group.add_metric(std::make_unique<G715_MaliGPUAnyQueueActiveCy>());
    metric_group.add_metric(std::make_unique<G715_MaliCompQueueActiveCy>());
    metric_group.add_metric(std::make_unique<G715_MaliVertQueueActiveCy>());
    metric_group.add_metric(std::make_unique<G715_MaliFragQueueActiveCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("GPU Utilization", "GPU Utilization");
    metric_group.add_metric(std::make_unique<G715_MaliCompQueueUtil>());
    metric_group.add_metric(std::make_unique<G715_MaliVertQueueUtil>());
    metric_group.add_metric(std::make_unique<G715_MaliFragQueueUtil>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("External Bus Bytes", "External Bus Bytes");
    metric_group.add_metric(std::make_unique<G715_MaliExtBusRdBy>());
    metric_group.add_metric(std::make_unique<G715_MaliExtBusWrBy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("External Bus Bandwidth",
                                  "External Bus Bandwidth");
    metric_group.add_metric(std::make_unique<G715_MaliExtBusRdBPS>());
    metric_group.add_metric(std::make_unique<G715_MaliExtBusWrBPS>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("External Bus Stall Rate",
                                  "External Bus Stall Rate");
    metric_group.add_metric(std::make_unique<G715_MaliExtBusRdStallRate>());
    metric_group.add_metric(std::make_unique<G715_MaliExtBusWrStallRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("External Bus Read Latency",
                                  "External Bus Read Latency");
    metric_group.add_metric(std::make_unique<G715_MaliExtBusRdLat0>());
    metric_group.add_metric(std::make_unique<G715_MaliExtBusRdLat128>());
    metric_group.add_metric(std::make_unique<G715_MaliExtBusRdLat192>());
    metric_group.add_metric(std::make_unique<G715_MaliExtBusRdLat256>());
    metric_group.add_metric(std::make_unique<G715_MaliExtBusRdLat320>());
    metric_group.add_metric(std::make_unique<G715_MaliExtBusRdLat384>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Input Primitives", "Input Primitives");
    metric_group.add_metric(std::make_unique<G715_MaliGeomTotalPrim>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Primitive Culling", "Primitive Culling");
    metric_group.add_metric(std::make_unique<G715_MaliGeomVisiblePrim>());
    metric_group.add_metric(std::make_unique<G715_MaliGeomTotalCullPrim>());
    metric_group.add_metric(std::make_unique<G715_MaliGeomFaceCullPrim>());
    metric_group.add_metric(std::make_unique<G715_MaliGeomPlaneCullPrim>());
    metric_group.add_metric(std::make_unique<G715_MaliGeomSampleCullPrim>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Primitive Culling Rate",
                                  "Primitive Culling Rate");
    metric_group.add_metric(std::make_unique<G715_MaliGeomVisibleRate>());
    metric_group.add_metric(std::make_unique<G715_MaliGeomFaceCullRate>());
    metric_group.add_metric(std::make_unique<G715_MaliGeomPlaneCullRate>());
    metric_group.add_metric(std::make_unique<G715_MaliGeomSampleCullRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Geometry Threads", "Geometry Threads");
    metric_group.add_metric(std::make_unique<G715_MaliGeomPosShadThread>());
    metric_group.add_metric(std::make_unique<G715_MaliGeomVarShadThread>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Geometry Efficiency", "Geometry Efficiency");
    metric_group.add_metric(
        std::make_unique<G715_MaliGeomPosShadThreadPerPrim>());
    metric_group.add_metric(
        std::make_unique<G715_MaliGeomVarShadThreadPerPrim>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Output pixels", "Output pixels");
    metric_group.add_metric(std::make_unique<G715_MaliGPUPix>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Overdraw", "Overdraw");
    metric_group.add_metric(std::make_unique<G715_MaliFragOverdraw>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Average Workload Cost",
                                  "Average Workload Cost");
    metric_group.add_metric(std::make_unique<G715_MaliGPUCyPerPix>());
    metric_group.add_metric(std::make_unique<G715_MaliNonFragThroughputCy>());
    metric_group.add_metric(std::make_unique<G715_MaliFragThroughputCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core Cycles", "Shader Core Cycles");
    metric_group.add_metric(std::make_unique<G715_MaliAnyActiveCy>());
    metric_group.add_metric(std::make_unique<G715_MaliNonFragActiveCy>());
    metric_group.add_metric(std::make_unique<G715_MaliFragActiveCy>());
    metric_group.add_metric(std::make_unique<G715_MaliFragFPKActiveCy>());
    metric_group.add_metric(std::make_unique<G715_MaliCoreActiveCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core Utilization",
                                  "Shader Core Utilization");
    metric_group.add_metric(std::make_unique<G715_MaliNonFragUtil>());
    metric_group.add_metric(std::make_unique<G715_MaliFragUtil>());
    metric_group.add_metric(std::make_unique<G715_MaliFragFPKBUtil>());
    metric_group.add_metric(std::make_unique<G715_MaliCoreUtil>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Clock Ratio", "Shader Clock Ratio");
    metric_group.add_metric(std::make_unique<G715_MaliAnyUtil>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment Primitives", "Fragment Primitives");
    metric_group.add_metric(std::make_unique<G715_MaliFragRastPrim>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment Quads", "Fragment Quads");
    metric_group.add_metric(std::make_unique<G715_MaliFragRastQd>());
    metric_group.add_metric(std::make_unique<G715_MaliFragRastPartQd>());
    metric_group.add_metric(std::make_unique<G715_MaliFragRastCoarseQd>());
    metric_group.add_metric(std::make_unique<G715_MaliFragShadedQd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment ZS Quads", "Fragment ZS Quads");
    metric_group.add_metric(std::make_unique<G715_MaliFragEZSTestQd>());
    metric_group.add_metric(std::make_unique<G715_MaliFragEZSKillQd>());
    metric_group.add_metric(std::make_unique<G715_MaliFragEZSUpdateQd>());
    metric_group.add_metric(std::make_unique<G715_MaliFragFPKKillQd>());
    metric_group.add_metric(std::make_unique<G715_MaliFragLZSKillQd>());
    metric_group.add_metric(std::make_unique<G715_MaliFragLZSTestQd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("ZS Unit Test Rate", "ZS Unit Test Rate");
    metric_group.add_metric(std::make_unique<G715_MaliFragEZSKillRate>());
    metric_group.add_metric(std::make_unique<G715_MaliFragEZSTestRate>());
    metric_group.add_metric(std::make_unique<G715_MaliFragEZSUpdateRate>());
    metric_group.add_metric(std::make_unique<G715_MaliFragOpaqueQdRate>());
    metric_group.add_metric(std::make_unique<G715_MaliFragFPKKillRate>());
    metric_group.add_metric(std::make_unique<G715_MaliFragLZSKillRate>());
    metric_group.add_metric(std::make_unique<G715_MaliFragLZSTestRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment FPK HSR Quads",
                                  "Fragment FPK HSR Quads");
    metric_group.add_metric(std::make_unique<G715_MaliFragTransparentQd>());
    metric_group.add_metric(std::make_unique<G715_MaliFragOpaqueQd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment Shading Rate",
                                  "Fragment Shading Rate");
    metric_group.add_metric(std::make_unique<G715_MaliFragShadRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment Workload Properties",
                                  "Fragment Workload Properties");
    metric_group.add_metric(std::make_unique<G715_MaliFragRastPartQdRate>());
    metric_group.add_metric(std::make_unique<G715_MaliFragTileKillRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core Unit Utilization",
                                  "Shader Core Unit Utilization");
    metric_group.add_metric(std::make_unique<G715_MaliALUUtil>());
    metric_group.add_metric(std::make_unique<G715_MaliLSUtil>());
    metric_group.add_metric(std::make_unique<G715_MaliVarUtil>());
    metric_group.add_metric(std::make_unique<G715_MaliTexUtil>());
    metric_group.add_metric(std::make_unique<G715_MaliRTUUtil>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Warps", "Shader Warps");
    metric_group.add_metric(std::make_unique<G715_MaliNonFragWarp>());
    metric_group.add_metric(std::make_unique<G715_MaliFragWarp>());
    metric_group.add_metric(std::make_unique<G715_MaliCoreFullWarp>());
    metric_group.add_metric(std::make_unique<G715_MaliCoreAllRegsWarp>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Threads", "Shader Threads");
    metric_group.add_metric(std::make_unique<G715_MaliNonFragThread>());
    metric_group.add_metric(std::make_unique<G715_MaliFragThread>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Workload Properties",
                                  "Shader Workload Properties");
    metric_group.add_metric(std::make_unique<G715_MaliCoreFragWarpOcc>());
    metric_group.add_metric(std::make_unique<G715_MaliCoreFullWarpRate>());
    metric_group.add_metric(std::make_unique<G715_MaliCoreAllRegsWarpRate>());
    metric_group.add_metric(std::make_unique<G715_MaliEngDivergedInstrRate>());
    metric_group.add_metric(std::make_unique<G715_MaliEngNarrowInstrRate>());
    metric_group.add_metric(std::make_unique<G715_MaliEngSWBlendRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("ALU Cycles", "ALU Cycles");
    metric_group.add_metric(std::make_unique<G715_MaliALUIssueCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("ALU Instructions", "ALU Instructions");
    metric_group.add_metric(std::make_unique<G715_MaliEngArithInstr>());
    metric_group.add_metric(std::make_unique<G715_MaliEngDivergedInstr>());
    metric_group.add_metric(std::make_unique<G715_MaliEngNarrowInstr>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Load/Store Unit Cycles",
                                  "Load/Store Unit Cycles");
    metric_group.add_metric(std::make_unique<G715_MaliLSIssueCy>());
    metric_group.add_metric(std::make_unique<G715_MaliLSRdCy>());
    metric_group.add_metric(std::make_unique<G715_MaliLSWrCy>());
    metric_group.add_metric(std::make_unique<G715_MaliLSAtomic>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Varying Unit Cycles", "Varying Unit Cycles");
    metric_group.add_metric(std::make_unique<G715_MaliVarIssueCy>());
    metric_group.add_metric(std::make_unique<G715_MaliVar16IssueCy>());
    metric_group.add_metric(std::make_unique<G715_MaliVar32IssueCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Requests",
                                  "Texture Unit Requests");
    metric_group.add_metric(std::make_unique<G715_MaliTexSample>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Quads", "Texture Unit Quads");
    metric_group.add_metric(std::make_unique<G715_MaliTexQuads>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Cycles", "Texture Unit Cycles");
    metric_group.add_metric(std::make_unique<G715_MaliTexIssueCy>());
    metric_group.add_metric(std::make_unique<G715_MaliTexFiltIssueCy>());
    metric_group.add_metric(std::make_unique<G715_MaliTexFullBiFiltCy>());
    metric_group.add_metric(std::make_unique<G715_MaliTexFullTriFiltCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Stall Cycles",
                                  "Texture Unit Stall Cycles");
    metric_group.add_metric(std::make_unique<G715_MaliTexDescStallCy>());
    metric_group.add_metric(std::make_unique<G715_MaliTexDataFetchStallCy>());
    metric_group.add_metric(std::make_unique<G715_MaliTexFiltStallCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Usage Rate",
                                  "Texture Unit Usage Rate");
    metric_group.add_metric(std::make_unique<G715_MaliTexFiltFullRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit CPI", "Texture Unit CPI");
    metric_group.add_metric(std::make_unique<G715_MaliTexCPI>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Utilization",
                                  "Texture Unit Utilization");
    metric_group.add_metric(std::make_unique<G715_MaliTexInBusUtil>());
    metric_group.add_metric(std::make_unique<G715_MaliTexOutBusUtil>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Ray Tracing Unit Cycles",
                                  "Ray Tracing Unit Cycles");
    metric_group.add_metric(std::make_unique<G715_MaliRTUIssueCy>());
    metric_group.add_metric(std::make_unique<G715_MaliRTUBoxIssueCy>());
    metric_group.add_metric(std::make_unique<G715_MaliRTUTriIssueCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Ray Tracing Unit Rays",
                                  "Ray Tracing Unit Rays");
    metric_group.add_metric(std::make_unique<G715_MaliRTURay>());
    metric_group.add_metric(std::make_unique<G715_MaliRTUFirstHitTerm>());
    metric_group.add_metric(std::make_unique<G715_MaliRTUMiss>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Ray Tracing Unit Triangle Tests",
                                  "Ray Tracing Unit Triangle Tests");
    metric_group.add_metric(std::make_unique<G715_MaliRTUTriBin1>());
    metric_group.add_metric(std::make_unique<G715_MaliRTUTriBin5>());
    metric_group.add_metric(std::make_unique<G715_MaliRTUTriBin9>());
    metric_group.add_metric(std::make_unique<G715_MaliRTUTriBin13>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Ray Tracing Unit Box Tests",
                                  "Ray Tracing Unit Box Tests");
    metric_group.add_metric(std::make_unique<G715_MaliRTUBoxBin1>());
    metric_group.add_metric(std::make_unique<G715_MaliRTUBoxBin5>());
    metric_group.add_metric(std::make_unique<G715_MaliRTUBoxBin9>());
    metric_group.add_metric(std::make_unique<G715_MaliRTUBoxBin13>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Ray Tracing Unit Box Workload",
                                  "Ray Tracing Unit Box Workload");
    metric_group.add_metric(std::make_unique<G715_MaliRTUBox>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Ray Tracing Unit Triangle Workload",
                                  "Ray Tracing Unit Triangle Workload");
    metric_group.add_metric(std::make_unique<G715_MaliRTUOpaqueHit>());
    metric_group.add_metric(std::make_unique<G715_MaliRTUNonOpaqueHit>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core L2 Read Bytes",
                                  "Shader Core L2 Read Bytes");
    metric_group.add_metric(std::make_unique<G715_MaliSCBusFFEL2RdBy>());
    metric_group.add_metric(std::make_unique<G715_MaliSCBusLSL2RdBy>());
    metric_group.add_metric(std::make_unique<G715_MaliSCBusTexL2RdBy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core External Read Bytes",
                                  "Shader Core External Read Bytes");
    metric_group.add_metric(std::make_unique<G715_MaliSCBusFFEExtRdBy>());
    metric_group.add_metric(std::make_unique<G715_MaliSCBusLSExtRdBy>());
    metric_group.add_metric(std::make_unique<G715_MaliSCBusTexExtRdBy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core L2 Write Bytes",
                                  "Shader Core L2 Write Bytes");
    metric_group.add_metric(std::make_unique<G715_MaliSCBusLSWrBy>());
    metric_group.add_metric(std::make_unique<G715_MaliSCBusTileWrBy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Load/Store Unit Bytes/Cycle",
                                  "Load/Store Unit Bytes/Cycle");
    metric_group.add_metric(std::make_unique<G715_MaliSCBusLSL2RdByPerRd>());
    metric_group.add_metric(std::make_unique<G715_MaliSCBusLSWrByPerWr>());
    metric_group.add_metric(std::make_unique<G715_MaliSCBusLSExtRdByPerRd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Bytes/Cycle",
                                  "Texture Unit Bytes/Cycle");
    metric_group.add_metric(std::make_unique<G715_MaliSCBusTexL2RdByPerRd>());
    metric_group.add_metric(std::make_unique<G715_MaliSCBusTexExtRdByPerRd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Tile Unit Bytes/Pixel",
                                  "Tile Unit Bytes/Pixel");
    metric_group.add_metric(std::make_unique<G715_MaliSCBusTileWrBPerPx>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Tiler Shading Requests",
                                  "Tiler Shading Requests");
    metric_group.add_metric(std::make_unique<G715_MaliGeomPosShadTask>());
    metric_group.add_metric(std::make_unique<G715_MaliGeomVarShadTask>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Vertex Cache Hit Rate",
                                  "Vertex Cache Hit Rate");
    metric_group.add_metric(std::make_unique<G715_MaliTilerVarCacheHitRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("L2 Cache Lookups", "L2 Cache Lookups");
    metric_group.add_metric(std::make_unique<G715_MaliL2CacheRdLookup>());
    metric_group.add_metric(std::make_unique<G715_MaliL2CacheWrLookup>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("L2 Cache Miss Rate", "L2 Cache Miss Rate");
    metric_group.add_metric(std::make_unique<G715_MaliL2CacheRdMissRate>());
    metric_group.add_metric(std::make_unique<G715_MaliL2CacheWrMissRate>());
    labels_.push_back(std::move(metric_group));
  }
}
