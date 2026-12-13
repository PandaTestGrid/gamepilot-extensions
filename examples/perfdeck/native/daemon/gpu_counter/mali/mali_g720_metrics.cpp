#include "mali_g720_metrics.h"

#include <utility>

G720_MaliGPUActiveCy::G720_MaliGPUActiveCy()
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

bool G720_MaliGPUActiveCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliGPUActiveCy, value);
}

G720_MaliGPUAnyQueueActiveCy::G720_MaliGPUAnyQueueActiveCy()
    : MaliMetricBase(
          "Any queue active",
          "This counter increments every clock cycle when any GPU command "
          "queue is active with work for the tiler or shader cores.",
          "cycles") {}

bool G720_MaliGPUAnyQueueActiveCy::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliGPUAnyQueueActiveCy, value);
}

G720_MaliCompQueueActiveCy::G720_MaliCompQueueActiveCy()
    : MaliMetricBase(
          "Compute queue active",
          "This expression increments every clock cycle when the command "
          "stream compute queue has at least one task issued for processing.",
          "cycles") {}

bool G720_MaliCompQueueActiveCy::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliCompQueueActiveCy, value);
}

G720_MaliBinningQueueActiveCy::G720_MaliBinningQueueActiveCy()
    : MaliMetricBase(
          "Binning phase queue active",
          "This expression increments every clock cycle when the command "
          "stream binning phase queue has at least one task issued for "
          "processing. The binning phase includes vertex position shading and "
          "primitive binning.",
          "cycles") {}

bool G720_MaliBinningQueueActiveCy::get_computed_value(double &value,
                                                       double timespan) {
  (void)timespan;
  return read_counter(MaliBinningQueueActiveCy, value);
}

G720_MaliMainQueueActiveCy::G720_MaliMainQueueActiveCy()
    : MaliMetricBase(
          "Main phase queue active",
          "This expression increments every clock cycle when the command "
          "stream main phase queue has at least one task issued for "
          "processing. The main phase includes any deferred vertex processing "
          "and all fragment shading.",
          "cycles") {}

bool G720_MaliMainQueueActiveCy::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliMainQueueActiveCy, value);
}

G720_MaliCompQueueUtil::G720_MaliCompQueueUtil()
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

bool G720_MaliCompQueueUtil::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliCompQueueUtil, value);
}

G720_MaliBinningQueueUtil::G720_MaliBinningQueueUtil()
    : MaliMetricBase(
          "Binning phase queue utilization",
          "This expression defines the binning phase queue utilization "
          "compared against the GPU active cycles. The binning phase includes "
          "vertex position shading, culling, and primitive binning. For GPU "
          "bound content, it is expected that the GPU queues process work in "
          "parallel. The dominant queue must be close to 100% utilized to get "
          "the best performance. If no queue is dominant, but the GPU is fully "
          "utilized, then a serialization or dependency problem might be "
          "preventing queue overlap.",
          "%") {}

bool G720_MaliBinningQueueUtil::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliBinningQueueUtil, value);
}

G720_MaliMainQueueUtil::G720_MaliMainQueueUtil()
    : MaliMetricBase(
          "Main phase queue utilization",
          "This expression defines the main phase queue utilization compared "
          "against the GPU active cycles. The main phase includes any deferred "
          "vertex processing and all fragment shading. For GPU bound content, "
          "it is expected that the GPU queues process work in parallel. The "
          "dominant queue must be close to 100% utilized to get the best "
          "performance. If no queue is dominant, but the GPU is fully "
          "utilized, then a serialization or dependency problem might be "
          "preventing queue overlap.",
          "%") {}

bool G720_MaliMainQueueUtil::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliMainQueueUtil, value);
}

G720_MaliExtBusRdBy::G720_MaliExtBusRdBy()
    : MaliMetricBase("Read bytes",
                     "This expression defines the total "
                     "output read bandwidth for the GPU.",
                     "bytes") {}

bool G720_MaliExtBusRdBy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdBy, value);
}

G720_MaliExtBusWrBy::G720_MaliExtBusWrBy()
    : MaliMetricBase("Write bytes",
                     "This expression defines the total "
                     "output write bandwidth for the GPU.",
                     "bytes") {}

bool G720_MaliExtBusWrBy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusWrBy, value);
}

G720_MaliExtBusRdBPS::G720_MaliExtBusRdBPS()
    : MaliMetricBase(
          "Read bandwidth",
          "This expression defines the total output read bandwidth for the "
          "GPU, measured in bytes per second.",
          "bytes/s") {}

bool G720_MaliExtBusRdBPS::get_computed_value(double &value, double timespan) {
  double read_bytes = 0.0;
  if (!read_counter(MaliExtBusRdBy, read_bytes)) {
    return false;
  }
  value = read_bytes / timespan;
  return true;
}

G720_MaliExtBusWrBPS::G720_MaliExtBusWrBPS()
    : MaliMetricBase(
          "Write bandwidth",
          "This expression defines the total output write bandwidth for the "
          "GPU, measured in bytes per second.",
          "bytes/s") {}

bool G720_MaliExtBusWrBPS::get_computed_value(double &value, double timespan) {
  double write_bytes = 0.0;
  if (!read_counter(MaliExtBusWrBy, write_bytes)) {
    return false;
  }
  value = write_bytes / timespan;
  return true;
}

G720_MaliExtBusRdStallRate::G720_MaliExtBusRdStallRate()
    : MaliMetricBase("Read stall rate",
                     "This expression defines the percentage of GPU cycles "
                     "with a memory stall on an external read transaction. "
                     "Stall rates can be reduced by reducing the size of "
                     "data resources, such as buffers or textures.",
                     "%") {}

bool G720_MaliExtBusRdStallRate::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdStallRate, value);
}

G720_MaliExtBusWrStallRate::G720_MaliExtBusWrStallRate()
    : MaliMetricBase(
          "Write stall rate",
          "This expression defines the percentage of GPU cycles with a memory "
          "stall on an external write transaction. Stall rates can be reduced "
          "by reducing geometry complexity, or the size of framebuffers in "
          "memory.",
          "%") {}

bool G720_MaliExtBusWrStallRate::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusWrStallRate, value);
}

G720_MaliExtBusRdLat0::G720_MaliExtBusRdLat0()
    : MaliMetricBase(
          "0-127 cycles",
          "This counter increments for every data beat that is returned "
          "between 0 and 127 cycles after the read transaction started. This "
          "latency is considered a fast access response speed.",
          "cycles") {}

bool G720_MaliExtBusRdLat0::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat0, value);
}

G720_MaliExtBusRdLat128::G720_MaliExtBusRdLat128()
    : MaliMetricBase(
          "128-191 cycles",
          "This counter increments for every data beat that is returned "
          "between 128 and 191 cycles after the read transaction started. This "
          "latency is considered a normal access response speed.",
          "cycles") {}

bool G720_MaliExtBusRdLat128::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat128, value);
}

G720_MaliExtBusRdLat192::G720_MaliExtBusRdLat192()
    : MaliMetricBase(
          "192-255 cycles",
          "This counter increments for every data beat that is returned "
          "between 192 and 255 cycles after the read transaction started. This "
          "latency is considered a normal access response speed.",
          "cycles") {}

bool G720_MaliExtBusRdLat192::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat192, value);
}

G720_MaliExtBusRdLat256::G720_MaliExtBusRdLat256()
    : MaliMetricBase(
          "256-319 cycles",
          "This counter increments for every data beat that is returned "
          "between 256 and 319 cycles after the read transaction started. This "
          "latency is considered a slow access response speed.",
          "cycles") {}

bool G720_MaliExtBusRdLat256::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat256, value);
}

G720_MaliExtBusRdLat320::G720_MaliExtBusRdLat320()
    : MaliMetricBase(
          "320-383 cycles",
          "This counter increments for every data beat that is returned "
          "between 320 and 383 cycles after the read transaction started. This "
          "latency is considered a slow access response speed.",
          "cycles") {}

bool G720_MaliExtBusRdLat320::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat320, value);
}

G720_MaliExtBusRdLat384::G720_MaliExtBusRdLat384()
    : MaliMetricBase(
          "384+ cycles",
          "This expression increments for every read beat that is returned at "
          "least 384 cycles after the transaction started. This latency is "
          "considered a very slow access response speed.",
          "cycles") {}

bool G720_MaliExtBusRdLat384::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliExtBusRdLat384, value);
}

G720_MaliGeomTotalPrim::G720_MaliGeomTotalPrim()
    : MaliMetricBase(
          "Input primitives",
          "This expression defines the total number of input primitives to the "
          "rendering process. High complexity geometry is one of the most "
          "expensive inputs to the GPU, because vertices are much larger than "
          "compressed texels. Optimize your geometry to minimize mesh "
          "complexity, using dynamic level-of-detail and normal maps to reduce "
          "the number of primitives required.",
          "") {}

bool G720_MaliGeomTotalPrim::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliGeomTotalPrim, value);
}

