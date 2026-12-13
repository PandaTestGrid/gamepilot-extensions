#ifndef HAPPY_ANDROID_DAEMON_MALI_G310_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G310_METRICS_H

#include "mali_metric_base.h"

/** Mali G310 metrics generated from HTML reference. */


class G310_MaliGPUActiveCy : public MaliMetricBase {
public:
  G310_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliGPUAnyQueueActiveCy : public MaliMetricBase {
public:
  G310_MaliGPUAnyQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliCompQueueActiveCy : public MaliMetricBase {
public:
  G310_MaliCompQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliVertQueueActiveCy : public MaliMetricBase {
public:
  G310_MaliVertQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragQueueActiveCy : public MaliMetricBase {
public:
  G310_MaliFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliCompQueueUtil : public MaliMetricBase {
public:
  G310_MaliCompQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliVertQueueUtil : public MaliMetricBase {
public:
  G310_MaliVertQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragQueueUtil : public MaliMetricBase {
public:
  G310_MaliFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliExtBusRdBy : public MaliMetricBase {
public:
  G310_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliExtBusWrBy : public MaliMetricBase {
public:
  G310_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G310_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G310_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G310_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G310_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G310_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G310_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G310_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G310_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G310_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G310_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G310_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G310_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G310_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliGeomFaceXYPlaneCullPrim : public MaliMetricBase {
public:
  G310_MaliGeomFaceXYPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliGeomZPlaneCullPrim : public MaliMetricBase {
public:
  G310_MaliGeomZPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G310_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G310_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliGeomFaceXYPlaneCullRate : public MaliMetricBase {
public:
  G310_MaliGeomFaceXYPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliGeomZPlaneCullRate : public MaliMetricBase {
public:
  G310_MaliGeomZPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G310_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G310_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliGeomVarShadThread : public MaliMetricBase {
public:
  G310_MaliGeomVarShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G310_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliGeomVarShadThreadPerPrim : public MaliMetricBase {
public:
  G310_MaliGeomVarShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliGPUPix : public MaliMetricBase {
public:
  G310_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragOverdraw : public MaliMetricBase {
public:
  G310_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G310_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G310_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragThroughputCy : public MaliMetricBase {
public:
  G310_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliAnyActiveCy : public MaliMetricBase {
public:
  G310_MaliAnyActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliNonFragActiveCy : public MaliMetricBase {
public:
  G310_MaliNonFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragActiveCy : public MaliMetricBase {
public:
  G310_MaliFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G310_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliCoreActiveCy : public MaliMetricBase {
public:
  G310_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliNonFragUtil : public MaliMetricBase {
public:
  G310_MaliNonFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragUtil : public MaliMetricBase {
public:
  G310_MaliFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G310_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliCoreUtil : public MaliMetricBase {
public:
  G310_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliAnyUtil : public MaliMetricBase {
public:
  G310_MaliAnyUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragRastPrim : public MaliMetricBase {
public:
  G310_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragRastQd : public MaliMetricBase {
public:
  G310_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragRastPartQd : public MaliMetricBase {
public:
  G310_MaliFragRastPartQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragShadedQd : public MaliMetricBase {
public:
  G310_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G310_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G310_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G310_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragFPKKillQd : public MaliMetricBase {
public:
  G310_MaliFragFPKKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G310_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G310_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragEZSKillRate : public MaliMetricBase {
public:
  G310_MaliFragEZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragEZSTestRate : public MaliMetricBase {
public:
  G310_MaliFragEZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragEZSUpdateRate : public MaliMetricBase {
public:
  G310_MaliFragEZSUpdateRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragOpaqueQdRate : public MaliMetricBase {
public:
  G310_MaliFragOpaqueQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragFPKKillRate : public MaliMetricBase {
public:
  G310_MaliFragFPKKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G310_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G310_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragTransparentQd : public MaliMetricBase {
public:
  G310_MaliFragTransparentQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragOpaqueQd : public MaliMetricBase {
public:
  G310_MaliFragOpaqueQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragRastPartQdRate : public MaliMetricBase {
public:
  G310_MaliFragRastPartQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragTileKillRate : public MaliMetricBase {
public:
  G310_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliALUUtil : public MaliMetricBase {
public:
  G310_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliLSUtil : public MaliMetricBase {
public:
  G310_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliVarUtil : public MaliMetricBase {
public:
  G310_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliTexUtil : public MaliMetricBase {
public:
  G310_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliNonFragWarp : public MaliMetricBase {
public:
  G310_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragWarp : public MaliMetricBase {
public:
  G310_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliCoreFullWarp : public MaliMetricBase {
public:
  G310_MaliCoreFullWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliCoreAllRegsWarp : public MaliMetricBase {
public:
  G310_MaliCoreAllRegsWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliNonFragThread : public MaliMetricBase {
public:
  G310_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliFragThread : public MaliMetricBase {
public:
  G310_MaliFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliCoreFullWarpRate : public MaliMetricBase {
public:
  G310_MaliCoreFullWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliCoreAllRegsWarpRate : public MaliMetricBase {
public:
  G310_MaliCoreAllRegsWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G310_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliEngSWBlendRate : public MaliMetricBase {
public:
  G310_MaliEngSWBlendRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliALUIssueCy : public MaliMetricBase {
public:
  G310_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliEngArithInstr : public MaliMetricBase {
public:
  G310_MaliEngArithInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G310_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliLSIssueCy : public MaliMetricBase {
public:
  G310_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliLSRdCy : public MaliMetricBase {
public:
  G310_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliLSWrCy : public MaliMetricBase {
public:
  G310_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliLSAtomic : public MaliMetricBase {
public:
  G310_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliVarIssueCy : public MaliMetricBase {
public:
  G310_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliVar16IssueCy : public MaliMetricBase {
public:
  G310_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliVar32IssueCy : public MaliMetricBase {
public:
  G310_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliTexSample : public MaliMetricBase {
public:
  G310_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliTexQuads : public MaliMetricBase {
public:
  G310_MaliTexQuads();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliTexIssueCy : public MaliMetricBase {
public:
  G310_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G310_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliTexFullBiFiltCy : public MaliMetricBase {
public:
  G310_MaliTexFullBiFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliTexFullTriFiltCy : public MaliMetricBase {
public:
  G310_MaliTexFullTriFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliTexDescStallCy : public MaliMetricBase {
public:
  G310_MaliTexDescStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliTexDataFetchStallCy : public MaliMetricBase {
public:
  G310_MaliTexDataFetchStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliTexFiltStallCy : public MaliMetricBase {
public:
  G310_MaliTexFiltStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliTexFiltFullRate : public MaliMetricBase {
public:
  G310_MaliTexFiltFullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliTexCPI : public MaliMetricBase {
public:
  G310_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliTexInBusUtil : public MaliMetricBase {
public:
  G310_MaliTexInBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliTexOutBusUtil : public MaliMetricBase {
public:
  G310_MaliTexOutBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G310_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G310_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G310_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G310_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G310_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G310_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G310_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G310_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G310_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G310_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G310_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G310_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G310_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G310_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliGeomPosShadTask : public MaliMetricBase {
public:
  G310_MaliGeomPosShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliGeomVarShadTask : public MaliMetricBase {
public:
  G310_MaliGeomVarShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliTilerPosCacheHitRate : public MaliMetricBase {
public:
  G310_MaliTilerPosCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliTilerVarCacheHitRate : public MaliMetricBase {
public:
  G310_MaliTilerVarCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G310_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G310_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G310_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G310_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G310Metrics : public GxxBase {
public:
  G310Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G310_METRICS_H
