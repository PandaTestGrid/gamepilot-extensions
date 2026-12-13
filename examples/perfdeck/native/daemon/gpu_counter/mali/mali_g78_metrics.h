#ifndef HAPPY_ANDROID_DAEMON_MALI_G78_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G78_METRICS_H

#include "mali_metric_base.h"

/** Mali G78 metrics generated from HTML reference. */


class G78_MaliGPUActiveCy : public MaliMetricBase {
public:
  G78_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliNonFragQueueActiveCy : public MaliMetricBase {
public:
  G78_MaliNonFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragQueueActiveCy : public MaliMetricBase {
public:
  G78_MaliFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliNonFragQueueUtil : public MaliMetricBase {
public:
  G78_MaliNonFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragQueueUtil : public MaliMetricBase {
public:
  G78_MaliFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliExtBusRdBy : public MaliMetricBase {
public:
  G78_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliExtBusWrBy : public MaliMetricBase {
public:
  G78_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G78_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G78_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G78_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G78_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G78_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G78_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G78_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G78_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G78_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G78_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G78_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G78_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G78_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliGeomFaceXYPlaneCullPrim : public MaliMetricBase {
public:
  G78_MaliGeomFaceXYPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliGeomZPlaneCullPrim : public MaliMetricBase {
public:
  G78_MaliGeomZPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G78_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G78_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliGeomFaceXYPlaneCullRate : public MaliMetricBase {
public:
  G78_MaliGeomFaceXYPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliGeomZPlaneCullRate : public MaliMetricBase {
public:
  G78_MaliGeomZPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G78_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G78_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliGeomVarShadThread : public MaliMetricBase {
public:
  G78_MaliGeomVarShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G78_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliGeomVarShadThreadPerPrim : public MaliMetricBase {
public:
  G78_MaliGeomVarShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliGPUPix : public MaliMetricBase {
public:
  G78_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragOverdraw : public MaliMetricBase {
public:
  G78_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G78_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G78_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragThroughputCy : public MaliMetricBase {
public:
  G78_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliAnyActiveCy : public MaliMetricBase {
public:
  G78_MaliAnyActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliNonFragActiveCy : public MaliMetricBase {
public:
  G78_MaliNonFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragActiveCy : public MaliMetricBase {
public:
  G78_MaliFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G78_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliCoreActiveCy : public MaliMetricBase {
public:
  G78_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliNonFragUtil : public MaliMetricBase {
public:
  G78_MaliNonFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragUtil : public MaliMetricBase {
public:
  G78_MaliFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G78_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliCoreUtil : public MaliMetricBase {
public:
  G78_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliAnyUtil : public MaliMetricBase {
public:
  G78_MaliAnyUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragRastPrim : public MaliMetricBase {
public:
  G78_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragRastQd : public MaliMetricBase {
public:
  G78_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragRastPartQd : public MaliMetricBase {
public:
  G78_MaliFragRastPartQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragShadedQd : public MaliMetricBase {
public:
  G78_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G78_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G78_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G78_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragFPKKillQd : public MaliMetricBase {
public:
  G78_MaliFragFPKKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G78_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G78_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragEZSKillRate : public MaliMetricBase {
public:
  G78_MaliFragEZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragEZSTestRate : public MaliMetricBase {
public:
  G78_MaliFragEZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragEZSUpdateRate : public MaliMetricBase {
public:
  G78_MaliFragEZSUpdateRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragOpaqueQdRate : public MaliMetricBase {
public:
  G78_MaliFragOpaqueQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragFPKKillRate : public MaliMetricBase {
public:
  G78_MaliFragFPKKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G78_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G78_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragTransparentQd : public MaliMetricBase {
public:
  G78_MaliFragTransparentQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragOpaqueQd : public MaliMetricBase {
public:
  G78_MaliFragOpaqueQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragRastPartQdRate : public MaliMetricBase {
public:
  G78_MaliFragRastPartQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragTileKillRate : public MaliMetricBase {
public:
  G78_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliALUUtil : public MaliMetricBase {
public:
  G78_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliLSUtil : public MaliMetricBase {
public:
  G78_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliVarUtil : public MaliMetricBase {
public:
  G78_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliTexUtil : public MaliMetricBase {
public:
  G78_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliNonFragWarp : public MaliMetricBase {
public:
  G78_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragWarp : public MaliMetricBase {
public:
  G78_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliCoreFullWarp : public MaliMetricBase {
public:
  G78_MaliCoreFullWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliCoreAllRegsWarp : public MaliMetricBase {
public:
  G78_MaliCoreAllRegsWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliNonFragThread : public MaliMetricBase {
public:
  G78_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliFragThread : public MaliMetricBase {
public:
  G78_MaliFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliCoreFullWarpRate : public MaliMetricBase {
public:
  G78_MaliCoreFullWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliCoreAllRegsWarpRate : public MaliMetricBase {
public:
  G78_MaliCoreAllRegsWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G78_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliEngSWBlendRate : public MaliMetricBase {
public:
  G78_MaliEngSWBlendRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliALUIssueCy : public MaliMetricBase {
public:
  G78_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliEngArithInstr : public MaliMetricBase {
public:
  G78_MaliEngArithInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G78_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliLSIssueCy : public MaliMetricBase {
public:
  G78_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliLSRdCy : public MaliMetricBase {
public:
  G78_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliLSWrCy : public MaliMetricBase {
public:
  G78_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliLSAtomic : public MaliMetricBase {
public:
  G78_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliVarIssueCy : public MaliMetricBase {
public:
  G78_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliVar16IssueCy : public MaliMetricBase {
public:
  G78_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliVar32IssueCy : public MaliMetricBase {
public:
  G78_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliTexSample : public MaliMetricBase {
public:
  G78_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliTexQuads : public MaliMetricBase {
public:
  G78_MaliTexQuads();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliTexIssueCy : public MaliMetricBase {
public:
  G78_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G78_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliTexFullBiFiltCy : public MaliMetricBase {
public:
  G78_MaliTexFullBiFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliTexFullTriFiltCy : public MaliMetricBase {
public:
  G78_MaliTexFullTriFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliTexDescStallCy : public MaliMetricBase {
public:
  G78_MaliTexDescStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliTexDataFetchStallCy : public MaliMetricBase {
public:
  G78_MaliTexDataFetchStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliTexFiltStallCy : public MaliMetricBase {
public:
  G78_MaliTexFiltStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliTexFiltFullRate : public MaliMetricBase {
public:
  G78_MaliTexFiltFullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliTexCPI : public MaliMetricBase {
public:
  G78_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliTexInBusUtil : public MaliMetricBase {
public:
  G78_MaliTexInBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliTexOutBusUtil : public MaliMetricBase {
public:
  G78_MaliTexOutBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G78_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G78_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G78_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G78_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G78_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G78_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G78_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G78_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G78_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G78_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G78_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G78_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G78_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G78_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliGeomPosShadTask : public MaliMetricBase {
public:
  G78_MaliGeomPosShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliGeomVarShadTask : public MaliMetricBase {
public:
  G78_MaliGeomVarShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliTilerPosCacheHitRate : public MaliMetricBase {
public:
  G78_MaliTilerPosCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliTilerVarCacheHitRate : public MaliMetricBase {
public:
  G78_MaliTilerVarCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G78_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G78_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G78_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G78_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G78Metrics : public GxxBase {
public:
  G78Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G78_METRICS_H