G720_MaliGeomVisiblePrim::G720_MaliGeomVisiblePrim()
    : MaliMetricBase(
          "Visible primitives",
          "This counter increments for every visible primitive that survives "
          "all culling stages. All fragments of the primitive might be "
          "occluded by other primitives closer to the camera, and so produce "
          "no visible output.",
          "") {}

bool G720_MaliGeomVisiblePrim::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliGeomVisiblePrim, value);
}

G720_MaliGeomTotalCullPrim::G720_MaliGeomTotalCullPrim()
    : MaliMetricBase(
          "Culled primitives",
          "This expression defines the number of primitives that were culled "
          "during the rendering process, for any reason. For efficient 3D "
          "content, it is expected that only 50% of primitives are visible "
          "because back-face culling is used to remove half of each model.",
          "") {}

bool G720_MaliGeomTotalCullPrim::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliGeomTotalCullPrim, value);
}

G720_MaliGeomFaceCullPrim::G720_MaliGeomFaceCullPrim()
    : MaliMetricBase(
          "Facing test culled primitives",
          "This counter increments for every primitive culled by the facing "
          "test. For an arbitrary 3D scene we would expect approximately half "
          "of the triangles to be back-facing. If you see a significantly "
          "lower percentage than this, check that the facing test is properly "
          "enabled.",
          "") {}

bool G720_MaliGeomFaceCullPrim::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliGeomFaceCullPrim, value);
}

G720_MaliGeomPlaneCullPrim::G720_MaliGeomPlaneCullPrim()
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

bool G720_MaliGeomPlaneCullPrim::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliGeomPlaneCullPrim, value);
}

G720_MaliGeomScissorCullPrim::G720_MaliGeomScissorCullPrim()
    : MaliMetricBase("Scissor test culled primitives",
                     "This counter increments for every primitive culled "
                     "by the scissor test.",
                     "") {}

bool G720_MaliGeomScissorCullPrim::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliGeomScissorCullPrim, value);
}

G720_MaliGeomSampleCullPrim::G720_MaliGeomSampleCullPrim()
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

bool G720_MaliGeomSampleCullPrim::get_computed_value(double &value,
                                                     double timespan) {
  (void)timespan;
  return read_counter(MaliGeomSampleCullPrim, value);
}

G720_MaliGeomVisibleRate::G720_MaliGeomVisibleRate()
    : MaliMetricBase(
          "Visible primitive rate",
          "This expression defines the percentage of primitives that are "
          "visible after culling. For efficient 3D content, it is expected "
          "that only 50% of primitives are visible because back-face culling "
          "is used to remove half of each model.",
          "%") {}

bool G720_MaliGeomVisibleRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliGeomVisibleRate, value);
}

G720_MaliGeomFaceCullRate::G720_MaliGeomFaceCullRate()
    : MaliMetricBase(
          "Facing culled primitive rate",
          "This expression defines the percentage of primitives entering the "
          "facing test that are culled by it. Back-facing triangles that are "
          "inside the frustum are culled by this stage. For efficient 3D "
          "content, it is expected that 50% of primitives are culled by the "
          "facing test. If you see a significantly lower percentage, check "
          "that the facing test is properly enabled.",
          "%") {}

bool G720_MaliGeomFaceCullRate::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliGeomFaceCullRate, value);
}

G720_MaliGeomPlaneCullRate::G720_MaliGeomPlaneCullRate()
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

bool G720_MaliGeomPlaneCullRate::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliGeomPlaneCullRate, value);
}

G720_MaliGeomScissorCullRate::G720_MaliGeomScissorCullRate()
    : MaliMetricBase(
          "Scissor culled primitive rate",
          "This expression defines the percentage of primitives entering the "
          "scissor test that are culled by it. Primitives outside of the "
          "active scissor region are killed by this stage.",
          "%") {}

bool G720_MaliGeomScissorCullRate::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliGeomScissorCullRate, value);
}

G720_MaliGeomSampleCullRate::G720_MaliGeomSampleCullRate()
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

bool G720_MaliGeomSampleCullRate::get_computed_value(double &value,
                                                     double timespan) {
  (void)timespan;
  return read_counter(MaliGeomSampleCullRate, value);
}

G720_MaliGeomPosShadThread::G720_MaliGeomPosShadThread()
    : MaliMetricBase("Position shading threads",
                     "This expression defines the number of position "
                     "shader thread invocations.",
                     "") {}

bool G720_MaliGeomPosShadThread::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliGeomPosShadThread, value);
}

G720_MaliGeomPosShadThreadPerPrim::G720_MaliGeomPosShadThreadPerPrim()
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

bool G720_MaliGeomPosShadThreadPerPrim::get_computed_value(double &value,
                                                           double timespan) {
  (void)timespan;
  return read_counter(MaliGeomPosShadThreadPerPrim, value);
}

G720_MaliGPUPix::G720_MaliGPUPix()
    : MaliMetricBase(
          "Pixels",
          "This expression defines the total number of pixels that are shaded "
          "by the GPU, including on-screen and off-screen render passes. This "
          "measure can be a slight overestimate because it assumes all pixels "
          "in each active 64 x 64 pixel region are shaded. If the rendered "
          "region does not align with 64 pixel aligned boundaries, then this "
          "metric includes pixels that are not actually shaded.",
          "") {}

bool G720_MaliGPUPix::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliGPUPix, value);
}

G720_MaliFragOverdraw::G720_MaliFragOverdraw()
    : MaliMetricBase(
          "Fragments/pixel",
          "This expression computes the number of fragments shaded per output "
          "pixel. GPU processing cost per pixel accumulates with the layer "
          "count. High overdraw can build up to a significant processing cost, "
          "especially when rendering to a high-resolution framebuffer. "
          "Minimize overdraw by rendering opaque objects front-to-back and "
          "minimizing use of blended transparent layers.",
          "") {}

bool G720_MaliFragOverdraw::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragOverdraw, value);
}

G720_MaliGPUCyPerPix::G720_MaliGPUCyPerPix()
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

bool G720_MaliGPUCyPerPix::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliGPUCyPerPix, value);
}

G720_MaliNonFragThroughputCy::G720_MaliNonFragThroughputCy()
    : MaliMetricBase(
          "Shader cycles/non-fragment thread",
          "This expression defines the average number of shader core cycles "
          "per non-fragment thread. This measurement captures the overall "
          "shader core throughput, not the shader processing cost. It will be "
          "impacted by cycles lost to stalls that could not be hidden by other "
          "processing. In addition, it will be impacted by any fragment "
          "workloads that are running concurrently in the shader core.",
          "") {}

bool G720_MaliNonFragThroughputCy::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragThroughputCy, value);
}

G720_MaliFragThroughputCy::G720_MaliFragThroughputCy()
    : MaliMetricBase(
          "Shader cycles/fragment thread",
          "This expression defines the average number of shader core cycles "
          "per fragment thread. This measurement captures the overall shader "
          "core throughput, not the shader processing cost. It will be "
          "impacted by cycles lost to stalls that could not be hidden by other "
          "processing. In addition, it will be impacted by any fragment "
          "workloads that are running concurrently in the shader core.",
          "") {}

bool G720_MaliFragThroughputCy::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliFragThroughputCy, value);
}

G720_MaliAnyActiveCy::G720_MaliAnyActiveCy()
    : MaliMetricBase(
          "Any workload active",
          "This counter increments every clock cycle when the shader core is "
          "processing any type of workload, irrespective of which queue the "
          "workload came from. This counter is particularly useful in high-end "
          "GPU configurations where it can indicate the shader core clock "
          "rate. This rate can be lower than the GPU top-level clock rate.",
          "cycles") {}

bool G720_MaliAnyActiveCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliAnyActiveCy, value);
}

G720_MaliCompOrBinningActiveCy::G720_MaliCompOrBinningActiveCy()
    : MaliMetricBase(
          "Compute or binning phase active",
          "This counter increments every clock cycle when the shader core is "
          "processing some compute or binning phase workload. Active "
          "processing includes any cycle that compute or binning work is "
          "queued in the fixed-function front-end or programmable core.",
          "cycles") {}

bool G720_MaliCompOrBinningActiveCy::get_computed_value(double &value,
                                                        double timespan) {
  (void)timespan;
  return read_counter(MaliCompOrBinningActiveCy, value);
}

G720_MaliMainActiveCy::G720_MaliMainActiveCy()
    : MaliMetricBase(
          "Main phase active",
          "This counter increments every clock cycle when the shader core is "
          "processing some main phase workload. Active processing includes any "
          "cycle that fragment work is running anywhere in the fixed-function "
          "front-end, fixed-function back-end, or programmable core.",
          "cycles") {}

bool G720_MaliMainActiveCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliMainActiveCy, value);
}

G720_MaliFragFPKActiveCy::G720_MaliFragFPKActiveCy()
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

bool G720_MaliFragFPKActiveCy::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragFPKActiveCy, value);
}

