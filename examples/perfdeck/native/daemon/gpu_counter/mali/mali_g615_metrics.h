#ifndef HAPPY_ANDROID_DAEMON_MALI_G615_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G615_METRICS_H

#include "mali_metric_base.h"

/** Mali G615 metrics generated from HTML reference. */


class G615_MaliGPUActiveCy : public MaliMetricBase {
public:
  G615_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliGPUAnyQueueActiveCy : public MaliMetricBase {
public:
  G615_MaliGPUAnyQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliCompQueueActiveCy : public MaliMetricBase {
public:
  G615_MaliCompQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliVertQueueActiveCy : public MaliMetricBase {
public:
  G615_MaliVertQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragQueueActiveCy : public MaliMetricBase {
public:
  G615_MaliFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliCompQueueUtil : public MaliMetricBase {
public:
  G615_MaliCompQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliVertQueueUtil : public MaliMetricBase {
public:
  G615_MaliVertQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragQueueUtil : public MaliMetricBase {
public:
  G615_MaliFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliExtBusRdBy : public MaliMetricBase {
public:
  G615_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliExtBusWrBy : public MaliMetricBase {
public:
  G615_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G615_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G615_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G615_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G615_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G615_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G615_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G615_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G615_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G615_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G615_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G615_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G615_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G615_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliGeomFaceCullPrim : public MaliMetricBase {
public:
  G615_MaliGeomFaceCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliGeomPlaneCullPrim : public MaliMetricBase {
public:
  G615_MaliGeomPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G615_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G615_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliGeomFaceCullRate : public MaliMetricBase {
public:
  G615_MaliGeomFaceCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliGeomPlaneCullRate : public MaliMetricBase {
public:
  G615_MaliGeomPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G615_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G615_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliGeomVarShadThread : public MaliMetricBase {
public:
  G615_MaliGeomVarShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G615_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliGeomVarShadThreadPerPrim : public MaliMetricBase {
public:
  G615_MaliGeomVarShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliGPUPix : public MaliMetricBase {
public:
  G615_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragOverdraw : public MaliMetricBase {
public:
  G615_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G615_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G615_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragThroughputCy : public MaliMetricBase {
public:
  G615_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliAnyActiveCy : public MaliMetricBase {
public:
  G615_MaliAnyActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliNonFragActiveCy : public MaliMetricBase {
public:
  G615_MaliNonFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragActiveCy : public MaliMetricBase {
public:
  G615_MaliFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G615_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliCoreActiveCy : public MaliMetricBase {
public:
  G615_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliNonFragUtil : public MaliMetricBase {
public:
  G615_MaliNonFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragUtil : public MaliMetricBase {
public:
  G615_MaliFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G615_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliCoreUtil : public MaliMetricBase {
public:
  G615_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliAnyUtil : public MaliMetricBase {
public:
  G615_MaliAnyUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragRastPrim : public MaliMetricBase {
public:
  G615_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragRastQd : public MaliMetricBase {
public:
  G615_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragRastPartQd : public MaliMetricBase {
public:
  G615_MaliFragRastPartQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragRastCoarseQd : public MaliMetricBase {
public:
  G615_MaliFragRastCoarseQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragShadedQd : public MaliMetricBase {
public:
  G615_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G615_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G615_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G615_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragFPKKillQd : public MaliMetricBase {
public:
  G615_MaliFragFPKKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G615_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G615_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragEZSKillRate : public MaliMetricBase {
public:
  G615_MaliFragEZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragEZSTestRate : public MaliMetricBase {
public:
  G615_MaliFragEZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragEZSUpdateRate : public MaliMetricBase {
public:
  G615_MaliFragEZSUpdateRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragOpaqueQdRate : public MaliMetricBase {
public:
  G615_MaliFragOpaqueQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragFPKKillRate : public MaliMetricBase {
public:
  G615_MaliFragFPKKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G615_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G615_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragTransparentQd : public MaliMetricBase {
public:
  G615_MaliFragTransparentQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragOpaqueQd : public MaliMetricBase {
public:
  G615_MaliFragOpaqueQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragShadRate : public MaliMetricBase {
public:
  G615_MaliFragShadRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragRastPartQdRate : public MaliMetricBase {
public:
  G615_MaliFragRastPartQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragTileKillRate : public MaliMetricBase {
public:
  G615_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliALUUtil : public MaliMetricBase {
public:
  G615_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliLSUtil : public MaliMetricBase {
public:
  G615_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliVarUtil : public MaliMetricBase {
public:
  G615_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliTexUtil : public MaliMetricBase {
public:
  G615_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliRTUUtil : public MaliMetricBase {
public:
  G615_MaliRTUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliNonFragWarp : public MaliMetricBase {
public:
  G615_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragWarp : public MaliMetricBase {
public:
  G615_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliCoreFullWarp : public MaliMetricBase {
public:
  G615_MaliCoreFullWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliCoreAllRegsWarp : public MaliMetricBase {
public:
  G615_MaliCoreAllRegsWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliNonFragThread : public MaliMetricBase {
public:
  G615_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliFragThread : public MaliMetricBase {
public:
  G615_MaliFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliCoreFragWarpOcc : public MaliMetricBase {
public:
  G615_MaliCoreFragWarpOcc();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliCoreFullWarpRate : public MaliMetricBase {
public:
  G615_MaliCoreFullWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliCoreAllRegsWarpRate : public MaliMetricBase {
public:
  G615_MaliCoreAllRegsWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G615_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliEngNarrowInstrRate : public MaliMetricBase {
public:
  G615_MaliEngNarrowInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliEngSWBlendRate : public MaliMetricBase {
public:
  G615_MaliEngSWBlendRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliALUIssueCy : public MaliMetricBase {
public:
  G615_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliEngArithInstr : public MaliMetricBase {
public:
  G615_MaliEngArithInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G615_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliEngNarrowInstr : public MaliMetricBase {
public:
  G615_MaliEngNarrowInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliLSIssueCy : public MaliMetricBase {
public:
  G615_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliLSRdCy : public MaliMetricBase {
public:
  G615_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliLSWrCy : public MaliMetricBase {
public:
  G615_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliLSAtomic : public MaliMetricBase {
public:
  G615_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliVarIssueCy : public MaliMetricBase {
public:
  G615_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliVar16IssueCy : public MaliMetricBase {
public:
  G615_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliVar32IssueCy : public MaliMetricBase {
public:
  G615_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliTexSample : public MaliMetricBase {
public:
  G615_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliTexQuads : public MaliMetricBase {
public:
  G615_MaliTexQuads();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliTexIssueCy : public MaliMetricBase {
public:
  G615_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G615_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliTexFullBiFiltCy : public MaliMetricBase {
public:
  G615_MaliTexFullBiFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliTexFullTriFiltCy : public MaliMetricBase {
public:
  G615_MaliTexFullTriFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliTexDescStallCy : public MaliMetricBase {
public:
  G615_MaliTexDescStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliTexDataFetchStallCy : public MaliMetricBase {
public:
  G615_MaliTexDataFetchStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliTexFiltStallCy : public MaliMetricBase {
public:
  G615_MaliTexFiltStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliTexFiltFullRate : public MaliMetricBase {
public:
  G615_MaliTexFiltFullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliTexCPI : public MaliMetricBase {
public:
  G615_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliTexInBusUtil : public MaliMetricBase {
public:
  G615_MaliTexInBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliTexOutBusUtil : public MaliMetricBase {
public:
  G615_MaliTexOutBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliRTUIssueCy : public MaliMetricBase {
public:
  G615_MaliRTUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliRTUBoxIssueCy : public MaliMetricBase {
public:
  G615_MaliRTUBoxIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliRTUTriIssueCy : public MaliMetricBase {
public:
  G615_MaliRTUTriIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliRTURay : public MaliMetricBase {
public:
  G615_MaliRTURay();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliRTUFirstHitTerm : public MaliMetricBase {
public:
  G615_MaliRTUFirstHitTerm();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliRTUMiss : public MaliMetricBase {
public:
  G615_MaliRTUMiss();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliRTUTriBin1 : public MaliMetricBase {
public:
  G615_MaliRTUTriBin1();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliRTUTriBin5 : public MaliMetricBase {
public:
  G615_MaliRTUTriBin5();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliRTUTriBin9 : public MaliMetricBase {
public:
  G615_MaliRTUTriBin9();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliRTUTriBin13 : public MaliMetricBase {
public:
  G615_MaliRTUTriBin13();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliRTUBoxBin1 : public MaliMetricBase {
public:
  G615_MaliRTUBoxBin1();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliRTUBoxBin5 : public MaliMetricBase {
public:
  G615_MaliRTUBoxBin5();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliRTUBoxBin9 : public MaliMetricBase {
public:
  G615_MaliRTUBoxBin9();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliRTUBoxBin13 : public MaliMetricBase {
public:
  G615_MaliRTUBoxBin13();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliRTUBox : public MaliMetricBase {
public:
  G615_MaliRTUBox();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliRTUOpaqueHit : public MaliMetricBase {
public:
  G615_MaliRTUOpaqueHit();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliRTUNonOpaqueHit : public MaliMetricBase {
public:
  G615_MaliRTUNonOpaqueHit();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G615_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G615_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G615_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G615_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G615_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G615_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G615_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G615_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G615_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G615_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G615_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G615_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G615_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G615_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliGeomPosShadTask : public MaliMetricBase {
public:
  G615_MaliGeomPosShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliGeomVarShadTask : public MaliMetricBase {
public:
  G615_MaliGeomVarShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliTilerVarCacheHitRate : public MaliMetricBase {
public:
  G615_MaliTilerVarCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G615_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G615_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G615_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G615_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G615Metrics : public GxxBase {
public:
  G615Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G615_METRICS_H
