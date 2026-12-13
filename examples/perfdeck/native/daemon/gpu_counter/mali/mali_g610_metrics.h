#ifndef HAPPY_ANDROID_DAEMON_MALI_G610_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G610_METRICS_H

#include "mali_metric_base.h"

/** Mali G610 metrics generated from HTML reference. */


class G610_MaliGPUActiveCy : public MaliMetricBase {
public:
  G610_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliGPUAnyQueueActiveCy : public MaliMetricBase {
public:
  G610_MaliGPUAnyQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliCompQueueActiveCy : public MaliMetricBase {
public:
  G610_MaliCompQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliVertQueueActiveCy : public MaliMetricBase {
public:
  G610_MaliVertQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragQueueActiveCy : public MaliMetricBase {
public:
  G610_MaliFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliCompQueueUtil : public MaliMetricBase {
public:
  G610_MaliCompQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliVertQueueUtil : public MaliMetricBase {
public:
  G610_MaliVertQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragQueueUtil : public MaliMetricBase {
public:
  G610_MaliFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliExtBusRdBy : public MaliMetricBase {
public:
  G610_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliExtBusWrBy : public MaliMetricBase {
public:
  G610_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G610_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G610_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G610_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G610_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G610_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G610_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G610_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G610_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G610_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G610_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G610_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G610_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G610_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliGeomFaceXYPlaneCullPrim : public MaliMetricBase {
public:
  G610_MaliGeomFaceXYPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliGeomZPlaneCullPrim : public MaliMetricBase {
public:
  G610_MaliGeomZPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G610_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G610_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliGeomFaceXYPlaneCullRate : public MaliMetricBase {
public:
  G610_MaliGeomFaceXYPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliGeomZPlaneCullRate : public MaliMetricBase {
public:
  G610_MaliGeomZPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G610_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G610_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliGeomVarShadThread : public MaliMetricBase {
public:
  G610_MaliGeomVarShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G610_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliGeomVarShadThreadPerPrim : public MaliMetricBase {
public:
  G610_MaliGeomVarShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliGPUPix : public MaliMetricBase {
public:
  G610_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragOverdraw : public MaliMetricBase {
public:
  G610_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G610_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G610_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragThroughputCy : public MaliMetricBase {
public:
  G610_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliAnyActiveCy : public MaliMetricBase {
public:
  G610_MaliAnyActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliNonFragActiveCy : public MaliMetricBase {
public:
  G610_MaliNonFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragActiveCy : public MaliMetricBase {
public:
  G610_MaliFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G610_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliCoreActiveCy : public MaliMetricBase {
public:
  G610_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliNonFragUtil : public MaliMetricBase {
public:
  G610_MaliNonFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragUtil : public MaliMetricBase {
public:
  G610_MaliFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G610_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliCoreUtil : public MaliMetricBase {
public:
  G610_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliAnyUtil : public MaliMetricBase {
public:
  G610_MaliAnyUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragRastPrim : public MaliMetricBase {
public:
  G610_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragRastQd : public MaliMetricBase {
public:
  G610_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragRastPartQd : public MaliMetricBase {
public:
  G610_MaliFragRastPartQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragShadedQd : public MaliMetricBase {
public:
  G610_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G610_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G610_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G610_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragFPKKillQd : public MaliMetricBase {
public:
  G610_MaliFragFPKKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G610_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G610_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragEZSKillRate : public MaliMetricBase {
public:
  G610_MaliFragEZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragEZSTestRate : public MaliMetricBase {
public:
  G610_MaliFragEZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragEZSUpdateRate : public MaliMetricBase {
public:
  G610_MaliFragEZSUpdateRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragOpaqueQdRate : public MaliMetricBase {
public:
  G610_MaliFragOpaqueQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragFPKKillRate : public MaliMetricBase {
public:
  G610_MaliFragFPKKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G610_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G610_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragTransparentQd : public MaliMetricBase {
public:
  G610_MaliFragTransparentQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragOpaqueQd : public MaliMetricBase {
public:
  G610_MaliFragOpaqueQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragRastPartQdRate : public MaliMetricBase {
public:
  G610_MaliFragRastPartQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragTileKillRate : public MaliMetricBase {
public:
  G610_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliALUUtil : public MaliMetricBase {
public:
  G610_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliLSUtil : public MaliMetricBase {
public:
  G610_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliVarUtil : public MaliMetricBase {
public:
  G610_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliTexUtil : public MaliMetricBase {
public:
  G610_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliNonFragWarp : public MaliMetricBase {
public:
  G610_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragWarp : public MaliMetricBase {
public:
  G610_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliCoreFullWarp : public MaliMetricBase {
public:
  G610_MaliCoreFullWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliCoreAllRegsWarp : public MaliMetricBase {
public:
  G610_MaliCoreAllRegsWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliNonFragThread : public MaliMetricBase {
public:
  G610_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliFragThread : public MaliMetricBase {
public:
  G610_MaliFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliCoreFullWarpRate : public MaliMetricBase {
public:
  G610_MaliCoreFullWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliCoreAllRegsWarpRate : public MaliMetricBase {
public:
  G610_MaliCoreAllRegsWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G610_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliEngSWBlendRate : public MaliMetricBase {
public:
  G610_MaliEngSWBlendRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliALUIssueCy : public MaliMetricBase {
public:
  G610_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliEngArithInstr : public MaliMetricBase {
public:
  G610_MaliEngArithInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G610_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliLSIssueCy : public MaliMetricBase {
public:
  G610_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliLSRdCy : public MaliMetricBase {
public:
  G610_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliLSWrCy : public MaliMetricBase {
public:
  G610_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliLSAtomic : public MaliMetricBase {
public:
  G610_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliVarIssueCy : public MaliMetricBase {
public:
  G610_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliVar16IssueCy : public MaliMetricBase {
public:
  G610_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliVar32IssueCy : public MaliMetricBase {
public:
  G610_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliTexSample : public MaliMetricBase {
public:
  G610_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliTexQuads : public MaliMetricBase {
public:
  G610_MaliTexQuads();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliTexIssueCy : public MaliMetricBase {
public:
  G610_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G610_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliTexFullBiFiltCy : public MaliMetricBase {
public:
  G610_MaliTexFullBiFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliTexFullTriFiltCy : public MaliMetricBase {
public:
  G610_MaliTexFullTriFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliTexDescStallCy : public MaliMetricBase {
public:
  G610_MaliTexDescStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliTexDataFetchStallCy : public MaliMetricBase {
public:
  G610_MaliTexDataFetchStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliTexFiltStallCy : public MaliMetricBase {
public:
  G610_MaliTexFiltStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliTexFiltFullRate : public MaliMetricBase {
public:
  G610_MaliTexFiltFullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliTexCPI : public MaliMetricBase {
public:
  G610_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliTexInBusUtil : public MaliMetricBase {
public:
  G610_MaliTexInBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliTexOutBusUtil : public MaliMetricBase {
public:
  G610_MaliTexOutBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G610_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G610_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G610_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G610_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G610_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G610_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G610_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G610_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G610_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G610_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G610_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G610_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G610_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G610_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliGeomPosShadTask : public MaliMetricBase {
public:
  G610_MaliGeomPosShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliGeomVarShadTask : public MaliMetricBase {
public:
  G610_MaliGeomVarShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliTilerPosCacheHitRate : public MaliMetricBase {
public:
  G610_MaliTilerPosCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliTilerVarCacheHitRate : public MaliMetricBase {
public:
  G610_MaliTilerVarCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G610_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G610_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G610_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G610_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G610Metrics : public GxxBase {
public:
  G610Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G610_METRICS_H