G720_MaliCoreActiveCy::G720_MaliCoreActiveCy()
    : MaliMetricBase(
          "Execution core active",
          "This counter increments every clock cycle when the shader core is "
          "processing at least one warp. Note that this counter does not "
          "provide detailed information about how the functional units are "
          "utilized inside the shader core, but simply gives an indication "
          "that something was running.",
          "cycles") {}

bool G720_MaliCoreActiveCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliCoreActiveCy, value);
}

G720_MaliCompOrBinningUtil::G720_MaliCompOrBinningUtil()
    : MaliMetricBase(
          "Compute or binning phase utilization",
          "This expression defines the percentage utilization of the shader "
          "core compute or binning phase path. This counter measures any cycle "
          "that a compute or binning phase workload is active in the "
          "fixed-function front-end or programmable core.",
          "%") {}

bool G720_MaliCompOrBinningUtil::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliCompOrBinningUtil, value);
}

G720_MaliMainUtil::G720_MaliMainUtil()
    : MaliMetricBase(
          "Main phase utilization",
          "This expression defines the percentage utilization of the shader "
          "core main phase path. This counter measures any cycle that a main "
          "phase workload is active in the fixed-function front-end, "
          "fixed-function back-end, or programmable core.",
          "%") {}

bool G720_MaliMainUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliMainUtil, value);
}

G720_MaliFragFPKBUtil::G720_MaliFragFPKBUtil()
    : MaliMetricBase(
          "Fragment pre-pipe buffer utilization",
          "This expression defines the percentage of cycles when the pre-pipe "
          "quad buffer contains at least one fragment quad. This buffer is "
          "located after early ZS but before the programmable core. During "
          "fragment shading this counter must be close to 100%. This indicates "
          "that the fragment front-end is able to keep up with the shader core "
          "shading rate. This counter commonly drops below 100% for three "
          "reasons:",
          "%") {}

bool G720_MaliFragFPKBUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragFPKBUtil, value);
}

G720_MaliCoreUtil::G720_MaliCoreUtil()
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

bool G720_MaliCoreUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliCoreUtil, value);
}

G720_MaliAnyUtil::G720_MaliAnyUtil()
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

bool G720_MaliAnyUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliAnyUtil, value);
}

G720_MaliFragRastPrim::G720_MaliFragRastPrim()
    : MaliMetricBase(
          "Rasterized primitives",
          "This counter increments for every primitive entering the "
          "rasterization unit for each tile shaded. This increments per tile, "
          "which means that a single primitive that spans multiple tiles is "
          "counted multiple times. If you want to know the total number of "
          "primitives in the scene refer to the Total input primitives "
          "expression.",
          "") {}

bool G720_MaliFragRastPrim::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragRastPrim, value);
}

G720_MaliFragRastQd::G720_MaliFragRastQd()
    : MaliMetricBase(
          "Rasterized fine quads",
          "This counter increments for every fine quad generated by the "
          "rasterization phase. A fine quad covers a 2x2 pixel screen region. "
          "The quads generated have at least some coverage based on the "
          "current sample pattern, but can subsequently be killed by early ZS "
          "testing or hidden surface removal before they are shaded.",
          "") {}

bool G720_MaliFragRastQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragRastQd, value);
}

G720_MaliFragRastPartQd::G720_MaliFragRastPartQd()
    : MaliMetricBase(
          "Partial rasterized fine quads",
          "This counter increments for every rasterized fine quad containing "
          "pixels that have no active sample points. Partial coverage occurs "
          "when any of sample points span the edge of a triangle. Note that a "
          "non-partial fine quad can become partial before shading if some "
          "samples fail early ZS testing. This change is not visible in this "
          "counter.",
          "") {}

bool G720_MaliFragRastPartQd::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliFragRastPartQd, value);
}

G720_MaliFragRastCoarseQd::G720_MaliFragRastCoarseQd()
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

bool G720_MaliFragRastCoarseQd::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliFragRastCoarseQd, value);
}

G720_MaliFragShadedQd::G720_MaliFragShadedQd()
    : MaliMetricBase(
          "Shaded coarse quads",
          "This expression defines the number of 2x2 fragment quads that are "
          "spawned as executing threads in the shader core. This expression is "
          "an approximation assuming that all spawned fragment warps contain a "
          "full set of quads. Comparing the total number of warps against the "
          "Full warps counter can indicate how close this approximation is.",
          "") {}

bool G720_MaliFragShadedQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragShadedQd, value);
}

G720_MaliFragEZSTestQd::G720_MaliFragEZSTestQd()
    : MaliMetricBase(
          "Early ZS tested quads",
          "This counter increments for every quad undergoing early depth and "
          "stencil testing. For maximum performance, this number must be close "
          "to the total number of input quads. We want as many of the input "
          "quads as possible to be subject to early ZS testing because early "
          "ZS testing is significantly more efficient than late ZS testing, "
          "which only kills threads after they have been shaded.",
          "") {}

bool G720_MaliFragEZSTestQd::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSTestQd, value);
}

G720_MaliFragEZSKillQd::G720_MaliFragEZSKillQd()
    : MaliMetricBase(
          "Early ZS killed quads",
          "This counter increments for every quad killed by early depth and "
          "stencil testing. Quads killed at this stage are killed before "
          "shading, so a high percentage here is not generally a performance "
          "problem. However, it can indicate an opportunity to use software "
          "culling techniques such as portal culling to avoid sending occluded "
          "geometry to the GPU.",
          "%") {}

bool G720_MaliFragEZSKillQd::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSKillQd, value);
}

G720_MaliFragEZSUpdateQd::G720_MaliFragEZSUpdateQd()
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

bool G720_MaliFragEZSUpdateQd::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSUpdateQd, value);
}

G720_MaliFragFPKKillQd::G720_MaliFragFPKKillQd()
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

bool G720_MaliFragFPKKillQd::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliFragFPKKillQd, value);
}

G720_MaliFragLZSKillQd::G720_MaliFragLZSKillQd()
    : MaliMetricBase("Late ZS killed quads",
                     "This counter increments for every quad killed by "
                     "late depth and stencil testing.",
                     "") {}

bool G720_MaliFragLZSKillQd::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliFragLZSKillQd, value);
}

G720_MaliFragLZSTestQd::G720_MaliFragLZSTestQd()
    : MaliMetricBase("Late ZS tested quads",
                     "This counter increments for every quad undergoing "
                     "late depth and stencil testing.",
                     "") {}

bool G720_MaliFragLZSTestQd::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliFragLZSTestQd, value);
}

G720_MaliFragEZSKillRate::G720_MaliFragEZSKillRate()
    : MaliMetricBase(
          "Early ZS kill rate",
          "This expression defines the percentage of rasterized quads that are "
          "killed by early depth and stencil testing. Quads killed at this "
          "stage are killed before shading, so a high percentage here is not "
          "generally a performance problem. However, it can indicate an "
          "opportunity to use software culling techniques such as portal "
          "culling to avoid sending occluded geometry to the GPU.",
          "%") {}

bool G720_MaliFragEZSKillRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSKillRate, value);
}

G720_MaliFragEZSTestRate::G720_MaliFragEZSTestRate()
    : MaliMetricBase(
          "Early ZS test rate",
          "This expression defines the percentage of rasterized quads that "
          "were subjected to early depth and stencil testing. To achieve the "
          "best early test rates, enable depth testing, and avoid draw calls "
          "with modifiable coverage or draw calls with fragment shader "
          "programs that write to their depth value.",
          "%") {}

bool G720_MaliFragEZSTestRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSTestRate, value);
}

G720_MaliFragEZSUpdateRate::G720_MaliFragEZSUpdateRate()
    : MaliMetricBase(
          "Early ZS update rate",
          "This expression defines the percentage of rasterized quads that "
          "update the framebuffer during early depth and stencil testing. To "
          "achieve the best early test rates, enable depth testing, and avoid "
          "draw calls with modifiable coverage or draw calls with fragment "
          "shader programs that write to their depth value.",
          "%") {}

bool G720_MaliFragEZSUpdateRate::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliFragEZSUpdateRate, value);
}

G720_MaliFragOpaqueQdRate::G720_MaliFragOpaqueQdRate()
    : MaliMetricBase("Occluding quad rate",
                     "This expression defines the percentage of rasterized "
                     "quads that survive early depth and stencil testing "
                     "that are valid hidden surface removal occluders.",
                     "%") {}

bool G720_MaliFragOpaqueQdRate::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliFragOpaqueQdRate, value);
}

G720_MaliFragFPKKillRate::G720_MaliFragFPKKillRate()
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

bool G720_MaliFragFPKKillRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragFPKKillRate, value);
}

G720_MaliFragLZSKillRate::G720_MaliFragLZSKillRate()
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

bool G720_MaliFragLZSKillRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragLZSKillRate, value);
}

G720_MaliFragLZSTestRate::G720_MaliFragLZSTestRate()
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

bool G720_MaliFragLZSTestRate::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliFragLZSTestRate, value);
}

G720_MaliFragTransparentQd::G720_MaliFragTransparentQd()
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

bool G720_MaliFragTransparentQd::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliFragTransparentQd, value);
}

