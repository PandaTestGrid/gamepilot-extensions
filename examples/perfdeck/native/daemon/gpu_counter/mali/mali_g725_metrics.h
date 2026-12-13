#ifndef HAPPY_ANDROID_DAEMON_MALI_G725_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G725_METRICS_H

#include "mali_metric_base.h"

/** Mali G725 metrics generated from HTML reference. */


class G725_MaliGPUActiveCy : public MaliMetricBase {
public:
  G725_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliGPUAnyQueueActiveCy : public MaliMetricBase {
public:
  G725_MaliGPUAnyQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliCompQueueActiveCy : public MaliMetricBase {
public:
  G725_MaliCompQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliBinningQueueActiveCy : public MaliMetricBase {
public:
  G725_MaliBinningQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliMainQueueActiveCy : public MaliMetricBase {
public:
  G725_MaliMainQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliCompQueueUtil : public MaliMetricBase {
public:
  G725_MaliCompQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliBinningQueueUtil : public MaliMetricBase {
public:
  G725_MaliBinningQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliMainQueueUtil : public MaliMetricBase {
public:
  G725_MaliMainQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliExtBusRdBy : public MaliMetricBase {
public:
  G725_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliExtBusWrBy : public MaliMetricBase {
public:
  G725_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G725_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G725_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G725_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G725_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G725_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G725_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G725_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G725_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G725_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G725_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G725_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G725_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G725_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliGeomFaceCullPrim : public MaliMetricBase {
public:
  G725_MaliGeomFaceCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliGeomPlaneCullPrim : public MaliMetricBase {
public:
  G725_MaliGeomPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliGeomScissorCullPrim : public MaliMetricBase {
public:
  G725_MaliGeomScissorCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G725_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G725_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliGeomFaceCullRate : public MaliMetricBase {
public:
  G725_MaliGeomFaceCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliGeomPlaneCullRate : public MaliMetricBase {
public:
  G725_MaliGeomPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliGeomScissorCullRate : public MaliMetricBase {
public:
  G725_MaliGeomScissorCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G725_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G725_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G725_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliGPUPix : public MaliMetricBase {
public:
  G725_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragOverdraw : public MaliMetricBase {
public:
  G725_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G725_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G725_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragThroughputCy : public MaliMetricBase {
public:
  G725_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliAnyActiveCy : public MaliMetricBase {
public:
  G725_MaliAnyActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliCompOrBinningActiveCy : public MaliMetricBase {
public:
  G725_MaliCompOrBinningActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliMainActiveCy : public MaliMetricBase {
public:
  G725_MaliMainActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G725_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliCoreActiveCy : public MaliMetricBase {
public:
  G725_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliCompOrBinningUtil : public MaliMetricBase {
public:
  G725_MaliCompOrBinningUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliMainUtil : public MaliMetricBase {
public:
  G725_MaliMainUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G725_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliCoreUtil : public MaliMetricBase {
public:
  G725_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliAnyUtil : public MaliMetricBase {
public:
  G725_MaliAnyUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragRastPrim : public MaliMetricBase {
public:
  G725_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragPrepassPrimRate : public MaliMetricBase {
public:
  G725_MaliFragPrepassPrimRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragPrepassWarpRate : public MaliMetricBase {
public:
  G725_MaliFragPrepassWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragPrepassCullPrimRate : public MaliMetricBase {
public:
  G725_MaliFragPrepassCullPrimRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragPrepassSkipPrimRate : public MaliMetricBase {
public:
  G725_MaliFragPrepassSkipPrimRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragPrepassKillRate : public MaliMetricBase {
public:
  G725_MaliFragPrepassKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragMainPassStallRate : public MaliMetricBase {
public:
  G725_MaliFragMainPassStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragRastQd : public MaliMetricBase {
public:
  G725_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragRastPartQd : public MaliMetricBase {
public:
  G725_MaliFragRastPartQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragRastCoarseQd : public MaliMetricBase {
public:
  G725_MaliFragRastCoarseQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragShadedQd : public MaliMetricBase {
public:
  G725_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G725_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G725_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G725_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G725_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G725_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G725_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G725_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragShadRate : public MaliMetricBase {
public:
  G725_MaliFragShadRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragRastPartQdRate : public MaliMetricBase {
public:
  G725_MaliFragRastPartQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragTileKillRate : public MaliMetricBase {
public:
  G725_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliALUUtil : public MaliMetricBase {
public:
  G725_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliLSUtil : public MaliMetricBase {
public:
  G725_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliVarUtil : public MaliMetricBase {
public:
  G725_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliTexUtil : public MaliMetricBase {
public:
  G725_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliRTUUtil : public MaliMetricBase {
public:
  G725_MaliRTUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliEngLSBackpressureRate : public MaliMetricBase {
public:
  G725_MaliEngLSBackpressureRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliEngVarBackpressureRate : public MaliMetricBase {
public:
  G725_MaliEngVarBackpressureRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliEngTexBackpressureRate : public MaliMetricBase {
public:
  G725_MaliEngTexBackpressureRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliEngAttrBackpressureRate : public MaliMetricBase {
public:
  G725_MaliEngAttrBackpressureRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliEngZSBackpressureRate : public MaliMetricBase {
public:
  G725_MaliEngZSBackpressureRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliEngBlendBackpressureRate : public MaliMetricBase {
public:
  G725_MaliEngBlendBackpressureRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliNonFragWarp : public MaliMetricBase {
public:
  G725_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragWarp : public MaliMetricBase {
public:
  G725_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliCoreFullWarp : public MaliMetricBase {
public:
  G725_MaliCoreFullWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliCoreAllRegsWarp : public MaliMetricBase {
public:
  G725_MaliCoreAllRegsWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliNonFragThread : public MaliMetricBase {
public:
  G725_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragPrepassThread : public MaliMetricBase {
public:
  G725_MaliFragPrepassThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliFragMainThread : public MaliMetricBase {
public:
  G725_MaliFragMainThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliCoreFragWarpOcc : public MaliMetricBase {
public:
  G725_MaliCoreFragWarpOcc();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliCoreFullWarpRate : public MaliMetricBase {
public:
  G725_MaliCoreFullWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliCoreAllRegsWarpRate : public MaliMetricBase {
public:
  G725_MaliCoreAllRegsWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G725_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliEngNarrowInstrRate : public MaliMetricBase {
public:
  G725_MaliEngNarrowInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliEngSWBlendRate : public MaliMetricBase {
public:
  G725_MaliEngSWBlendRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliALUIssueCy : public MaliMetricBase {
public:
  G725_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliEngArithInstr : public MaliMetricBase {
public:
  G725_MaliEngArithInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G725_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliEngNarrowInstr : public MaliMetricBase {
public:
  G725_MaliEngNarrowInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliLSIssueCy : public MaliMetricBase {
public:
  G725_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliLSRdCy : public MaliMetricBase {
public:
  G725_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliLSWrCy : public MaliMetricBase {
public:
  G725_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliLSAtomic : public MaliMetricBase {
public:
  G725_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliVarIssueCy : public MaliMetricBase {
public:
  G725_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliVar16IssueCy : public MaliMetricBase {
public:
  G725_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliVar32IssueCy : public MaliMetricBase {
public:
  G725_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliTexSample : public MaliMetricBase {
public:
  G725_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliTexQuads : public MaliMetricBase {
public:
  G725_MaliTexQuads();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliTexIssueCy : public MaliMetricBase {
public:
  G725_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G725_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliTexDescStallCy : public MaliMetricBase {
public:
  G725_MaliTexDescStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliTexDataFetchStallCy : public MaliMetricBase {
public:
  G725_MaliTexDataFetchStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliTexFiltStallCy : public MaliMetricBase {
public:
  G725_MaliTexFiltStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliTexCPI : public MaliMetricBase {
public:
  G725_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliTexInBusUtil : public MaliMetricBase {
public:
  G725_MaliTexInBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliTexOutBusUtil : public MaliMetricBase {
public:
  G725_MaliTexOutBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliRTUIssueCy : public MaliMetricBase {
public:
  G725_MaliRTUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliRTUBoxIssueCy : public MaliMetricBase {
public:
  G725_MaliRTUBoxIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliRTUTriIssueCy : public MaliMetricBase {
public:
  G725_MaliRTUTriIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliRTURay : public MaliMetricBase {
public:
  G725_MaliRTURay();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliRTUFirstHitTerm : public MaliMetricBase {
public:
  G725_MaliRTUFirstHitTerm();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliRTUMiss : public MaliMetricBase {
public:
  G725_MaliRTUMiss();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliRTUTriBin1 : public MaliMetricBase {
public:
  G725_MaliRTUTriBin1();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliRTUTriBin5 : public MaliMetricBase {
public:
  G725_MaliRTUTriBin5();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliRTUTriBin9 : public MaliMetricBase {
public:
  G725_MaliRTUTriBin9();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliRTUTriBin13 : public MaliMetricBase {
public:
  G725_MaliRTUTriBin13();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliRTUBoxBin1 : public MaliMetricBase {
public:
  G725_MaliRTUBoxBin1();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliRTUBoxBin5 : public MaliMetricBase {
public:
  G725_MaliRTUBoxBin5();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliRTUBoxBin9 : public MaliMetricBase {
public:
  G725_MaliRTUBoxBin9();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliRTUBoxBin13 : public MaliMetricBase {
public:
  G725_MaliRTUBoxBin13();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliRTUBox : public MaliMetricBase {
public:
  G725_MaliRTUBox();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliRTUOpaqueHit : public MaliMetricBase {
public:
  G725_MaliRTUOpaqueHit();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliRTUNonOpaqueHit : public MaliMetricBase {
public:
  G725_MaliRTUNonOpaqueHit();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G725_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G725_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G725_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G725_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G725_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G725_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G725_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G725_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G725_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G725_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G725_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G725_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G725_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G725_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliGeomPosShadTask : public MaliMetricBase {
public:
  G725_MaliGeomPosShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G725_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G725_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G725_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G725_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G725Metrics : public GxxBase {
public:
  G725Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G725_METRICS_H
