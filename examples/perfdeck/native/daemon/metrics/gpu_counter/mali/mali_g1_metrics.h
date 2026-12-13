#ifndef HAPPY_ANDROID_DAEMON_MALI_G1_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G1_METRICS_H

#include "mali_metric_base.h"

#include <vector>

/** Mali G1 metrics generated from HTML reference. */


class G1_MaliGPUActiveCy : public MaliMetricBase {
public:
  G1_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliGPUAnyQueueActiveCy : public MaliMetricBase {
public:
  G1_MaliGPUAnyQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliCompQueueActiveCy : public MaliMetricBase {
public:
  G1_MaliCompQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliBinningQueueActiveCy : public MaliMetricBase {
public:
  G1_MaliBinningQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliMainQueueActiveCy : public MaliMetricBase {
public:
  G1_MaliMainQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliCompQueueUtil : public MaliMetricBase {
public:
  G1_MaliCompQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliBinningQueueUtil : public MaliMetricBase {
public:
  G1_MaliBinningQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliMainQueueUtil : public MaliMetricBase {
public:
  G1_MaliMainQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliExtBusRdBy : public MaliMetricBase {
public:
  G1_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliExtBusWrBy : public MaliMetricBase {
public:
  G1_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G1_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G1_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G1_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G1_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G1_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G1_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G1_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G1_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G1_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G1_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G1_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G1_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G1_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliGeomFaceCullPrim : public MaliMetricBase {
public:
  G1_MaliGeomFaceCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliGeomPlaneCullPrim : public MaliMetricBase {
public:
  G1_MaliGeomPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliGeomScissorCullPrim : public MaliMetricBase {
public:
  G1_MaliGeomScissorCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G1_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G1_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliGeomFaceCullRate : public MaliMetricBase {
public:
  G1_MaliGeomFaceCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliGeomPlaneCullRate : public MaliMetricBase {
public:
  G1_MaliGeomPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliGeomScissorCullRate : public MaliMetricBase {
public:
  G1_MaliGeomScissorCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G1_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G1_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G1_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliGPUPix : public MaliMetricBase {
public:
  G1_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragOverdraw : public MaliMetricBase {
public:
  G1_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G1_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G1_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragThroughputCy : public MaliMetricBase {
public:
  G1_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliAnyActiveCy : public MaliMetricBase {
public:
  G1_MaliAnyActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliCompOrBinningActiveCy : public MaliMetricBase {
public:
  G1_MaliCompOrBinningActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliMainActiveCy : public MaliMetricBase {
public:
  G1_MaliMainActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G1_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliCoreActiveCy : public MaliMetricBase {
public:
  G1_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliCompOrBinningUtil : public MaliMetricBase {
public:
  G1_MaliCompOrBinningUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliMainUtil : public MaliMetricBase {
public:
  G1_MaliMainUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G1_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliCoreUtil : public MaliMetricBase {
public:
  G1_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliAnyUtil : public MaliMetricBase {
public:
  G1_MaliAnyUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragRastPrim : public MaliMetricBase {
public:
  G1_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragPrepassPrimRate : public MaliMetricBase {
public:
  G1_MaliFragPrepassPrimRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragPrepassWarpRate : public MaliMetricBase {
public:
  G1_MaliFragPrepassWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragPrepassCullPrimRate : public MaliMetricBase {
public:
  G1_MaliFragPrepassCullPrimRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragPrepassSkipPrimRate : public MaliMetricBase {
public:
  G1_MaliFragPrepassSkipPrimRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragPrepassKillRate : public MaliMetricBase {
public:
  G1_MaliFragPrepassKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragMainPassStallRate : public MaliMetricBase {
public:
  G1_MaliFragMainPassStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragRastQd : public MaliMetricBase {
public:
  G1_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragRastPartQd : public MaliMetricBase {
public:
  G1_MaliFragRastPartQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragRastCoarseQd : public MaliMetricBase {
public:
  G1_MaliFragRastCoarseQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragShadedQd : public MaliMetricBase {
public:
  G1_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G1_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G1_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G1_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G1_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G1_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G1_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G1_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragShadRate : public MaliMetricBase {
public:
  G1_MaliFragShadRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragRastPartQdRate : public MaliMetricBase {
public:
  G1_MaliFragRastPartQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragTileKillRate : public MaliMetricBase {
public:
  G1_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliALUUtil : public MaliMetricBase {
public:
  G1_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliLSUtil : public MaliMetricBase {
public:
  G1_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliVarUtil : public MaliMetricBase {
public:
  G1_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliTexUtil : public MaliMetricBase {
public:
  G1_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTUUtil : public MaliMetricBase {
public:
  G1_MaliRTUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliAttrUtil : public MaliMetricBase {
public:
  G1_MaliAttrUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliBlendUtil : public MaliMetricBase {
public:
  G1_MaliBlendUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliEngLSBackpressureRate : public MaliMetricBase {
public:
  G1_MaliEngLSBackpressureRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliEngVarBackpressureRate : public MaliMetricBase {
public:
  G1_MaliEngVarBackpressureRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliEngTexBackpressureRate : public MaliMetricBase {
public:
  G1_MaliEngTexBackpressureRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliEngRTUBackpressureRate : public MaliMetricBase {
public:
  G1_MaliEngRTUBackpressureRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliEngAttrBackpressureRate : public MaliMetricBase {
public:
  G1_MaliEngAttrBackpressureRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliEngZSBackpressureRate : public MaliMetricBase {
public:
  G1_MaliEngZSBackpressureRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliEngBlendBackpressureRate : public MaliMetricBase {
public:
  G1_MaliEngBlendBackpressureRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliNonFragWarp : public MaliMetricBase {
public:
  G1_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragWarp : public MaliMetricBase {
public:
  G1_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliCoreFullWarp : public MaliMetricBase {
public:
  G1_MaliCoreFullWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliCoreAllRegsWarp : public MaliMetricBase {
public:
  G1_MaliCoreAllRegsWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliNonFragThread : public MaliMetricBase {
public:
  G1_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragPrepassThread : public MaliMetricBase {
public:
  G1_MaliFragPrepassThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliFragMainThread : public MaliMetricBase {
public:
  G1_MaliFragMainThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliCoreFragWarpOcc : public MaliMetricBase {
public:
  G1_MaliCoreFragWarpOcc();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliCoreFullWarpRate : public MaliMetricBase {
public:
  G1_MaliCoreFullWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliCoreAllRegsWarpRate : public MaliMetricBase {
public:
  G1_MaliCoreAllRegsWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G1_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliEngNarrowInstrRate : public MaliMetricBase {
public:
  G1_MaliEngNarrowInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliEngSWBlendRate : public MaliMetricBase {
public:
  G1_MaliEngSWBlendRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliALUIssueCy : public MaliMetricBase {
public:
  G1_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliEngArithInstr : public MaliMetricBase {
public:
  G1_MaliEngArithInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G1_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliEngNarrowInstr : public MaliMetricBase {
public:
  G1_MaliEngNarrowInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliLSIssueCy : public MaliMetricBase {
public:
  G1_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliLSRdCy : public MaliMetricBase {
public:
  G1_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliLSWrCy : public MaliMetricBase {
public:
  G1_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliLSAtomic : public MaliMetricBase {
public:
  G1_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliVarIssueCy : public MaliMetricBase {
public:
  G1_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliVar16IssueCy : public MaliMetricBase {
public:
  G1_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliVar32IssueCy : public MaliMetricBase {
public:
  G1_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliTexSample : public MaliMetricBase {
public:
  G1_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliTexQuads : public MaliMetricBase {
public:
  G1_MaliTexQuads();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliTexIssueCy : public MaliMetricBase {
public:
  G1_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G1_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliTexDescStallCy : public MaliMetricBase {
public:
  G1_MaliTexDescStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliTexDataFetchStallCy : public MaliMetricBase {
public:
  G1_MaliTexDataFetchStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliTexFiltStallCy : public MaliMetricBase {
public:
  G1_MaliTexFiltStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliTexCPI : public MaliMetricBase {
public:
  G1_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliTexInBusUtil : public MaliMetricBase {
public:
  G1_MaliTexInBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliTexOutBusUtil : public MaliMetricBase {
public:
  G1_MaliTexOutBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTUIssueCy : public MaliMetricBase {
public:
  G1_MaliRTUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTUBoxIssueCy : public MaliMetricBase {
public:
  G1_MaliRTUBoxIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTUTriIssueCy : public MaliMetricBase {
public:
  G1_MaliRTUTriIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTURay : public MaliMetricBase {
public:
  G1_MaliRTURay();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTUResumeTraceRays : public MaliMetricBase {
public:
  G1_MaliRTUResumeTraceRays();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTUFirstHitTerm : public MaliMetricBase {
public:
  G1_MaliRTUFirstHitTerm();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTUStackOverflows : public MaliMetricBase {
public:
  G1_MaliRTUStackOverflows();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTUMiss : public MaliMetricBase {
public:
  G1_MaliRTUMiss();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTUNewTraceInstr : public MaliMetricBase {
public:
  G1_MaliRTUNewTraceInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTUResumeTraceInstr : public MaliMetricBase {
public:
  G1_MaliRTUResumeTraceInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTUBLASIssue : public MaliMetricBase {
public:
  G1_MaliRTUBLASIssue();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTUBLASCull : public MaliMetricBase {
public:
  G1_MaliRTUBLASCull();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTUBoxIssue : public MaliMetricBase {
public:
  G1_MaliRTUBoxIssue();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTUTLASBoxIssue : public MaliMetricBase {
public:
  G1_MaliRTUTLASBoxIssue();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTUTriCull : public MaliMetricBase {
public:
  G1_MaliRTUTriCull();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTUOpaqueHit : public MaliMetricBase {
public:
  G1_MaliRTUOpaqueHit();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTUNonOpaqueHit : public MaliMetricBase {
public:
  G1_MaliRTUNonOpaqueHit();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTUCacheHit : public MaliMetricBase {
public:
  G1_MaliRTUCacheHit();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliRTUCacheMiss : public MaliMetricBase {
public:
  G1_MaliRTUCacheMiss();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliAttrIssueCy : public MaliMetricBase {
public:
  G1_MaliAttrIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliBlendIssueCy : public MaliMetricBase {
public:
  G1_MaliBlendIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G1_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G1_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G1_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliSCBusRTUL2RdBy : public MaliMetricBase {
public:
  G1_MaliSCBusRTUL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G1_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G1_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G1_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliSCBusRTUExtRdBy : public MaliMetricBase {
public:
  G1_MaliSCBusRTUExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G1_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G1_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliSCBusOtherWrBy : public MaliMetricBase {
public:
  G1_MaliSCBusOtherWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G1_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G1_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G1_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G1_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G1_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G1_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliGeomPosShadTask : public MaliMetricBase {
public:
  G1_MaliGeomPosShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G1_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G1_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G1_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G1_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G1Metrics : public GxxBase {
public:
  G1Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G1_METRICS_H