G720_MaliFragOpaqueQd::G720_MaliFragOpaqueQd()
    : MaliMetricBase(
          "Occluding quads",
          "This counter increments for every quad that is a valid occluder for "
          "hidden surface removal. To be a candidate occluder, a quad must be "
          "guaranteed to be opaque and have fulled resolved at early ZS. Draw "
          "calls that use blending, shader discard, alpha-to-coverage, "
          "programmable depth, or programmable tile buffer access can not be "
          "occluders.",
          "") {}

bool G720_MaliFragOpaqueQd::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragOpaqueQd, value);
}

G720_MaliFragShadRate::G720_MaliFragShadRate()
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

bool G720_MaliFragShadRate::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragShadRate, value);
}

G720_MaliFragRastPartQdRate::G720_MaliFragRastPartQdRate()
    : MaliMetricBase(
          "Partial coverage rate",
          "This expression defines the percentage of fragment quads that "
          "contain samples with no coverage. A high percentage can indicate "
          "that the content has a high density of small triangles, which are "
          "expensive to process. To avoid this, use mesh level-of-detail "
          "algorithms to select simpler meshes as objects move further from "
          "the camera.",
          "%") {}

bool G720_MaliFragRastPartQdRate::get_computed_value(double &value,
                                                     double timespan) {
  (void)timespan;
  return read_counter(MaliFragRastPartQdRate, value);
}

G720_MaliFragTileKillRate::G720_MaliFragTileKillRate()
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

bool G720_MaliFragTileKillRate::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliFragTileKillRate, value);
}

G720_MaliALUUtil::G720_MaliALUUtil()
    : MaliMetricBase(
          "Arithmetic unit utilization",
          "This expression defines the percentage utilization of the "
          "arithmetic unit in the programmable core. The most effective "
          "technique for reducing arithmetic load is reducing the complexity "
          "of your shader programs. Using narrower 8 and 16-bit data types can "
          "also help, as it allows multiple operations to be processed in "
          "parallel.",
          "%") {}

bool G720_MaliALUUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliALUUtil, value);
}

G720_MaliLSUtil::G720_MaliLSUtil()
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

bool G720_MaliLSUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSUtil, value);
}

G720_MaliVarUtil::G720_MaliVarUtil()
    : MaliMetricBase(
          "Varying unit utilization",
          "This expression defines the percentage utilization of the varying "
          "unit. The most effective technique for reducing varying load is "
          "reducing the number of interpolated values read by the fragment "
          "shading. Increasing shader usage of 16-bit input variables also "
          "helps, as they can be interpolated as twice the speed of 32-bit "
          "variables.",
          "%") {}

bool G720_MaliVarUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliVarUtil, value);
}

G720_MaliTexUtil::G720_MaliTexUtil()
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

bool G720_MaliTexUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexUtil, value);
}

G720_MaliRTUUtil::G720_MaliRTUUtil()
    : MaliMetricBase(
          "Ray tracing unit utilization",
          "This expression defines the percentage utilization of the ray "
          "tracing unit. The most effective technique for reducing ray tracing "
          "load is reducing the amount of geometry in the acceleration "
          "structure, and ensuring that rays issued in each warp are spatially "
          "coherent.",
          "%") {}

bool G720_MaliRTUUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUUtil, value);
}

G720_MaliNonFragWarp::G720_MaliNonFragWarp()
    : MaliMetricBase(
          "Non-fragment warps",
          "This counter increments for every created non-fragment warp. For "
          "this GPU, a warp contains 16 threads. For compute shaders, to "
          "ensure full utilization of the warp capacity, work groups must be a "
          "multiple of warp size.",
          "") {}

bool G720_MaliNonFragWarp::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragWarp, value);
}

G720_MaliFragWarp::G720_MaliFragWarp()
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

bool G720_MaliFragWarp::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragWarp, value);
}

G720_MaliCoreFullWarp::G720_MaliCoreFullWarp()
    : MaliMetricBase(
          "Full warps",
          "This counter increments for every warp that has a full thread slot "
          "allocation. Note that allocated thread slots might not contain a "
          "running thread if the workload cannot fill the whole allocation. If "
          "many warps are not fully allocated then performance is reduced. "
          "Fully allocated warps are more likely if:",
          "") {}

bool G720_MaliCoreFullWarp::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliCoreFullWarp, value);
}

G720_MaliCoreAllRegsWarp::G720_MaliCoreAllRegsWarp()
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

bool G720_MaliCoreAllRegsWarp::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliCoreAllRegsWarp, value);
}

G720_MaliNonFragThread::G720_MaliNonFragThread()
    : MaliMetricBase(
          "Non-fragment threads",
          "This expression defines the number of non-fragment threads started. "
          "The expression is an approximation, based on the assumption that "
          "all warps are fully populated with threads. The Full warps counter "
          "can give some indication of warp occupancy.",
          "") {}

bool G720_MaliNonFragThread::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliNonFragThread, value);
}

G720_MaliFragThread::G720_MaliFragThread()
    : MaliMetricBase(
          "Fragment threads",
          "This expression defines the number of fragment threads started. "
          "This counter assumes all 4 lanes in a coarse quad are active, so "
          "this counter includes helper threads and idle thread slots if a "
          "coarse quad has partial coverage.",
          "threads") {}

bool G720_MaliFragThread::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliFragThread, value);
}

G720_MaliCoreFragWarpOcc::G720_MaliCoreFragWarpOcc()
    : MaliMetricBase(
          "Fragment warp occupancy",
          "This expression measures the thread occupancy of the fragment warps "
          "in percent. Threads are counted as active if they are part of a "
          "coarse quad, even if they have no sample coverage.",
          "%") {}

bool G720_MaliCoreFragWarpOcc::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliCoreFragWarpOcc, value);
}

G720_MaliCoreFullWarpRate::G720_MaliCoreFullWarpRate()
    : MaliMetricBase(
          "Full warp rate",
          "This expression defines the percentage of warps that have a full "
          "thread slot allocation. Note that allocated thread slots might not "
          "contain a running thread if the workload cannot fill the whole "
          "allocation. If a high percentage of warps are not fully allocated "
          "then performance is reduced. Fully allocated warps are more likely "
          "if:",
          "%") {}

bool G720_MaliCoreFullWarpRate::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliCoreFullWarpRate, value);
}

G720_MaliCoreAllRegsWarpRate::G720_MaliCoreAllRegsWarpRate()
    : MaliMetricBase(
          "All registers warp rate",
          "This expression defines the percentage of warps that use more than "
          "32 registers, requiring the full register allocation of 64 "
          "registers. Warps that require more than 32 registers halve the peak "
          "thread occupancy of the shader core, and can make shader "
          "performance more sensitive to cache misses and memory stalls.",
          "%") {}

bool G720_MaliCoreAllRegsWarpRate::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliCoreAllRegsWarpRate, value);
}

G720_MaliEngDivergedInstrRate::G720_MaliEngDivergedInstrRate()
    : MaliMetricBase(
          "Warp divergence rate",
          "This expression defines the percentage of instructions that have "
          "control flow divergence across the warp.",
          "%") {}

bool G720_MaliEngDivergedInstrRate::get_computed_value(double &value,
                                                       double timespan) {
  (void)timespan;
  return read_counter(MaliEngDivergedInstrRate, value);
}

G720_MaliEngNarrowInstrRate::G720_MaliEngNarrowInstrRate()
    : MaliMetricBase(
          "Narrow arithmetic rate",
          "This expression defines the percentage of arithmetic instructions "
          "that operate on 8/16-bit types. These are more energy efficient, "
          "and require fewer registers for variable storage, than 32-bit "
          "operations.",
          "%") {}

bool G720_MaliEngNarrowInstrRate::get_computed_value(double &value,
                                                     double timespan) {
  (void)timespan;
  return read_counter(MaliEngNarrowInstrRate, value);
}

G720_MaliEngSWBlendRate::G720_MaliEngSWBlendRate()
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

bool G720_MaliEngSWBlendRate::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliEngSWBlendRate, value);
}

G720_MaliALUIssueCy::G720_MaliALUIssueCy()
    : MaliMetricBase("Arithmetic unit issues",
                     "This expression defines the number of cycles that "
                     "the arithmetic unit was busy processing work.",
                     "") {}

bool G720_MaliALUIssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliALUIssueCy, value);
}

G720_MaliEngArithInstr::G720_MaliEngArithInstr()
    : MaliMetricBase(
          "Executed instructions",
          "This expression defines the number of total instructions issued to "
          "any of the arithmetic pipe types.",
          "") {}

bool G720_MaliEngArithInstr::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliEngArithInstr, value);
}

G720_MaliEngDivergedInstr::G720_MaliEngDivergedInstr()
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

bool G720_MaliEngDivergedInstr::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliEngDivergedInstr, value);
}

G720_MaliEngNarrowInstr::G720_MaliEngNarrowInstr()
    : MaliMetricBase("Narrow instructions",
                     "This counter increments for every instruction that "
                     "does 16-bit or narrower calculations.",
                     "") {}

