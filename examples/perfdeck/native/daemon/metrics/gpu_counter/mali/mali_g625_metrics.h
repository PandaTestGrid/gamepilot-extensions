#ifndef HAPPY_ANDROID_DAEMON_MALI_G625_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G625_METRICS_H

#include "mali_metric_base.h"

/** Mali G625 metrics generated from HTML reference. */


class G625_MaliGPUActiveCy : public MaliMetricBase {
public:
  G625_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliGPUAnyQueueActiveCy : public MaliMetricBase {
public:
  G625_MaliGPUAnyQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliCompQueueActiveCy : public MaliMetricBase {
public:
  G625_MaliCompQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliBinningQueueActiveCy : public MaliMetricBase {
public:
  G625_MaliBinningQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliMainQueueActiveCy : public MaliMetricBase {
public:
  G625_MaliMainQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliCompQueueUtil : public MaliMetricBase {
public:
  G625_MaliCompQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliBinningQueueUtil : public MaliMetricBase {
public:
  G625_MaliBinningQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliMainQueueUtil : public MaliMetricBase {
public:
  G625_MaliMainQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliExtBusRdBy : public MaliMetricBase {
public:
  G625_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliExtBusWrBy : public MaliMetricBase {
public:
  G625_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G625_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G625_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G625_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G625_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G625_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G625_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G625_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G625_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G625_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G625_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G625_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G625_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G625_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliGeomFaceCullPrim : public MaliMetricBase {
public:
  G625_MaliGeomFaceCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliGeomPlaneCullPrim : public MaliMetricBase {
public:
  G625_MaliGeomPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliGeomScissorCullPrim : public MaliMetricBase {
public:
  G625_MaliGeomScissorCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G625_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G625_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliGeomFaceCullRate : public MaliMetricBase {
public:
  G625_MaliGeomFaceCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliGeomPlaneCullRate : public MaliMetricBase {
public:
  G625_MaliGeomPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliGeomScissorCullRate : public MaliMetricBase {
public:
  G625_MaliGeomScissorCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G625_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G625_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G625_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliGPUPix : public MaliMetricBase {
public:
  G625_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragOverdraw : public MaliMetricBase {
public:
  G625_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G625_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G625_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragThroughputCy : public MaliMetricBase {
public:
  G625_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliAnyActiveCy : public MaliMetricBase {
public:
  G625_MaliAnyActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliCompOrBinningActiveCy : public MaliMetricBase {
public:
  G625_MaliCompOrBinningActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliMainActiveCy : public MaliMetricBase {
public:
  G625_MaliMainActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G625_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliCoreActiveCy : public MaliMetricBase {
public:
  G625_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliCompOrBinningUtil : public MaliMetricBase {
public:
  G625_MaliCompOrBinningUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliMainUtil : public MaliMetricBase {
public:
  G625_MaliMainUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G625_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliCoreUtil : public MaliMetricBase {
public:
  G625_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliAnyUtil : public MaliMetricBase {
public:
  G625_MaliAnyUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragRastPrim : public MaliMetricBase {
public:
  G625_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragPrepassPrimRate : public MaliMetricBase {
public:
  G625_MaliFragPrepassPrimRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragPrepassWarpRate : public MaliMetricBase {
public:
  G625_MaliFragPrepassWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragPrepassCullPrimRate : public MaliMetricBase {
public:
  G625_MaliFragPrepassCullPrimRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragPrepassSkipPrimRate : public MaliMetricBase {
public:
  G625_MaliFragPrepassSkipPrimRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragPrepassKillRate : public MaliMetricBase {
public:
  G625_MaliFragPrepassKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragMainPassStallRate : public MaliMetricBase {
public:
  G625_MaliFragMainPassStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragRastQd : public MaliMetricBase {
public:
  G625_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragRastPartQd : public MaliMetricBase {
public:
  G625_MaliFragRastPartQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragRastCoarseQd : public MaliMetricBase {
public:
  G625_MaliFragRastCoarseQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragShadedQd : public MaliMetricBase {
public:
  G625_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G625_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G625_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G625_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G625_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G625_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G625_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G625_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragShadRate : public MaliMetricBase {
public:
  G625_MaliFragShadRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragRastPartQdRate : public MaliMetricBase {
public:
  G625_MaliFragRastPartQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragTileKillRate : public MaliMetricBase {
public:
  G625_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliALUUtil : public MaliMetricBase {
public:
  G625_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliLSUtil : public MaliMetricBase {
public:
  G625_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliVarUtil : public MaliMetricBase {
public:
  G625_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliTexUtil : public MaliMetricBase {
public:
  G625_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliRTUUtil : public MaliMetricBase {
public:
  G625_MaliRTUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliEngLSBackpressureRate : public MaliMetricBase {
public:
  G625_MaliEngLSBackpressureRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliEngVarBackpressureRate : public MaliMetricBase {
public:
  G625_MaliEngVarBackpressureRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliEngTexBackpressureRate : public MaliMetricBase {
public:
  G625_MaliEngTexBackpressureRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliEngAttrBackpressureRate : public MaliMetricBase {
public:
  G625_MaliEngAttrBackpressureRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliEngZSBackpressureRate : public MaliMetricBase {
public:
  G625_MaliEngZSBackpressureRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliEngBlendBackpressureRate : public MaliMetricBase {
public:
  G625_MaliEngBlendBackpressureRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliNonFragWarp : public MaliMetricBase {
public:
  G625_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragWarp : public MaliMetricBase {
public:
  G625_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliCoreFullWarp : public MaliMetricBase {
public:
  G625_MaliCoreFullWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliCoreAllRegsWarp : public MaliMetricBase {
public:
  G625_MaliCoreAllRegsWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliNonFragThread : public MaliMetricBase {
public:
  G625_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragPrepassThread : public MaliMetricBase {
public:
  G625_MaliFragPrepassThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliFragMainThread : public MaliMetricBase {
public:
  G625_MaliFragMainThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliCoreFragWarpOcc : public MaliMetricBase {
public:
  G625_MaliCoreFragWarpOcc();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliCoreFullWarpRate : public MaliMetricBase {
public:
  G625_MaliCoreFullWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliCoreAllRegsWarpRate : public MaliMetricBase {
public:
  G625_MaliCoreAllRegsWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G625_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliEngNarrowInstrRate : public MaliMetricBase {
public:
  G625_MaliEngNarrowInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliEngSWBlendRate : public MaliMetricBase {
public:
  G625_MaliEngSWBlendRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliALUIssueCy : public MaliMetricBase {
public:
  G625_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliEngArithInstr : public MaliMetricBase {
public:
  G625_MaliEngArithInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G625_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliEngNarrowInstr : public MaliMetricBase {
public:
  G625_MaliEngNarrowInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliLSIssueCy : public MaliMetricBase {
public:
  G625_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliLSRdCy : public MaliMetricBase {
public:
  G625_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliLSWrCy : public MaliMetricBase {
public:
  G625_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliLSAtomic : public MaliMetricBase {
public:
  G625_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliVarIssueCy : public MaliMetricBase {
public:
  G625_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliVar16IssueCy : public MaliMetricBase {
public:
  G625_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliVar32IssueCy : public MaliMetricBase {
public:
  G625_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliTexSample : public MaliMetricBase {
public:
  G625_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliTexQuads : public MaliMetricBase {
public:
  G625_MaliTexQuads();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliTexIssueCy : public MaliMetricBase {
public:
  G625_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G625_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliTexDescStallCy : public MaliMetricBase {
public:
  G625_MaliTexDescStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliTexDataFetchStallCy : public MaliMetricBase {
public:
  G625_MaliTexDataFetchStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliTexFiltStallCy : public MaliMetricBase {
public:
  G625_MaliTexFiltStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliTexCPI : public MaliMetricBase {
public:
  G625_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliTexInBusUtil : public MaliMetricBase {
public:
  G625_MaliTexInBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliTexOutBusUtil : public MaliMetricBase {
public:
  G625_MaliTexOutBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliRTUIssueCy : public MaliMetricBase {
public:
  G625_MaliRTUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliRTUBoxIssueCy : public MaliMetricBase {
public:
  G625_MaliRTUBoxIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliRTUTriIssueCy : public MaliMetricBase {
public:
  G625_MaliRTUTriIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliRTURay : public MaliMetricBase {
public:
  G625_MaliRTURay();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliRTUFirstHitTerm : public MaliMetricBase {
public:
  G625_MaliRTUFirstHitTerm();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliRTUMiss : public MaliMetricBase {
public:
  G625_MaliRTUMiss();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliRTUTriBin1 : public MaliMetricBase {
public:
  G625_MaliRTUTriBin1();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliRTUTriBin5 : public MaliMetricBase {
public:
  G625_MaliRTUTriBin5();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliRTUTriBin9 : public MaliMetricBase {
public:
  G625_MaliRTUTriBin9();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliRTUTriBin13 : public MaliMetricBase {
public:
  G625_MaliRTUTriBin13();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliRTUBoxBin1 : public MaliMetricBase {
public:
  G625_MaliRTUBoxBin1();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliRTUBoxBin5 : public MaliMetricBase {
public:
  G625_MaliRTUBoxBin5();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliRTUBoxBin9 : public MaliMetricBase {
public:
  G625_MaliRTUBoxBin9();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliRTUBoxBin13 : public MaliMetricBase {
public:
  G625_MaliRTUBoxBin13();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliRTUBox : public MaliMetricBase {
public:
  G625_MaliRTUBox();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliRTUOpaqueHit : public MaliMetricBase {
public:
  G625_MaliRTUOpaqueHit();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliRTUNonOpaqueHit : public MaliMetricBase {
public:
  G625_MaliRTUNonOpaqueHit();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G625_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G625_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G625_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G625_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G625_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G625_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G625_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G625_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G625_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G625_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G625_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G625_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G625_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G625_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliGeomPosShadTask : public MaliMetricBase {
public:
  G625_MaliGeomPosShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G625_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G625_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G625_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G625_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G625Metrics : public GxxBase {
public:
  G625Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G625_METRICS_H
