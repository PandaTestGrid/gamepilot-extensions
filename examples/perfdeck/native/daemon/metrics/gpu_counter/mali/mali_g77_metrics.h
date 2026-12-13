#ifndef HAPPY_ANDROID_DAEMON_MALI_G77_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G77_METRICS_H

#include "mali_metric_base.h"

/** Mali G77 metrics generated from HTML reference. */


class G77_MaliGPUActiveCy : public MaliMetricBase {
public:
  G77_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliNonFragQueueActiveCy : public MaliMetricBase {
public:
  G77_MaliNonFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragQueueActiveCy : public MaliMetricBase {
public:
  G77_MaliFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliNonFragQueueUtil : public MaliMetricBase {
public:
  G77_MaliNonFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragQueueUtil : public MaliMetricBase {
public:
  G77_MaliFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliExtBusRdBy : public MaliMetricBase {
public:
  G77_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliExtBusWrBy : public MaliMetricBase {
public:
  G77_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G77_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G77_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G77_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G77_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G77_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G77_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G77_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G77_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G77_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G77_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G77_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G77_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G77_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliGeomFaceXYPlaneCullPrim : public MaliMetricBase {
public:
  G77_MaliGeomFaceXYPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliGeomZPlaneCullPrim : public MaliMetricBase {
public:
  G77_MaliGeomZPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G77_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G77_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliGeomFaceXYPlaneCullRate : public MaliMetricBase {
public:
  G77_MaliGeomFaceXYPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliGeomZPlaneCullRate : public MaliMetricBase {
public:
  G77_MaliGeomZPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G77_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G77_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliGeomVarShadThread : public MaliMetricBase {
public:
  G77_MaliGeomVarShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G77_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliGeomVarShadThreadPerPrim : public MaliMetricBase {
public:
  G77_MaliGeomVarShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliGPUPix : public MaliMetricBase {
public:
  G77_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragOverdraw : public MaliMetricBase {
public:
  G77_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G77_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G77_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragThroughputCy : public MaliMetricBase {
public:
  G77_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliNonFragActiveCy : public MaliMetricBase {
public:
  G77_MaliNonFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragActiveCy : public MaliMetricBase {
public:
  G77_MaliFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G77_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliCoreActiveCy : public MaliMetricBase {
public:
  G77_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliNonFragUtil : public MaliMetricBase {
public:
  G77_MaliNonFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragUtil : public MaliMetricBase {
public:
  G77_MaliFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G77_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliCoreUtil : public MaliMetricBase {
public:
  G77_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragRastPrim : public MaliMetricBase {
public:
  G77_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragRastQd : public MaliMetricBase {
public:
  G77_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragRastPartQd : public MaliMetricBase {
public:
  G77_MaliFragRastPartQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragShadedQd : public MaliMetricBase {
public:
  G77_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G77_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G77_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G77_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragFPKKillQd : public MaliMetricBase {
public:
  G77_MaliFragFPKKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G77_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G77_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragEZSKillRate : public MaliMetricBase {
public:
  G77_MaliFragEZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragEZSTestRate : public MaliMetricBase {
public:
  G77_MaliFragEZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragEZSUpdateRate : public MaliMetricBase {
public:
  G77_MaliFragEZSUpdateRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragOpaqueQdRate : public MaliMetricBase {
public:
  G77_MaliFragOpaqueQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragFPKKillRate : public MaliMetricBase {
public:
  G77_MaliFragFPKKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G77_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G77_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragTransparentQd : public MaliMetricBase {
public:
  G77_MaliFragTransparentQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragOpaqueQd : public MaliMetricBase {
public:
  G77_MaliFragOpaqueQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragRastPartQdRate : public MaliMetricBase {
public:
  G77_MaliFragRastPartQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragTileKillRate : public MaliMetricBase {
public:
  G77_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliALUUtil : public MaliMetricBase {
public:
  G77_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliLSUtil : public MaliMetricBase {
public:
  G77_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliVarUtil : public MaliMetricBase {
public:
  G77_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliTexUtil : public MaliMetricBase {
public:
  G77_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliNonFragWarp : public MaliMetricBase {
public:
  G77_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragWarp : public MaliMetricBase {
public:
  G77_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliCoreFullWarp : public MaliMetricBase {
public:
  G77_MaliCoreFullWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliCoreAllRegsWarp : public MaliMetricBase {
public:
  G77_MaliCoreAllRegsWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliNonFragThread : public MaliMetricBase {
public:
  G77_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliFragThread : public MaliMetricBase {
public:
  G77_MaliFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliCoreFullWarpRate : public MaliMetricBase {
public:
  G77_MaliCoreFullWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliCoreAllRegsWarpRate : public MaliMetricBase {
public:
  G77_MaliCoreAllRegsWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G77_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliEngSWBlendRate : public MaliMetricBase {
public:
  G77_MaliEngSWBlendRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliALUIssueCy : public MaliMetricBase {
public:
  G77_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliEngArithInstr : public MaliMetricBase {
public:
  G77_MaliEngArithInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G77_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliLSIssueCy : public MaliMetricBase {
public:
  G77_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliLSRdCy : public MaliMetricBase {
public:
  G77_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliLSWrCy : public MaliMetricBase {
public:
  G77_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliLSAtomic : public MaliMetricBase {
public:
  G77_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliVarIssueCy : public MaliMetricBase {
public:
  G77_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliVar16IssueCy : public MaliMetricBase {
public:
  G77_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliVar32IssueCy : public MaliMetricBase {
public:
  G77_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliTexSample : public MaliMetricBase {
public:
  G77_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliTexQuads : public MaliMetricBase {
public:
  G77_MaliTexQuads();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliTexIssueCy : public MaliMetricBase {
public:
  G77_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G77_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliTexFullBiFiltCy : public MaliMetricBase {
public:
  G77_MaliTexFullBiFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliTexFullTriFiltCy : public MaliMetricBase {
public:
  G77_MaliTexFullTriFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliTexDescStallCy : public MaliMetricBase {
public:
  G77_MaliTexDescStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliTexDataFetchStallCy : public MaliMetricBase {
public:
  G77_MaliTexDataFetchStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliTexFiltStallCy : public MaliMetricBase {
public:
  G77_MaliTexFiltStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliTexFiltFullRate : public MaliMetricBase {
public:
  G77_MaliTexFiltFullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliTexCPI : public MaliMetricBase {
public:
  G77_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliTexInBusUtil : public MaliMetricBase {
public:
  G77_MaliTexInBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliTexOutBusUtil : public MaliMetricBase {
public:
  G77_MaliTexOutBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G77_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G77_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G77_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G77_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G77_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G77_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G77_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G77_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G77_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G77_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G77_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G77_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G77_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G77_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliGeomPosShadTask : public MaliMetricBase {
public:
  G77_MaliGeomPosShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliGeomVarShadTask : public MaliMetricBase {
public:
  G77_MaliGeomVarShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliTilerPosCacheHitRate : public MaliMetricBase {
public:
  G77_MaliTilerPosCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliTilerVarCacheHitRate : public MaliMetricBase {
public:
  G77_MaliTilerVarCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G77_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G77_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G77_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G77_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G77Metrics : public GxxBase {
public:
  G77Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G77_METRICS_H