bool G720_MaliEngNarrowInstr::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliEngNarrowInstr, value);
}

G720_MaliLSIssueCy::G720_MaliLSIssueCy()
    : MaliMetricBase(
          "Load/store unit issues",
          "This expression defines the total number of load/store cache access "
          "cycles. This counter ignores secondary effects such as cache "
          "misses, so provides the minimum possible cycle usage.",
          "") {}

bool G720_MaliLSIssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSIssueCy, value);
}

G720_MaliLSRdCy::G720_MaliLSRdCy()
    : MaliMetricBase("Reads",
                     "This expression defines the total number of "
                     "load/store read cycles.",
                     "cycles") {}

bool G720_MaliLSRdCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSRdCy, value);
}

G720_MaliLSWrCy::G720_MaliLSWrCy()
    : MaliMetricBase("Writes",
                     "This expression defines the total number "
                     "of load/store write cycles.",
                     "cycles") {}

bool G720_MaliLSWrCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSWrCy, value);
}

G720_MaliLSAtomic::G720_MaliLSAtomic()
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

bool G720_MaliLSAtomic::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliLSAtomic, value);
}

G720_MaliVarIssueCy::G720_MaliVarIssueCy()
    : MaliMetricBase(
          "Varying unit issues",
          "This expression defines the total number of cycles when the varying "
          "interpolator is issuing operations.",
          "cycles") {}

bool G720_MaliVarIssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliVarIssueCy, value);
}

G720_MaliVar16IssueCy::G720_MaliVar16IssueCy()
    : MaliMetricBase("16-bit interpolation issues",
                     "This counter increments for every 16-bit "
                     "interpolation cycle processed by the varying unit.",
                     "cycles") {}

bool G720_MaliVar16IssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliVar16IssueCy, value);
}

G720_MaliVar32IssueCy::G720_MaliVar32IssueCy()
    : MaliMetricBase(
          "32-bit interpolation issues",
          "This counter increments for every 32-bit interpolation cycle "
          "processed by the varying unit. 32-bit interpolation is half the "
          "performance of 16-bit interpolation, so if content is varying bound "
          "consider reducing precision of varying inputs to fragment "
          "shaders.",
          "cycles") {}

bool G720_MaliVar32IssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliVar32IssueCy, value);
}

G720_MaliTexSample::G720_MaliTexSample()
    : MaliMetricBase(
          "Texture samples",
          "This expression defines the number of texture samples made.", "") {}

bool G720_MaliTexSample::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexSample, value);
}

G720_MaliTexQuads::G720_MaliTexQuads()
    : MaliMetricBase("Texture requests",
                     "This counter increments for every quad-width texture "
                     "operation processed by the texture unit.",
                     "") {}

bool G720_MaliTexQuads::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexQuads, value);
}

G720_MaliTexIssueCy::G720_MaliTexIssueCy()
    : MaliMetricBase("Texture unit issues",
                     "This expression measures the number of cycles the "
                     "texture unit was busy processing work.",
                     "cycles") {}

bool G720_MaliTexIssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexIssueCy, value);
}

G720_MaliTexFiltIssueCy::G720_MaliTexFiltIssueCy()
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

bool G720_MaliTexFiltIssueCy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliTexFiltIssueCy, value);
}

G720_MaliTexDescStallCy::G720_MaliTexDescStallCy()
    : MaliMetricBase(
          "Descriptor stalls",
          "This counter increments for every clock cycle a quad is stalled on "
          "texture descriptor fetch. This might not correspond to a stall "
          "cycle in the filtering unit if there is enough work already "
          "buffered after the descriptor fetcher to hide the stall.",
          "cycles") {}

bool G720_MaliTexDescStallCy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliTexDescStallCy, value);
}

G720_MaliTexDataFetchStallCy::G720_MaliTexDataFetchStallCy()
    : MaliMetricBase(
          "Fetch queue stalls",
          "This counter increments for every clock cycle a quad is stalled on "
          "entering texture fetch because the fetch queue is full. This might "
          "not correspond to a stall cycle in the filtering unit if there is "
          "enough work already buffered to hide the stall.",
          "cycles") {}

bool G720_MaliTexDataFetchStallCy::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliTexDataFetchStallCy, value);
}

G720_MaliTexFiltStallCy::G720_MaliTexFiltStallCy()
    : MaliMetricBase(
          "Filtering unit stalls",
          "This counter increments for every clock cycle the filtering unit is "
          "idle and there is at least one quad present in the texture data "
          "fetch queue. A high stall rate here can be indicative of content "
          "which is failing to make good use of the texture cache. For "
          "example, under-sampling from a high resolution texture.",
          "cycles") {}

bool G720_MaliTexFiltStallCy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliTexFiltStallCy, value);
}

G720_MaliTexCPI::G720_MaliTexCPI()
    : MaliMetricBase(
          "Texture CPI",
          "This expression defines the average number of texture filtering "
          "cycles per instruction. For texture-limited content that has a CPI "
          "higher than the optimal throughout of this core (8 samples per "
          "cycle), consider using simpler texture filters. See Texture unit "
          "issue cycles for details of the expected performance for different "
          "types of operation.",
          "") {}

bool G720_MaliTexCPI::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexCPI, value);
}

G720_MaliTexInBusUtil::G720_MaliTexInBusUtil()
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

bool G720_MaliTexInBusUtil::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliTexInBusUtil, value);
}

G720_MaliTexOutBusUtil::G720_MaliTexOutBusUtil()
    : MaliMetricBase(
          "Output bus utilization",
          "This expression defines the percentage load on the texture message "
          "output bus. If bus utilization is higher than the filtering unit "
          "utilization, your content might be limited by texture result "
          "return. Requests that require higher precision sampler return type "
          "place a higher load on the bus, so it is recommended to use a "
          "16-bit sampler precision whenever possible.",
          "%") {}

bool G720_MaliTexOutBusUtil::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliTexOutBusUtil, value);
}

G720_MaliRTUIssueCy::G720_MaliRTUIssueCy()
    : MaliMetricBase(
          "Ray tracing issues",
          "This expression defines the total number of cycles when the ray "
          "tracing unit was issuing work to a functional unit.",
          "cycles") {}

bool G720_MaliRTUIssueCy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUIssueCy, value);
}

G720_MaliRTUBoxIssueCy::G720_MaliRTUBoxIssueCy()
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

bool G720_MaliRTUBoxIssueCy::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliRTUBoxIssueCy, value);
}

G720_MaliRTUTriIssueCy::G720_MaliRTUTriIssueCy()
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

bool G720_MaliRTUTriIssueCy::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliRTUTriIssueCy, value);
}

G720_MaliRTURay::G720_MaliRTURay()
    : MaliMetricBase(
          "Started rays",
          "This counter increments for every ray that is started and tested "
          "against the root node in the acceleration structure.",
          "") {}

bool G720_MaliRTURay::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTURay, value);
}

G720_MaliRTUFirstHitTerm::G720_MaliRTUFirstHitTerm()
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

bool G720_MaliRTUFirstHitTerm::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliRTUFirstHitTerm, value);
}

G720_MaliRTUMiss::G720_MaliRTUMiss()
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

bool G720_MaliRTUMiss::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUMiss, value);
}

G720_MaliRTUTriBin1::G720_MaliRTUTriBin1()
    : MaliMetricBase(
          "Nodes with 1-4 rays",
          "This count increments for every triangle node tested when there are "
          "between 1 and 4 active rays in the warp. A high percentage of tests "
          "with low warp occupancy can indicate an issue with ray coherency. "
          "Try to group rays with similar origin, direction, and range "
          "together.",
          "") {}

bool G720_MaliRTUTriBin1::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUTriBin1, value);
}

G720_MaliRTUTriBin5::G720_MaliRTUTriBin5()
    : MaliMetricBase(
          "Nodes with 5-8 rays",
          "This count increments for every triangle node tested when there are "
          "between 5 and 8 active rays in the warp. A high percentage of tests "
          "with low warp occupancy can indicate an issue with ray coherency. "
          "Try to group rays with similar origin, direction, and range "
          "together.",
          "") {}

bool G720_MaliRTUTriBin5::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUTriBin5, value);
}

G720_MaliRTUTriBin9::G720_MaliRTUTriBin9()
    : MaliMetricBase(
          "Nodes with 9-12 rays",
          "This count increments for every triangle node tested when there are "
          "between 9 and 12 active rays in the warp. A high percentage of "
          "tests with low warp occupancy can indicate an issue with ray "
          "coherency. Try to group rays with similar origin, direction, and "
          "range together.",
          "") {}

bool G720_MaliRTUTriBin9::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUTriBin9, value);
}

G720_MaliRTUTriBin13::G720_MaliRTUTriBin13()
    : MaliMetricBase(
          "Nodes with 13-16 rays",
          "This count increments for every triangle node tested when there are "
          "between 13 and 16 active rays in the warp.",
          "") {}

bool G720_MaliRTUTriBin13::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUTriBin13, value);
}

