#ifndef HAPPY_ANDROID_DAEMON_MALI_G68_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G68_METRICS_H

#include "mali_metric_base.h"

/** Mali G68 metrics generated from HTML reference. */


class G68_MaliGPUActiveCy : public MaliMetricBase {
public:
  G68_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliNonFragQueueActiveCy : public MaliMetricBase {
public:
  G68_MaliNonFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragQueueActiveCy : public MaliMetricBase {
public:
  G68_MaliFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliNonFragQueueUtil : public MaliMetricBase {
public:
  G68_MaliNonFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragQueueUtil : public MaliMetricBase {
public:
  G68_MaliFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliExtBusRdBy : public MaliMetricBase {
public:
  G68_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliExtBusWrBy : public MaliMetricBase {
public:
  G68_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G68_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G68_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G68_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G68_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G68_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G68_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G68_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G68_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G68_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G68_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G68_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G68_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G68_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliGeomFaceXYPlaneCullPrim : public MaliMetricBase {
public:
  G68_MaliGeomFaceXYPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliGeomZPlaneCullPrim : public MaliMetricBase {
public:
  G68_MaliGeomZPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G68_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G68_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliGeomFaceXYPlaneCullRate : public MaliMetricBase {
public:
  G68_MaliGeomFaceXYPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliGeomZPlaneCullRate : public MaliMetricBase {
public:
  G68_MaliGeomZPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G68_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G68_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliGeomVarShadThread : public MaliMetricBase {
public:
  G68_MaliGeomVarShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G68_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliGeomVarShadThreadPerPrim : public MaliMetricBase {
public:
  G68_MaliGeomVarShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliGPUPix : public MaliMetricBase {
public:
  G68_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragOverdraw : public MaliMetricBase {
public:
  G68_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G68_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G68_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragThroughputCy : public MaliMetricBase {
public:
  G68_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliAnyActiveCy : public MaliMetricBase {
public:
  G68_MaliAnyActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliNonFragActiveCy : public MaliMetricBase {
public:
  G68_MaliNonFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragActiveCy : public MaliMetricBase {
public:
  G68_MaliFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G68_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliCoreActiveCy : public MaliMetricBase {
public:
  G68_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliNonFragUtil : public MaliMetricBase {
public:
  G68_MaliNonFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragUtil : public MaliMetricBase {
public:
  G68_MaliFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G68_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliCoreUtil : public MaliMetricBase {
public:
  G68_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliAnyUtil : public MaliMetricBase {
public:
  G68_MaliAnyUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragRastPrim : public MaliMetricBase {
public:
  G68_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragRastQd : public MaliMetricBase {
public:
  G68_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragRastPartQd : public MaliMetricBase {
public:
  G68_MaliFragRastPartQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragShadedQd : public MaliMetricBase {
public:
  G68_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G68_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G68_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G68_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragFPKKillQd : public MaliMetricBase {
public:
  G68_MaliFragFPKKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G68_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G68_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragEZSKillRate : public MaliMetricBase {
public:
  G68_MaliFragEZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragEZSTestRate : public MaliMetricBase {
public:
  G68_MaliFragEZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragEZSUpdateRate : public MaliMetricBase {
public:
  G68_MaliFragEZSUpdateRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragOpaqueQdRate : public MaliMetricBase {
public:
  G68_MaliFragOpaqueQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragFPKKillRate : public MaliMetricBase {
public:
  G68_MaliFragFPKKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G68_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G68_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragTransparentQd : public MaliMetricBase {
public:
  G68_MaliFragTransparentQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragOpaqueQd : public MaliMetricBase {
public:
  G68_MaliFragOpaqueQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragRastPartQdRate : public MaliMetricBase {
public:
  G68_MaliFragRastPartQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragTileKillRate : public MaliMetricBase {
public:
  G68_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliALUUtil : public MaliMetricBase {
public:
  G68_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliLSUtil : public MaliMetricBase {
public:
  G68_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliVarUtil : public MaliMetricBase {
public:
  G68_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliTexUtil : public MaliMetricBase {
public:
  G68_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliNonFragWarp : public MaliMetricBase {
public:
  G68_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragWarp : public MaliMetricBase {
public:
  G68_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliCoreFullWarp : public MaliMetricBase {
public:
  G68_MaliCoreFullWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliCoreAllRegsWarp : public MaliMetricBase {
public:
  G68_MaliCoreAllRegsWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliNonFragThread : public MaliMetricBase {
public:
  G68_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliFragThread : public MaliMetricBase {
public:
  G68_MaliFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliCoreFullWarpRate : public MaliMetricBase {
public:
  G68_MaliCoreFullWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliCoreAllRegsWarpRate : public MaliMetricBase {
public:
  G68_MaliCoreAllRegsWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G68_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliEngSWBlendRate : public MaliMetricBase {
public:
  G68_MaliEngSWBlendRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliALUIssueCy : public MaliMetricBase {
public:
  G68_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliEngArithInstr : public MaliMetricBase {
public:
  G68_MaliEngArithInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G68_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliLSIssueCy : public MaliMetricBase {
public:
  G68_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliLSRdCy : public MaliMetricBase {
public:
  G68_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliLSWrCy : public MaliMetricBase {
public:
  G68_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliLSAtomic : public MaliMetricBase {
public:
  G68_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliVarIssueCy : public MaliMetricBase {
public:
  G68_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliVar16IssueCy : public MaliMetricBase {
public:
  G68_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliVar32IssueCy : public MaliMetricBase {
public:
  G68_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliTexSample : public MaliMetricBase {
public:
  G68_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliTexQuads : public MaliMetricBase {
public:
  G68_MaliTexQuads();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliTexIssueCy : public MaliMetricBase {
public:
  G68_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G68_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliTexFullBiFiltCy : public MaliMetricBase {
public:
  G68_MaliTexFullBiFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliTexFullTriFiltCy : public MaliMetricBase {
public:
  G68_MaliTexFullTriFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliTexDescStallCy : public MaliMetricBase {
public:
  G68_MaliTexDescStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliTexDataFetchStallCy : public MaliMetricBase {
public:
  G68_MaliTexDataFetchStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliTexFiltStallCy : public MaliMetricBase {
public:
  G68_MaliTexFiltStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliTexFiltFullRate : public MaliMetricBase {
public:
  G68_MaliTexFiltFullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliTexCPI : public MaliMetricBase {
public:
  G68_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliTexInBusUtil : public MaliMetricBase {
public:
  G68_MaliTexInBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliTexOutBusUtil : public MaliMetricBase {
public:
  G68_MaliTexOutBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G68_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G68_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G68_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G68_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G68_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G68_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G68_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G68_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G68_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G68_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G68_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G68_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G68_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G68_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliGeomPosShadTask : public MaliMetricBase {
public:
  G68_MaliGeomPosShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliGeomVarShadTask : public MaliMetricBase {
public:
  G68_MaliGeomVarShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliTilerPosCacheHitRate : public MaliMetricBase {
public:
  G68_MaliTilerPosCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliTilerVarCacheHitRate : public MaliMetricBase {
public:
  G68_MaliTilerVarCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G68_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G68_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G68_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G68_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G68Metrics : public GxxBase {
public:
  G68Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G68_METRICS_H
