#ifndef HAPPY_ANDROID_DAEMON_MALI_G510_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G510_METRICS_H

#include "mali_metric_base.h"

/** Mali G510 metrics generated from HTML reference. */


class G510_MaliGPUActiveCy : public MaliMetricBase {
public:
  G510_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliGPUAnyQueueActiveCy : public MaliMetricBase {
public:
  G510_MaliGPUAnyQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliCompQueueActiveCy : public MaliMetricBase {
public:
  G510_MaliCompQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliVertQueueActiveCy : public MaliMetricBase {
public:
  G510_MaliVertQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragQueueActiveCy : public MaliMetricBase {
public:
  G510_MaliFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliCompQueueUtil : public MaliMetricBase {
public:
  G510_MaliCompQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliVertQueueUtil : public MaliMetricBase {
public:
  G510_MaliVertQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragQueueUtil : public MaliMetricBase {
public:
  G510_MaliFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliExtBusRdBy : public MaliMetricBase {
public:
  G510_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliExtBusWrBy : public MaliMetricBase {
public:
  G510_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G510_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G510_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G510_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G510_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G510_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G510_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G510_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G510_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G510_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G510_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G510_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G510_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G510_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliGeomFaceXYPlaneCullPrim : public MaliMetricBase {
public:
  G510_MaliGeomFaceXYPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliGeomZPlaneCullPrim : public MaliMetricBase {
public:
  G510_MaliGeomZPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G510_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G510_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliGeomFaceXYPlaneCullRate : public MaliMetricBase {
public:
  G510_MaliGeomFaceXYPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliGeomZPlaneCullRate : public MaliMetricBase {
public:
  G510_MaliGeomZPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G510_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G510_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliGeomVarShadThread : public MaliMetricBase {
public:
  G510_MaliGeomVarShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G510_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliGeomVarShadThreadPerPrim : public MaliMetricBase {
public:
  G510_MaliGeomVarShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliGPUPix : public MaliMetricBase {
public:
  G510_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragOverdraw : public MaliMetricBase {
public:
  G510_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G510_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G510_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragThroughputCy : public MaliMetricBase {
public:
  G510_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliAnyActiveCy : public MaliMetricBase {
public:
  G510_MaliAnyActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliNonFragActiveCy : public MaliMetricBase {
public:
  G510_MaliNonFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragActiveCy : public MaliMetricBase {
public:
  G510_MaliFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G510_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliCoreActiveCy : public MaliMetricBase {
public:
  G510_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliNonFragUtil : public MaliMetricBase {
public:
  G510_MaliNonFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragUtil : public MaliMetricBase {
public:
  G510_MaliFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G510_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliCoreUtil : public MaliMetricBase {
public:
  G510_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliAnyUtil : public MaliMetricBase {
public:
  G510_MaliAnyUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragRastPrim : public MaliMetricBase {
public:
  G510_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragRastQd : public MaliMetricBase {
public:
  G510_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragRastPartQd : public MaliMetricBase {
public:
  G510_MaliFragRastPartQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragShadedQd : public MaliMetricBase {
public:
  G510_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G510_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G510_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G510_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragFPKKillQd : public MaliMetricBase {
public:
  G510_MaliFragFPKKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G510_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G510_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragEZSKillRate : public MaliMetricBase {
public:
  G510_MaliFragEZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragEZSTestRate : public MaliMetricBase {
public:
  G510_MaliFragEZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragEZSUpdateRate : public MaliMetricBase {
public:
  G510_MaliFragEZSUpdateRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragOpaqueQdRate : public MaliMetricBase {
public:
  G510_MaliFragOpaqueQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragFPKKillRate : public MaliMetricBase {
public:
  G510_MaliFragFPKKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G510_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G510_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragTransparentQd : public MaliMetricBase {
public:
  G510_MaliFragTransparentQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragOpaqueQd : public MaliMetricBase {
public:
  G510_MaliFragOpaqueQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragRastPartQdRate : public MaliMetricBase {
public:
  G510_MaliFragRastPartQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragTileKillRate : public MaliMetricBase {
public:
  G510_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliALUUtil : public MaliMetricBase {
public:
  G510_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliLSUtil : public MaliMetricBase {
public:
  G510_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliVarUtil : public MaliMetricBase {
public:
  G510_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliTexUtil : public MaliMetricBase {
public:
  G510_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliNonFragWarp : public MaliMetricBase {
public:
  G510_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragWarp : public MaliMetricBase {
public:
  G510_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliCoreFullWarp : public MaliMetricBase {
public:
  G510_MaliCoreFullWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliCoreAllRegsWarp : public MaliMetricBase {
public:
  G510_MaliCoreAllRegsWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliNonFragThread : public MaliMetricBase {
public:
  G510_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliFragThread : public MaliMetricBase {
public:
  G510_MaliFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliCoreFullWarpRate : public MaliMetricBase {
public:
  G510_MaliCoreFullWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliCoreAllRegsWarpRate : public MaliMetricBase {
public:
  G510_MaliCoreAllRegsWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G510_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliEngSWBlendRate : public MaliMetricBase {
public:
  G510_MaliEngSWBlendRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliALUIssueCy : public MaliMetricBase {
public:
  G510_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliEngArithInstr : public MaliMetricBase {
public:
  G510_MaliEngArithInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G510_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliLSIssueCy : public MaliMetricBase {
public:
  G510_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliLSRdCy : public MaliMetricBase {
public:
  G510_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliLSWrCy : public MaliMetricBase {
public:
  G510_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliLSAtomic : public MaliMetricBase {
public:
  G510_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliVarIssueCy : public MaliMetricBase {
public:
  G510_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliVar16IssueCy : public MaliMetricBase {
public:
  G510_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliVar32IssueCy : public MaliMetricBase {
public:
  G510_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliTexSample : public MaliMetricBase {
public:
  G510_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliTexQuads : public MaliMetricBase {
public:
  G510_MaliTexQuads();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliTexIssueCy : public MaliMetricBase {
public:
  G510_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G510_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliTexFullBiFiltCy : public MaliMetricBase {
public:
  G510_MaliTexFullBiFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliTexFullTriFiltCy : public MaliMetricBase {
public:
  G510_MaliTexFullTriFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliTexDescStallCy : public MaliMetricBase {
public:
  G510_MaliTexDescStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliTexDataFetchStallCy : public MaliMetricBase {
public:
  G510_MaliTexDataFetchStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliTexFiltStallCy : public MaliMetricBase {
public:
  G510_MaliTexFiltStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliTexFiltFullRate : public MaliMetricBase {
public:
  G510_MaliTexFiltFullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliTexCPI : public MaliMetricBase {
public:
  G510_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliTexInBusUtil : public MaliMetricBase {
public:
  G510_MaliTexInBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliTexOutBusUtil : public MaliMetricBase {
public:
  G510_MaliTexOutBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G510_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G510_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G510_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G510_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G510_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G510_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G510_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G510_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G510_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G510_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G510_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G510_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G510_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G510_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliGeomPosShadTask : public MaliMetricBase {
public:
  G510_MaliGeomPosShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliGeomVarShadTask : public MaliMetricBase {
public:
  G510_MaliGeomVarShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliTilerPosCacheHitRate : public MaliMetricBase {
public:
  G510_MaliTilerPosCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliTilerVarCacheHitRate : public MaliMetricBase {
public:
  G510_MaliTilerVarCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G510_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G510_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G510_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G510_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G510Metrics : public GxxBase {
public:
  G510Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G510_METRICS_H