G720_MaliRTUBoxBin1::G720_MaliRTUBoxBin1()
    : MaliMetricBase(
          "Nodes with 1-4 rays",
          "This count increments for every acceleration structure box node "
          "tested when there are between 1 and 4 active rays in the warp. A "
          "high percentage of tests with low warp occupancy can indicate an "
          "issue with ray coherency. Try to group rays with similar origin, "
          "direction, and range together.",
          "") {}

bool G720_MaliRTUBoxBin1::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUBoxBin1, value);
}

G720_MaliRTUBoxBin5::G720_MaliRTUBoxBin5()
    : MaliMetricBase(
          "Nodes with 5-8 rays",
          "This count increments for every acceleration structure box node "
          "tested when there are between 5 and 8 active rays in the warp. A "
          "high percentage of tests with low warp occupancy can indicate an "
          "issue with ray coherency. Try to group rays with similar origin, "
          "direction, and range together.",
          "") {}

bool G720_MaliRTUBoxBin5::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUBoxBin5, value);
}

G720_MaliRTUBoxBin9::G720_MaliRTUBoxBin9()
    : MaliMetricBase(
          "Nodes with 9-12 rays",
          "This count increments for every acceleration structure box node "
          "tested when there are between 9 and 12 active rays in the warp. A "
          "high percentage of tests with low warp occupancy can indicate an "
          "issue with ray coherency. Try to group rays with similar origin, "
          "direction, and range together.",
          "") {}

bool G720_MaliRTUBoxBin9::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUBoxBin9, value);
}

G720_MaliRTUBoxBin13::G720_MaliRTUBoxBin13()
    : MaliMetricBase(
          "Nodes with 13-16 rays",
          "This count increments for every acceleration structure box node "
          "tested when there are between 13 and 16 active rays in the warp.",
          "") {}

bool G720_MaliRTUBoxBin13::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUBoxBin13, value);
}

G720_MaliRTUBox::G720_MaliRTUBox()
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

bool G720_MaliRTUBox::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUBox, value);
}

G720_MaliRTUOpaqueHit::G720_MaliRTUOpaqueHit()
    : MaliMetricBase("Opaque triangle hits",
                     "This counter increments for every ray intersection "
                     "with an opaque triangle.",
                     "") {}

bool G720_MaliRTUOpaqueHit::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliRTUOpaqueHit, value);
}

G720_MaliRTUNonOpaqueHit::G720_MaliRTUNonOpaqueHit()
    : MaliMetricBase(
          "Non-opaque triangle hits",
          "This counter increments for every ray intersection with a "
          "non-opaque triangle. Non-opaque triangles are more expensive to "
          "process than opaque triangles, so Arm recommends using opaque "
          "triangles in acceleration structures.",
          "") {}

bool G720_MaliRTUNonOpaqueHit::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliRTUNonOpaqueHit, value);
}

G720_MaliSCBusFFEL2RdBy::G720_MaliSCBusFFEL2RdBy()
    : MaliMetricBase(
          "Fragment front-end bytes",
          "This expression defines the total number of bytes read from the L2 "
          "memory system by the fragment front-end.",
          "bytes") {}

bool G720_MaliSCBusFFEL2RdBy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusFFEL2RdBy, value);
}

G720_MaliSCBusLSL2RdBy::G720_MaliSCBusLSL2RdBy()
    : MaliMetricBase(
          "Load/store unit bytes",
          "This expression defines the total number of bytes read from the L2 "
          "memory system by the load/store unit.",
          "bytes") {}

bool G720_MaliSCBusLSL2RdBy::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSL2RdBy, value);
}

G720_MaliSCBusTexL2RdBy::G720_MaliSCBusTexL2RdBy()
    : MaliMetricBase(
          "Texture unit bytes",
          "This expression defines the total number of bytes read from the L2 "
          "memory system by the texture unit.",
          "bytes") {}

bool G720_MaliSCBusTexL2RdBy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTexL2RdBy, value);
}

G720_MaliSCBusFFEExtRdBy::G720_MaliSCBusFFEExtRdBy()
    : MaliMetricBase(
          "Fragment front-end bytes",
          "This expression defines the total number of bytes read from the "
          "external memory system by the fragment front-end.",
          "bytes") {}

bool G720_MaliSCBusFFEExtRdBy::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusFFEExtRdBy, value);
}

G720_MaliSCBusLSExtRdBy::G720_MaliSCBusLSExtRdBy()
    : MaliMetricBase(
          "Load/store unit bytes",
          "This expression defines the total number of bytes read from the "
          "external memory system by the load/store unit.",
          "bytes") {}

bool G720_MaliSCBusLSExtRdBy::get_computed_value(double &value,
                                                 double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSExtRdBy, value);
}

G720_MaliSCBusTexExtRdBy::G720_MaliSCBusTexExtRdBy()
    : MaliMetricBase(
          "Texture unit bytes",
          "This expression defines the total number of bytes read from the "
          "external memory system by the texture unit.",
          "bytes") {}

bool G720_MaliSCBusTexExtRdBy::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTexExtRdBy, value);
}

G720_MaliSCBusLSWrBy::G720_MaliSCBusLSWrBy()
    : MaliMetricBase(
          "Load/store unit bytes",
          "This expression defines the total number of bytes written to the L2 "
          "memory system by the load/store unit.",
          "bytes") {}

bool G720_MaliSCBusLSWrBy::get_computed_value(double &value, double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSWrBy, value);
}

G720_MaliSCBusTileWrBy::G720_MaliSCBusTileWrBy()
    : MaliMetricBase(
          "Tile unit bytes",
          "This expression defines the total number of bytes written to the L2 "
          "memory system by the tile write-back unit.",
          "bytes") {}

bool G720_MaliSCBusTileWrBy::get_computed_value(double &value,
                                                double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTileWrBy, value);
}

G720_MaliSCBusLSL2RdByPerRd::G720_MaliSCBusLSL2RdByPerRd()
    : MaliMetricBase(
          "L2 read bytes/cy",
          "This expression defines the average number of bytes read from the "
          "L2 memory system by the load/store unit per read cycle. This metric "
          "gives some idea how effectively data is being cached in the L1 "
          "load/store cache. If more bytes are being requested per access than "
          "you would expect for the data layout you are using, review your "
          "data layout and access patterns.",
          "") {}

bool G720_MaliSCBusLSL2RdByPerRd::get_computed_value(double &value,
                                                     double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSL2RdByPerRd, value);
}

G720_MaliSCBusLSWrByPerWr::G720_MaliSCBusLSWrByPerWr()
    : MaliMetricBase(
          "L2 write bytes/cy",
          "This expression defines the average number of bytes written to the "
          "L2 memory system by the load/store unit per write cycle. If more "
          "bytes are being written per access than you would expect for the "
          "data layout you are using, review your data layout and access "
          "patterns to improve cache locality.",
          "") {}

bool G720_MaliSCBusLSWrByPerWr::get_computed_value(double &value,
                                                   double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSWrByPerWr, value);
}

G720_MaliSCBusLSExtRdByPerRd::G720_MaliSCBusLSExtRdByPerRd()
    : MaliMetricBase(
          "External read bytes/cy",
          "This expression defines the average number of bytes read from the "
          "external memory system by the load/store unit per read cycle. This "
          "metric indicates how effectively data is being cached in the L2 "
          "cache. If more bytes are being requested per access than you would "
          "expect for the data layout you are using, review your data layout "
          "and access patterns.",
          "") {}

bool G720_MaliSCBusLSExtRdByPerRd::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusLSExtRdByPerRd, value);
}

G720_MaliSCBusTexL2RdByPerRd::G720_MaliSCBusTexL2RdByPerRd()
    : MaliMetricBase(
          "L2 read bytes/cy",
          "This expression defines the average number of bytes read from the "
          "L2 memory system by the texture unit per filtering cycle. This "
          "metric indicates how effectively textures are being cached in the "
          "L1 texture cache. If more bytes are being requested per access than "
          "you would expect for the format you are using, review your texture "
          "settings. Arm recommends:",
          "") {}

bool G720_MaliSCBusTexL2RdByPerRd::get_computed_value(double &value,
                                                      double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTexL2RdByPerRd, value);
}

G720_MaliSCBusTexExtRdByPerRd::G720_MaliSCBusTexExtRdByPerRd()
    : MaliMetricBase(
          "External read bytes/cy",
          "This expression defines the average number of bytes read from the "
          "external memory system by the texture unit per filtering cycle. "
          "This metric indicates how effectively textures are being cached in "
          "the L2 cache. If more bytes are being requested per access than you "
          "would expect for the format you are using, review your texture "
          "settings. Arm recommends:",
          "") {}

bool G720_MaliSCBusTexExtRdByPerRd::get_computed_value(double &value,
                                                       double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTexExtRdByPerRd, value);
}

G720_MaliSCBusTileWrBPerPx::G720_MaliSCBusTileWrBPerPx()
    : MaliMetricBase(
          "External write bytes/px",
          "This expression defines the average number of bytes written to the "
          "L2 memory system by the tile unit per output pixel. If more bytes "
          "are being written per pixel than expected, Arm recommends:",
          "") {}

