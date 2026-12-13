#ifndef HAPPY_ANDROID_DAEMON_MALI_G720_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G720_METRICS_H

#include "mali_metric_base.h"

/** Mali G720 metrics generated from HTML reference. */


class G720_MaliGPUActiveCy : public MaliMetricBase {
public:
  G720_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliGPUAnyQueueActiveCy : public MaliMetricBase {
public:
  G720_MaliGPUAnyQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliCompQueueActiveCy : public MaliMetricBase {
public:
  G720_MaliCompQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliBinningQueueActiveCy : public MaliMetricBase {
public:
  G720_MaliBinningQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliMainQueueActiveCy : public MaliMetricBase {
public:
  G720_MaliMainQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliCompQueueUtil : public MaliMetricBase {
public:
  G720_MaliCompQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliBinningQueueUtil : public MaliMetricBase {
public:
  G720_MaliBinningQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliMainQueueUtil : public MaliMetricBase {
public:
  G720_MaliMainQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliExtBusRdBy : public MaliMetricBase {
public:
  G720_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliExtBusWrBy : public MaliMetricBase {
public:
  G720_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G720_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G720_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G720_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G720_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G720_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G720_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G720_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G720_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G720_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G720_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G720_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G720_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G720_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliGeomFaceCullPrim : public MaliMetricBase {
public:
  G720_MaliGeomFaceCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliGeomPlaneCullPrim : public MaliMetricBase {
public:
  G720_MaliGeomPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliGeomScissorCullPrim : public MaliMetricBase {
public:
  G720_MaliGeomScissorCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G720_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G720_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliGeomFaceCullRate : public MaliMetricBase {
public:
  G720_MaliGeomFaceCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliGeomPlaneCullRate : public MaliMetricBase {
public:
  G720_MaliGeomPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliGeomScissorCullRate : public MaliMetricBase {
public:
  G720_MaliGeomScissorCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G720_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G720_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G720_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliGPUPix : public MaliMetricBase {
public:
  G720_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragOverdraw : public MaliMetricBase {
public:
  G720_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G720_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G720_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragThroughputCy : public MaliMetricBase {
public:
  G720_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliAnyActiveCy : public MaliMetricBase {
public:
  G720_MaliAnyActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliCompOrBinningActiveCy : public MaliMetricBase {
public:
  G720_MaliCompOrBinningActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliMainActiveCy : public MaliMetricBase {
public:
  G720_MaliMainActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G720_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliCoreActiveCy : public MaliMetricBase {
public:
  G720_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliCompOrBinningUtil : public MaliMetricBase {
public:
  G720_MaliCompOrBinningUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliMainUtil : public MaliMetricBase {
public:
  G720_MaliMainUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G720_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliCoreUtil : public MaliMetricBase {
public:
  G720_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliAnyUtil : public MaliMetricBase {
public:
  G720_MaliAnyUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragRastPrim : public MaliMetricBase {
public:
  G720_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragRastQd : public MaliMetricBase {
public:
  G720_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragRastPartQd : public MaliMetricBase {
public:
  G720_MaliFragRastPartQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragRastCoarseQd : public MaliMetricBase {
public:
  G720_MaliFragRastCoarseQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragShadedQd : public MaliMetricBase {
public:
  G720_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G720_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G720_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G720_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragFPKKillQd : public MaliMetricBase {
public:
  G720_MaliFragFPKKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G720_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G720_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragEZSKillRate : public MaliMetricBase {
public:
  G720_MaliFragEZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragEZSTestRate : public MaliMetricBase {
public:
  G720_MaliFragEZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragEZSUpdateRate : public MaliMetricBase {
public:
  G720_MaliFragEZSUpdateRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragOpaqueQdRate : public MaliMetricBase {
public:
  G720_MaliFragOpaqueQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragFPKKillRate : public MaliMetricBase {
public:
  G720_MaliFragFPKKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G720_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G720_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragTransparentQd : public MaliMetricBase {
public:
  G720_MaliFragTransparentQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragOpaqueQd : public MaliMetricBase {
public:
  G720_MaliFragOpaqueQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragShadRate : public MaliMetricBase {
public:
  G720_MaliFragShadRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragRastPartQdRate : public MaliMetricBase {
public:
  G720_MaliFragRastPartQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragTileKillRate : public MaliMetricBase {
public:
  G720_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliALUUtil : public MaliMetricBase {
public:
  G720_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliLSUtil : public MaliMetricBase {
public:
  G720_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliVarUtil : public MaliMetricBase {
public:
  G720_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliTexUtil : public MaliMetricBase {
public:
  G720_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliRTUUtil : public MaliMetricBase {
public:
  G720_MaliRTUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliNonFragWarp : public MaliMetricBase {
public:
  G720_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragWarp : public MaliMetricBase {
public:
  G720_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliCoreFullWarp : public MaliMetricBase {
public:
  G720_MaliCoreFullWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliCoreAllRegsWarp : public MaliMetricBase {
public:
  G720_MaliCoreAllRegsWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliNonFragThread : public MaliMetricBase {
public:
  G720_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliFragThread : public MaliMetricBase {
public:
  G720_MaliFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliCoreFragWarpOcc : public MaliMetricBase {
public:
  G720_MaliCoreFragWarpOcc();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliCoreFullWarpRate : public MaliMetricBase {
public:
  G720_MaliCoreFullWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliCoreAllRegsWarpRate : public MaliMetricBase {
public:
  G720_MaliCoreAllRegsWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G720_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliEngNarrowInstrRate : public MaliMetricBase {
public:
  G720_MaliEngNarrowInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliEngSWBlendRate : public MaliMetricBase {
public:
  G720_MaliEngSWBlendRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliALUIssueCy : public MaliMetricBase {
public:
  G720_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliEngArithInstr : public MaliMetricBase {
public:
  G720_MaliEngArithInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G720_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliEngNarrowInstr : public MaliMetricBase {
public:
  G720_MaliEngNarrowInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliLSIssueCy : public MaliMetricBase {
public:
  G720_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliLSRdCy : public MaliMetricBase {
public:
  G720_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliLSWrCy : public MaliMetricBase {
public:
  G720_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliLSAtomic : public MaliMetricBase {
public:
  G720_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliVarIssueCy : public MaliMetricBase {
public:
  G720_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliVar16IssueCy : public MaliMetricBase {
public:
  G720_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliVar32IssueCy : public MaliMetricBase {
public:
  G720_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliTexSample : public MaliMetricBase {
public:
  G720_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliTexQuads : public MaliMetricBase {
public:
  G720_MaliTexQuads();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliTexIssueCy : public MaliMetricBase {
public:
  G720_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G720_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliTexDescStallCy : public MaliMetricBase {
public:
  G720_MaliTexDescStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliTexDataFetchStallCy : public MaliMetricBase {
public:
  G720_MaliTexDataFetchStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliTexFiltStallCy : public MaliMetricBase {
public:
  G720_MaliTexFiltStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliTexCPI : public MaliMetricBase {
public:
  G720_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliTexInBusUtil : public MaliMetricBase {
public:
  G720_MaliTexInBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliTexOutBusUtil : public MaliMetricBase {
public:
  G720_MaliTexOutBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliRTUIssueCy : public MaliMetricBase {
public:
  G720_MaliRTUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliRTUBoxIssueCy : public MaliMetricBase {
public:
  G720_MaliRTUBoxIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliRTUTriIssueCy : public MaliMetricBase {
public:
  G720_MaliRTUTriIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliRTURay : public MaliMetricBase {
public:
  G720_MaliRTURay();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliRTUFirstHitTerm : public MaliMetricBase {
public:
  G720_MaliRTUFirstHitTerm();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliRTUMiss : public MaliMetricBase {
public:
  G720_MaliRTUMiss();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliRTUTriBin1 : public MaliMetricBase {
public:
  G720_MaliRTUTriBin1();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliRTUTriBin5 : public MaliMetricBase {
public:
  G720_MaliRTUTriBin5();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliRTUTriBin9 : public MaliMetricBase {
public:
  G720_MaliRTUTriBin9();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliRTUTriBin13 : public MaliMetricBase {
public:
  G720_MaliRTUTriBin13();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliRTUBoxBin1 : public MaliMetricBase {
public:
  G720_MaliRTUBoxBin1();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliRTUBoxBin5 : public MaliMetricBase {
public:
  G720_MaliRTUBoxBin5();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliRTUBoxBin9 : public MaliMetricBase {
public:
  G720_MaliRTUBoxBin9();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliRTUBoxBin13 : public MaliMetricBase {
public:
  G720_MaliRTUBoxBin13();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliRTUBox : public MaliMetricBase {
public:
  G720_MaliRTUBox();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliRTUOpaqueHit : public MaliMetricBase {
public:
  G720_MaliRTUOpaqueHit();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliRTUNonOpaqueHit : public MaliMetricBase {
public:
  G720_MaliRTUNonOpaqueHit();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G720_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G720_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G720_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G720_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G720_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G720_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G720_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G720_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G720_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G720_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G720_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G720_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G720_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G720_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G720_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G720_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G720_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G720_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G720Metrics : public GxxBase {
public:
  G720Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G720_METRICS_H
