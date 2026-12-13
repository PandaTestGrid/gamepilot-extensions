#ifndef HAPPY_ANDROID_DAEMON_MALI_G715_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G715_METRICS_H

#include "mali_metric_base.h"

/** Mali G715 metrics generated from HTML reference. */


class G715_MaliGPUActiveCy : public MaliMetricBase {
public:
  G715_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliGPUAnyQueueActiveCy : public MaliMetricBase {
public:
  G715_MaliGPUAnyQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliCompQueueActiveCy : public MaliMetricBase {
public:
  G715_MaliCompQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliVertQueueActiveCy : public MaliMetricBase {
public:
  G715_MaliVertQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragQueueActiveCy : public MaliMetricBase {
public:
  G715_MaliFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliCompQueueUtil : public MaliMetricBase {
public:
  G715_MaliCompQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliVertQueueUtil : public MaliMetricBase {
public:
  G715_MaliVertQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragQueueUtil : public MaliMetricBase {
public:
  G715_MaliFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliExtBusRdBy : public MaliMetricBase {
public:
  G715_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliExtBusWrBy : public MaliMetricBase {
public:
  G715_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G715_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G715_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G715_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G715_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G715_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G715_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G715_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G715_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G715_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G715_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G715_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G715_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G715_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliGeomFaceCullPrim : public MaliMetricBase {
public:
  G715_MaliGeomFaceCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliGeomPlaneCullPrim : public MaliMetricBase {
public:
  G715_MaliGeomPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G715_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G715_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliGeomFaceCullRate : public MaliMetricBase {
public:
  G715_MaliGeomFaceCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliGeomPlaneCullRate : public MaliMetricBase {
public:
  G715_MaliGeomPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G715_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G715_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliGeomVarShadThread : public MaliMetricBase {
public:
  G715_MaliGeomVarShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G715_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliGeomVarShadThreadPerPrim : public MaliMetricBase {
public:
  G715_MaliGeomVarShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliGPUPix : public MaliMetricBase {
public:
  G715_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragOverdraw : public MaliMetricBase {
public:
  G715_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G715_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G715_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragThroughputCy : public MaliMetricBase {
public:
  G715_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliAnyActiveCy : public MaliMetricBase {
public:
  G715_MaliAnyActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliNonFragActiveCy : public MaliMetricBase {
public:
  G715_MaliNonFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragActiveCy : public MaliMetricBase {
public:
  G715_MaliFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G715_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliCoreActiveCy : public MaliMetricBase {
public:
  G715_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliNonFragUtil : public MaliMetricBase {
public:
  G715_MaliNonFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragUtil : public MaliMetricBase {
public:
  G715_MaliFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G715_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliCoreUtil : public MaliMetricBase {
public:
  G715_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliAnyUtil : public MaliMetricBase {
public:
  G715_MaliAnyUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragRastPrim : public MaliMetricBase {
public:
  G715_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragRastQd : public MaliMetricBase {
public:
  G715_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragRastPartQd : public MaliMetricBase {
public:
  G715_MaliFragRastPartQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragRastCoarseQd : public MaliMetricBase {
public:
  G715_MaliFragRastCoarseQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragShadedQd : public MaliMetricBase {
public:
  G715_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G715_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G715_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G715_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragFPKKillQd : public MaliMetricBase {
public:
  G715_MaliFragFPKKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G715_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G715_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragEZSKillRate : public MaliMetricBase {
public:
  G715_MaliFragEZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragEZSTestRate : public MaliMetricBase {
public:
  G715_MaliFragEZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragEZSUpdateRate : public MaliMetricBase {
public:
  G715_MaliFragEZSUpdateRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragOpaqueQdRate : public MaliMetricBase {
public:
  G715_MaliFragOpaqueQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragFPKKillRate : public MaliMetricBase {
public:
  G715_MaliFragFPKKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G715_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G715_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragTransparentQd : public MaliMetricBase {
public:
  G715_MaliFragTransparentQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragOpaqueQd : public MaliMetricBase {
public:
  G715_MaliFragOpaqueQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragShadRate : public MaliMetricBase {
public:
  G715_MaliFragShadRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragRastPartQdRate : public MaliMetricBase {
public:
  G715_MaliFragRastPartQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragTileKillRate : public MaliMetricBase {
public:
  G715_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliALUUtil : public MaliMetricBase {
public:
  G715_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliLSUtil : public MaliMetricBase {
public:
  G715_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliVarUtil : public MaliMetricBase {
public:
  G715_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliTexUtil : public MaliMetricBase {
public:
  G715_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliRTUUtil : public MaliMetricBase {
public:
  G715_MaliRTUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliNonFragWarp : public MaliMetricBase {
public:
  G715_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragWarp : public MaliMetricBase {
public:
  G715_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliCoreFullWarp : public MaliMetricBase {
public:
  G715_MaliCoreFullWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliCoreAllRegsWarp : public MaliMetricBase {
public:
  G715_MaliCoreAllRegsWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliNonFragThread : public MaliMetricBase {
public:
  G715_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliFragThread : public MaliMetricBase {
public:
  G715_MaliFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliCoreFragWarpOcc : public MaliMetricBase {
public:
  G715_MaliCoreFragWarpOcc();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliCoreFullWarpRate : public MaliMetricBase {
public:
  G715_MaliCoreFullWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliCoreAllRegsWarpRate : public MaliMetricBase {
public:
  G715_MaliCoreAllRegsWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G715_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliEngNarrowInstrRate : public MaliMetricBase {
public:
  G715_MaliEngNarrowInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliEngSWBlendRate : public MaliMetricBase {
public:
  G715_MaliEngSWBlendRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliALUIssueCy : public MaliMetricBase {
public:
  G715_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliEngArithInstr : public MaliMetricBase {
public:
  G715_MaliEngArithInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G715_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliEngNarrowInstr : public MaliMetricBase {
public:
  G715_MaliEngNarrowInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliLSIssueCy : public MaliMetricBase {
public:
  G715_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliLSRdCy : public MaliMetricBase {
public:
  G715_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliLSWrCy : public MaliMetricBase {
public:
  G715_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliLSAtomic : public MaliMetricBase {
public:
  G715_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliVarIssueCy : public MaliMetricBase {
public:
  G715_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliVar16IssueCy : public MaliMetricBase {
public:
  G715_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliVar32IssueCy : public MaliMetricBase {
public:
  G715_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliTexSample : public MaliMetricBase {
public:
  G715_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliTexQuads : public MaliMetricBase {
public:
  G715_MaliTexQuads();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliTexIssueCy : public MaliMetricBase {
public:
  G715_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G715_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliTexFullBiFiltCy : public MaliMetricBase {
public:
  G715_MaliTexFullBiFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliTexFullTriFiltCy : public MaliMetricBase {
public:
  G715_MaliTexFullTriFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliTexDescStallCy : public MaliMetricBase {
public:
  G715_MaliTexDescStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliTexDataFetchStallCy : public MaliMetricBase {
public:
  G715_MaliTexDataFetchStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliTexFiltStallCy : public MaliMetricBase {
public:
  G715_MaliTexFiltStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliTexFiltFullRate : public MaliMetricBase {
public:
  G715_MaliTexFiltFullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliTexCPI : public MaliMetricBase {
public:
  G715_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliTexInBusUtil : public MaliMetricBase {
public:
  G715_MaliTexInBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliTexOutBusUtil : public MaliMetricBase {
public:
  G715_MaliTexOutBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliRTUIssueCy : public MaliMetricBase {
public:
  G715_MaliRTUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliRTUBoxIssueCy : public MaliMetricBase {
public:
  G715_MaliRTUBoxIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliRTUTriIssueCy : public MaliMetricBase {
public:
  G715_MaliRTUTriIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliRTURay : public MaliMetricBase {
public:
  G715_MaliRTURay();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliRTUFirstHitTerm : public MaliMetricBase {
public:
  G715_MaliRTUFirstHitTerm();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliRTUMiss : public MaliMetricBase {
public:
  G715_MaliRTUMiss();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliRTUTriBin1 : public MaliMetricBase {
public:
  G715_MaliRTUTriBin1();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliRTUTriBin5 : public MaliMetricBase {
public:
  G715_MaliRTUTriBin5();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliRTUTriBin9 : public MaliMetricBase {
public:
  G715_MaliRTUTriBin9();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliRTUTriBin13 : public MaliMetricBase {
public:
  G715_MaliRTUTriBin13();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliRTUBoxBin1 : public MaliMetricBase {
public:
  G715_MaliRTUBoxBin1();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliRTUBoxBin5 : public MaliMetricBase {
public:
  G715_MaliRTUBoxBin5();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliRTUBoxBin9 : public MaliMetricBase {
public:
  G715_MaliRTUBoxBin9();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliRTUBoxBin13 : public MaliMetricBase {
public:
  G715_MaliRTUBoxBin13();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliRTUBox : public MaliMetricBase {
public:
  G715_MaliRTUBox();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliRTUOpaqueHit : public MaliMetricBase {
public:
  G715_MaliRTUOpaqueHit();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliRTUNonOpaqueHit : public MaliMetricBase {
public:
  G715_MaliRTUNonOpaqueHit();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G715_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G715_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G715_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G715_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G715_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G715_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G715_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G715_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G715_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G715_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G715_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G715_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G715_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G715_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliGeomPosShadTask : public MaliMetricBase {
public:
  G715_MaliGeomPosShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliGeomVarShadTask : public MaliMetricBase {
public:
  G715_MaliGeomVarShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliTilerVarCacheHitRate : public MaliMetricBase {
public:
  G715_MaliTilerVarCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G715_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G715_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G715_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G715_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G715Metrics : public GxxBase {
public:
  G715Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G715_METRICS_H