bool G720_MaliSCBusTileWrBPerPx::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliSCBusTileWrBPerPx, value);
}

G720_MaliL2CacheRdLookup::G720_MaliL2CacheRdLookup()
    : MaliMetricBase(
          "Read lookups",
          "This counter increments for every L2 cache read lookup made.", "") {}

bool G720_MaliL2CacheRdLookup::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliL2CacheRdLookup, value);
}

G720_MaliL2CacheWrLookup::G720_MaliL2CacheWrLookup()
    : MaliMetricBase(
          "Write lookups",
          "This counter increments for every L2 cache write lookup made.", "") {
}

bool G720_MaliL2CacheWrLookup::get_computed_value(double &value,
                                                  double timespan) {
  (void)timespan;
  return read_counter(MaliL2CacheWrLookup, value);
}

G720_MaliL2CacheRdMissRate::G720_MaliL2CacheRdMissRate()
    : MaliMetricBase("Read miss rate",
                     "This expression defines the percentage of internal "
                     "L2 cache reads that result in an external read.",
                     "%") {}

bool G720_MaliL2CacheRdMissRate::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliL2CacheRdMissRate, value);
}

G720_MaliL2CacheWrMissRate::G720_MaliL2CacheWrMissRate()
    : MaliMetricBase("Write miss rate",
                     "This expression defines the percentage of internal "
                     "L2 cache writes that result in an external write.",
                     "%") {}

bool G720_MaliL2CacheWrMissRate::get_computed_value(double &value,
                                                    double timespan) {
  (void)timespan;
  return read_counter(MaliL2CacheWrMissRate, value);
}

