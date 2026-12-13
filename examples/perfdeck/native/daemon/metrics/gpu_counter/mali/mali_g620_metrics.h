#ifndef HAPPY_ANDROID_DAEMON_MALI_G620_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G620_METRICS_H

#include "mali_metric_base.h"

/** Mali G620 metrics generated from HTML reference. */


class G620_MaliGPUActiveCy : public MaliMetricBase {
public:
  G620_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliGPUAnyQueueActiveCy : public MaliMetricBase {
public:
  G620_MaliGPUAnyQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliCompQueueActiveCy : public MaliMetricBase {
public:
  G620_MaliCompQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliBinningQueueActiveCy : public MaliMetricBase {
public:
  G620_MaliBinningQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliMainQueueActiveCy : public MaliMetricBase {
public:
  G620_MaliMainQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliCompQueueUtil : public MaliMetricBase {
public:
  G620_MaliCompQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliBinningQueueUtil : public MaliMetricBase {
public:
  G620_MaliBinningQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliMainQueueUtil : public MaliMetricBase {
public:
  G620_MaliMainQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliExtBusRdBy : public MaliMetricBase {
public:
  G620_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliExtBusWrBy : public MaliMetricBase {
public:
  G620_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G620_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G620_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G620_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G620_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G620_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G620_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G620_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G620_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G620_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G620_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G620_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G620_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G620_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliGeomFaceCullPrim : public MaliMetricBase {
public:
  G620_MaliGeomFaceCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliGeomPlaneCullPrim : public MaliMetricBase {
public:
  G620_MaliGeomPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliGeomScissorCullPrim : public MaliMetricBase {
public:
  G620_MaliGeomScissorCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G620_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G620_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliGeomFaceCullRate : public MaliMetricBase {
public:
  G620_MaliGeomFaceCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliGeomPlaneCullRate : public MaliMetricBase {
public:
  G620_MaliGeomPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliGeomScissorCullRate : public MaliMetricBase {
public:
  G620_MaliGeomScissorCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G620_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G620_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G620_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliGPUPix : public MaliMetricBase {
public:
  G620_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragOverdraw : public MaliMetricBase {
public:
  G620_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G620_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G620_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragThroughputCy : public MaliMetricBase {
public:
  G620_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliAnyActiveCy : public MaliMetricBase {
public:
  G620_MaliAnyActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliCompOrBinningActiveCy : public MaliMetricBase {
public:
  G620_MaliCompOrBinningActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliMainActiveCy : public MaliMetricBase {
public:
  G620_MaliMainActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G620_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliCoreActiveCy : public MaliMetricBase {
public:
  G620_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliCompOrBinningUtil : public MaliMetricBase {
public:
  G620_MaliCompOrBinningUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliMainUtil : public MaliMetricBase {
public:
  G620_MaliMainUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G620_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliCoreUtil : public MaliMetricBase {
public:
  G620_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliAnyUtil : public MaliMetricBase {
public:
  G620_MaliAnyUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragRastPrim : public MaliMetricBase {
public:
  G620_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragRastQd : public MaliMetricBase {
public:
  G620_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragRastPartQd : public MaliMetricBase {
public:
  G620_MaliFragRastPartQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragRastCoarseQd : public MaliMetricBase {
public:
  G620_MaliFragRastCoarseQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragShadedQd : public MaliMetricBase {
public:
  G620_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G620_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G620_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G620_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragFPKKillQd : public MaliMetricBase {
public:
  G620_MaliFragFPKKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G620_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G620_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragEZSKillRate : public MaliMetricBase {
public:
  G620_MaliFragEZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragEZSTestRate : public MaliMetricBase {
public:
  G620_MaliFragEZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragEZSUpdateRate : public MaliMetricBase {
public:
  G620_MaliFragEZSUpdateRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragOpaqueQdRate : public MaliMetricBase {
public:
  G620_MaliFragOpaqueQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragFPKKillRate : public MaliMetricBase {
public:
  G620_MaliFragFPKKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G620_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G620_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragTransparentQd : public MaliMetricBase {
public:
  G620_MaliFragTransparentQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragOpaqueQd : public MaliMetricBase {
public:
  G620_MaliFragOpaqueQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragShadRate : public MaliMetricBase {
public:
  G620_MaliFragShadRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragRastPartQdRate : public MaliMetricBase {
public:
  G620_MaliFragRastPartQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragTileKillRate : public MaliMetricBase {
public:
  G620_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliALUUtil : public MaliMetricBase {
public:
  G620_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliLSUtil : public MaliMetricBase {
public:
  G620_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliVarUtil : public MaliMetricBase {
public:
  G620_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliTexUtil : public MaliMetricBase {
public:
  G620_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliRTUUtil : public MaliMetricBase {
public:
  G620_MaliRTUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliNonFragWarp : public MaliMetricBase {
public:
  G620_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragWarp : public MaliMetricBase {
public:
  G620_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliCoreFullWarp : public MaliMetricBase {
public:
  G620_MaliCoreFullWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliCoreAllRegsWarp : public MaliMetricBase {
public:
  G620_MaliCoreAllRegsWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliNonFragThread : public MaliMetricBase {
public:
  G620_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliFragThread : public MaliMetricBase {
public:
  G620_MaliFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliCoreFragWarpOcc : public MaliMetricBase {
public:
  G620_MaliCoreFragWarpOcc();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliCoreFullWarpRate : public MaliMetricBase {
public:
  G620_MaliCoreFullWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliCoreAllRegsWarpRate : public MaliMetricBase {
public:
  G620_MaliCoreAllRegsWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G620_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliEngNarrowInstrRate : public MaliMetricBase {
public:
  G620_MaliEngNarrowInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliEngSWBlendRate : public MaliMetricBase {
public:
  G620_MaliEngSWBlendRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliALUIssueCy : public MaliMetricBase {
public:
  G620_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliEngArithInstr : public MaliMetricBase {
public:
  G620_MaliEngArithInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G620_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliEngNarrowInstr : public MaliMetricBase {
public:
  G620_MaliEngNarrowInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliLSIssueCy : public MaliMetricBase {
public:
  G620_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliLSRdCy : public MaliMetricBase {
public:
  G620_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliLSWrCy : public MaliMetricBase {
public:
  G620_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliLSAtomic : public MaliMetricBase {
public:
  G620_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliVarIssueCy : public MaliMetricBase {
public:
  G620_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliVar16IssueCy : public MaliMetricBase {
public:
  G620_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliVar32IssueCy : public MaliMetricBase {
public:
  G620_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliTexSample : public MaliMetricBase {
public:
  G620_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliTexQuads : public MaliMetricBase {
public:
  G620_MaliTexQuads();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliTexIssueCy : public MaliMetricBase {
public:
  G620_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G620_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliTexDescStallCy : public MaliMetricBase {
public:
  G620_MaliTexDescStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliTexDataFetchStallCy : public MaliMetricBase {
public:
  G620_MaliTexDataFetchStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliTexFiltStallCy : public MaliMetricBase {
public:
  G620_MaliTexFiltStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliTexCPI : public MaliMetricBase {
public:
  G620_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliTexInBusUtil : public MaliMetricBase {
public:
  G620_MaliTexInBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliTexOutBusUtil : public MaliMetricBase {
public:
  G620_MaliTexOutBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliRTUIssueCy : public MaliMetricBase {
public:
  G620_MaliRTUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliRTUBoxIssueCy : public MaliMetricBase {
public:
  G620_MaliRTUBoxIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliRTUTriIssueCy : public MaliMetricBase {
public:
  G620_MaliRTUTriIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliRTURay : public MaliMetricBase {
public:
  G620_MaliRTURay();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliRTUFirstHitTerm : public MaliMetricBase {
public:
  G620_MaliRTUFirstHitTerm();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliRTUMiss : public MaliMetricBase {
public:
  G620_MaliRTUMiss();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliRTUTriBin1 : public MaliMetricBase {
public:
  G620_MaliRTUTriBin1();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliRTUTriBin5 : public MaliMetricBase {
public:
  G620_MaliRTUTriBin5();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliRTUTriBin9 : public MaliMetricBase {
public:
  G620_MaliRTUTriBin9();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliRTUTriBin13 : public MaliMetricBase {
public:
  G620_MaliRTUTriBin13();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliRTUBoxBin1 : public MaliMetricBase {
public:
  G620_MaliRTUBoxBin1();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliRTUBoxBin5 : public MaliMetricBase {
public:
  G620_MaliRTUBoxBin5();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliRTUBoxBin9 : public MaliMetricBase {
public:
  G620_MaliRTUBoxBin9();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliRTUBoxBin13 : public MaliMetricBase {
public:
  G620_MaliRTUBoxBin13();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliRTUBox : public MaliMetricBase {
public:
  G620_MaliRTUBox();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliRTUOpaqueHit : public MaliMetricBase {
public:
  G620_MaliRTUOpaqueHit();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliRTUNonOpaqueHit : public MaliMetricBase {
public:
  G620_MaliRTUNonOpaqueHit();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G620_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G620_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G620_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G620_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G620_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G620_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G620_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G620_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G620_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G620_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G620_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G620_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G620_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G620_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G620_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G620_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G620_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G620_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G620Metrics : public GxxBase {
public:
  G620Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G620_METRICS_H