G720Metrics::G720Metrics() {
  {
    MaliMetricsLabel metric_group("GPU Cycles", "GPU Cycles");
    metric_group.add_metric(std::make_unique<G720_MaliGPUActiveCy>());
    metric_group.add_metric(std::make_unique<G720_MaliGPUAnyQueueActiveCy>());
    metric_group.add_metric(std::make_unique<G720_MaliCompQueueActiveCy>());
    metric_group.add_metric(std::make_unique<G720_MaliBinningQueueActiveCy>());
    metric_group.add_metric(std::make_unique<G720_MaliMainQueueActiveCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("GPU Utilization", "GPU Utilization");
    metric_group.add_metric(std::make_unique<G720_MaliCompQueueUtil>());
    metric_group.add_metric(std::make_unique<G720_MaliBinningQueueUtil>());
    metric_group.add_metric(std::make_unique<G720_MaliMainQueueUtil>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("External Bus Bytes", "External Bus Bytes");
    metric_group.add_metric(std::make_unique<G720_MaliExtBusRdBy>());
    metric_group.add_metric(std::make_unique<G720_MaliExtBusWrBy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("External Bus Bandwidth",
                                  "External Bus Bandwidth");
    metric_group.add_metric(std::make_unique<G720_MaliExtBusRdBPS>());
    metric_group.add_metric(std::make_unique<G720_MaliExtBusWrBPS>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("External Bus Stall Rate",
                                  "External Bus Stall Rate");
    metric_group.add_metric(std::make_unique<G720_MaliExtBusRdStallRate>());
    metric_group.add_metric(std::make_unique<G720_MaliExtBusWrStallRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("External Bus Read Latency",
                                  "External Bus Read Latency");
    metric_group.add_metric(std::make_unique<G720_MaliExtBusRdLat0>());
    metric_group.add_metric(std::make_unique<G720_MaliExtBusRdLat128>());
    metric_group.add_metric(std::make_unique<G720_MaliExtBusRdLat192>());
    metric_group.add_metric(std::make_unique<G720_MaliExtBusRdLat256>());
    metric_group.add_metric(std::make_unique<G720_MaliExtBusRdLat320>());
    metric_group.add_metric(std::make_unique<G720_MaliExtBusRdLat384>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Input Primitives", "Input Primitives");
    metric_group.add_metric(std::make_unique<G720_MaliGeomTotalPrim>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Primitive Culling", "Primitive Culling");
    metric_group.add_metric(std::make_unique<G720_MaliGeomVisiblePrim>());
    metric_group.add_metric(std::make_unique<G720_MaliGeomTotalCullPrim>());
    metric_group.add_metric(std::make_unique<G720_MaliGeomFaceCullPrim>());
    metric_group.add_metric(std::make_unique<G720_MaliGeomPlaneCullPrim>());
    metric_group.add_metric(std::make_unique<G720_MaliGeomScissorCullPrim>());
    metric_group.add_metric(std::make_unique<G720_MaliGeomSampleCullPrim>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Primitive Culling Rate",
                                  "Primitive Culling Rate");
    metric_group.add_metric(std::make_unique<G720_MaliGeomVisibleRate>());
    metric_group.add_metric(std::make_unique<G720_MaliGeomFaceCullRate>());
    metric_group.add_metric(std::make_unique<G720_MaliGeomPlaneCullRate>());
    metric_group.add_metric(std::make_unique<G720_MaliGeomScissorCullRate>());
    metric_group.add_metric(std::make_unique<G720_MaliGeomSampleCullRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Geometry Threads", "Geometry Threads");
    metric_group.add_metric(std::make_unique<G720_MaliGeomPosShadThread>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Geometry Efficiency", "Geometry Efficiency");
    metric_group.add_metric(
        std::make_unique<G720_MaliGeomPosShadThreadPerPrim>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Output pixels", "Output pixels");
    metric_group.add_metric(std::make_unique<G720_MaliGPUPix>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Overdraw", "Overdraw");
    metric_group.add_metric(std::make_unique<G720_MaliFragOverdraw>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Average Workload Cost",
                                  "Average Workload Cost");
    metric_group.add_metric(std::make_unique<G720_MaliGPUCyPerPix>());
    metric_group.add_metric(std::make_unique<G720_MaliNonFragThroughputCy>());
    metric_group.add_metric(std::make_unique<G720_MaliFragThroughputCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core Cycles", "Shader Core Cycles");
    metric_group.add_metric(std::make_unique<G720_MaliAnyActiveCy>());
    metric_group.add_metric(std::make_unique<G720_MaliCompOrBinningActiveCy>());
    metric_group.add_metric(std::make_unique<G720_MaliMainActiveCy>());
    metric_group.add_metric(std::make_unique<G720_MaliFragFPKActiveCy>());
    metric_group.add_metric(std::make_unique<G720_MaliCoreActiveCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core Utilization",
                                  "Shader Core Utilization");
    metric_group.add_metric(std::make_unique<G720_MaliCompOrBinningUtil>());
    metric_group.add_metric(std::make_unique<G720_MaliMainUtil>());
    metric_group.add_metric(std::make_unique<G720_MaliFragFPKBUtil>());
    metric_group.add_metric(std::make_unique<G720_MaliCoreUtil>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Clock Ratio", "Shader Clock Ratio");
    metric_group.add_metric(std::make_unique<G720_MaliAnyUtil>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment Primitives", "Fragment Primitives");
    metric_group.add_metric(std::make_unique<G720_MaliFragRastPrim>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment Quads", "Fragment Quads");
    metric_group.add_metric(std::make_unique<G720_MaliFragRastQd>());
    metric_group.add_metric(std::make_unique<G720_MaliFragRastPartQd>());
    metric_group.add_metric(std::make_unique<G720_MaliFragRastCoarseQd>());
    metric_group.add_metric(std::make_unique<G720_MaliFragShadedQd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment ZS Quads", "Fragment ZS Quads");
    metric_group.add_metric(std::make_unique<G720_MaliFragEZSTestQd>());
    metric_group.add_metric(std::make_unique<G720_MaliFragEZSKillQd>());
    metric_group.add_metric(std::make_unique<G720_MaliFragEZSUpdateQd>());
    metric_group.add_metric(std::make_unique<G720_MaliFragFPKKillQd>());
    metric_group.add_metric(std::make_unique<G720_MaliFragLZSKillQd>());
    metric_group.add_metric(std::make_unique<G720_MaliFragLZSTestQd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("ZS Unit Test Rate", "ZS Unit Test Rate");
    metric_group.add_metric(std::make_unique<G720_MaliFragEZSKillRate>());
    metric_group.add_metric(std::make_unique<G720_MaliFragEZSTestRate>());
    metric_group.add_metric(std::make_unique<G720_MaliFragEZSUpdateRate>());
    metric_group.add_metric(std::make_unique<G720_MaliFragOpaqueQdRate>());
    metric_group.add_metric(std::make_unique<G720_MaliFragFPKKillRate>());
    metric_group.add_metric(std::make_unique<G720_MaliFragLZSKillRate>());
    metric_group.add_metric(std::make_unique<G720_MaliFragLZSTestRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment FPK HSR Quads",
                                  "Fragment FPK HSR Quads");
    metric_group.add_metric(std::make_unique<G720_MaliFragTransparentQd>());
    metric_group.add_metric(std::make_unique<G720_MaliFragOpaqueQd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment Shading Rate",
                                  "Fragment Shading Rate");
    metric_group.add_metric(std::make_unique<G720_MaliFragShadRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Fragment Workload Properties",
                                  "Fragment Workload Properties");
    metric_group.add_metric(std::make_unique<G720_MaliFragRastPartQdRate>());
    metric_group.add_metric(std::make_unique<G720_MaliFragTileKillRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core Unit Utilization",
                                  "Shader Core Unit Utilization");
    metric_group.add_metric(std::make_unique<G720_MaliALUUtil>());
    metric_group.add_metric(std::make_unique<G720_MaliLSUtil>());
    metric_group.add_metric(std::make_unique<G720_MaliVarUtil>());
    metric_group.add_metric(std::make_unique<G720_MaliTexUtil>());
    metric_group.add_metric(std::make_unique<G720_MaliRTUUtil>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Warps", "Shader Warps");
    metric_group.add_metric(std::make_unique<G720_MaliNonFragWarp>());
    metric_group.add_metric(std::make_unique<G720_MaliFragWarp>());
    metric_group.add_metric(std::make_unique<G720_MaliCoreFullWarp>());
    metric_group.add_metric(std::make_unique<G720_MaliCoreAllRegsWarp>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Threads", "Shader Threads");
    metric_group.add_metric(std::make_unique<G720_MaliNonFragThread>());
    metric_group.add_metric(std::make_unique<G720_MaliFragThread>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Workload Properties",
                                  "Shader Workload Properties");
    metric_group.add_metric(std::make_unique<G720_MaliCoreFragWarpOcc>());
    metric_group.add_metric(std::make_unique<G720_MaliCoreFullWarpRate>());
    metric_group.add_metric(std::make_unique<G720_MaliCoreAllRegsWarpRate>());
    metric_group.add_metric(std::make_unique<G720_MaliEngDivergedInstrRate>());
    metric_group.add_metric(std::make_unique<G720_MaliEngNarrowInstrRate>());
    metric_group.add_metric(std::make_unique<G720_MaliEngSWBlendRate>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("ALU Cycles", "ALU Cycles");
    metric_group.add_metric(std::make_unique<G720_MaliALUIssueCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("ALU Instructions", "ALU Instructions");
    metric_group.add_metric(std::make_unique<G720_MaliEngArithInstr>());
    metric_group.add_metric(std::make_unique<G720_MaliEngDivergedInstr>());
    metric_group.add_metric(std::make_unique<G720_MaliEngNarrowInstr>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Load/Store Unit Cycles",
                                  "Load/Store Unit Cycles");
    metric_group.add_metric(std::make_unique<G720_MaliLSIssueCy>());
    metric_group.add_metric(std::make_unique<G720_MaliLSRdCy>());
    metric_group.add_metric(std::make_unique<G720_MaliLSWrCy>());
    metric_group.add_metric(std::make_unique<G720_MaliLSAtomic>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Varying Unit Cycles", "Varying Unit Cycles");
    metric_group.add_metric(std::make_unique<G720_MaliVarIssueCy>());
    metric_group.add_metric(std::make_unique<G720_MaliVar16IssueCy>());
    metric_group.add_metric(std::make_unique<G720_MaliVar32IssueCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Requests",
                                  "Texture Unit Requests");
    metric_group.add_metric(std::make_unique<G720_MaliTexSample>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Quads", "Texture Unit Quads");
    metric_group.add_metric(std::make_unique<G720_MaliTexQuads>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Cycles", "Texture Unit Cycles");
    metric_group.add_metric(std::make_unique<G720_MaliTexIssueCy>());
    metric_group.add_metric(std::make_unique<G720_MaliTexFiltIssueCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Stall Cycles",
                                  "Texture Unit Stall Cycles");
    metric_group.add_metric(std::make_unique<G720_MaliTexDescStallCy>());
    metric_group.add_metric(std::make_unique<G720_MaliTexDataFetchStallCy>());
    metric_group.add_metric(std::make_unique<G720_MaliTexFiltStallCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit CPI", "Texture Unit CPI");
    metric_group.add_metric(std::make_unique<G720_MaliTexCPI>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Utilization",
                                  "Texture Unit Utilization");
    metric_group.add_metric(std::make_unique<G720_MaliTexInBusUtil>());
    metric_group.add_metric(std::make_unique<G720_MaliTexOutBusUtil>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Ray Tracing Unit Cycles",
                                  "Ray Tracing Unit Cycles");
    metric_group.add_metric(std::make_unique<G720_MaliRTUIssueCy>());
    metric_group.add_metric(std::make_unique<G720_MaliRTUBoxIssueCy>());
    metric_group.add_metric(std::make_unique<G720_MaliRTUTriIssueCy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Ray Tracing Unit Rays",
                                  "Ray Tracing Unit Rays");
    metric_group.add_metric(std::make_unique<G720_MaliRTURay>());
    metric_group.add_metric(std::make_unique<G720_MaliRTUFirstHitTerm>());
    metric_group.add_metric(std::make_unique<G720_MaliRTUMiss>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Ray Tracing Unit Triangle Tests",
                                  "Ray Tracing Unit Triangle Tests");
    metric_group.add_metric(std::make_unique<G720_MaliRTUTriBin1>());
    metric_group.add_metric(std::make_unique<G720_MaliRTUTriBin5>());
    metric_group.add_metric(std::make_unique<G720_MaliRTUTriBin9>());
    metric_group.add_metric(std::make_unique<G720_MaliRTUTriBin13>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Ray Tracing Unit Box Tests",
                                  "Ray Tracing Unit Box Tests");
    metric_group.add_metric(std::make_unique<G720_MaliRTUBoxBin1>());
    metric_group.add_metric(std::make_unique<G720_MaliRTUBoxBin5>());
    metric_group.add_metric(std::make_unique<G720_MaliRTUBoxBin9>());
    metric_group.add_metric(std::make_unique<G720_MaliRTUBoxBin13>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Ray Tracing Unit Box Workload",
                                  "Ray Tracing Unit Box Workload");
    metric_group.add_metric(std::make_unique<G720_MaliRTUBox>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Ray Tracing Unit Triangle Workload",
                                  "Ray Tracing Unit Triangle Workload");
    metric_group.add_metric(std::make_unique<G720_MaliRTUOpaqueHit>());
    metric_group.add_metric(std::make_unique<G720_MaliRTUNonOpaqueHit>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core L2 Read Bytes",
                                  "Shader Core L2 Read Bytes");
    metric_group.add_metric(std::make_unique<G720_MaliSCBusFFEL2RdBy>());
    metric_group.add_metric(std::make_unique<G720_MaliSCBusLSL2RdBy>());
    metric_group.add_metric(std::make_unique<G720_MaliSCBusTexL2RdBy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core External Read Bytes",
                                  "Shader Core External Read Bytes");
    metric_group.add_metric(std::make_unique<G720_MaliSCBusFFEExtRdBy>());
    metric_group.add_metric(std::make_unique<G720_MaliSCBusLSExtRdBy>());
    metric_group.add_metric(std::make_unique<G720_MaliSCBusTexExtRdBy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Shader Core L2 Write Bytes",
                                  "Shader Core L2 Write Bytes");
    metric_group.add_metric(std::make_unique<G720_MaliSCBusLSWrBy>());
    metric_group.add_metric(std::make_unique<G720_MaliSCBusTileWrBy>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Load/Store Unit Bytes/Cycle",
                                  "Load/Store Unit Bytes/Cycle");
    metric_group.add_metric(std::make_unique<G720_MaliSCBusLSL2RdByPerRd>());
    metric_group.add_metric(std::make_unique<G720_MaliSCBusLSWrByPerWr>());
    metric_group.add_metric(std::make_unique<G720_MaliSCBusLSExtRdByPerRd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Texture Unit Bytes/Cycle",
                                  "Texture Unit Bytes/Cycle");
    metric_group.add_metric(std::make_unique<G720_MaliSCBusTexL2RdByPerRd>());
    metric_group.add_metric(std::make_unique<G720_MaliSCBusTexExtRdByPerRd>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("Tile Unit Bytes/Pixel",
                                  "Tile Unit Bytes/Pixel");
    metric_group.add_metric(std::make_unique<G720_MaliSCBusTileWrBPerPx>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("L2 Cache Lookups", "L2 Cache Lookups");
    metric_group.add_metric(std::make_unique<G720_MaliL2CacheRdLookup>());
    metric_group.add_metric(std::make_unique<G720_MaliL2CacheWrLookup>());
    labels_.push_back(std::move(metric_group));
  }
  {
    MaliMetricsLabel metric_group("L2 Cache Miss Rate", "L2 Cache Miss Rate");
    metric_group.add_metric(std::make_unique<G720_MaliL2CacheRdMissRate>());
    metric_group.add_metric(std::make_unique<G720_MaliL2CacheWrMissRate>());
    labels_.push_back(std::move(metric_group));
  }
}
