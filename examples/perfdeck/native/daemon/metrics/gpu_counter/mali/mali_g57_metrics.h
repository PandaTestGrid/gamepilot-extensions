#ifndef HAPPY_ANDROID_DAEMON_MALI_G57_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G57_METRICS_H

#include "mali_metric_base.h"

/** Mali G57 metrics generated from HTML reference. */


class G57_MaliGPUActiveCy : public MaliMetricBase {
public:
  G57_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliNonFragQueueActiveCy : public MaliMetricBase {
public:
  G57_MaliNonFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragQueueActiveCy : public MaliMetricBase {
public:
  G57_MaliFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliNonFragQueueUtil : public MaliMetricBase {
public:
  G57_MaliNonFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragQueueUtil : public MaliMetricBase {
public:
  G57_MaliFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliExtBusRdBy : public MaliMetricBase {
public:
  G57_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliExtBusWrBy : public MaliMetricBase {
public:
  G57_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G57_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G57_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G57_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G57_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G57_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G57_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G57_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G57_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G57_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G57_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G57_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G57_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G57_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliGeomFaceXYPlaneCullPrim : public MaliMetricBase {
public:
  G57_MaliGeomFaceXYPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliGeomZPlaneCullPrim : public MaliMetricBase {
public:
  G57_MaliGeomZPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G57_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G57_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliGeomFaceXYPlaneCullRate : public MaliMetricBase {
public:
  G57_MaliGeomFaceXYPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliGeomZPlaneCullRate : public MaliMetricBase {
public:
  G57_MaliGeomZPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G57_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G57_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliGeomVarShadThread : public MaliMetricBase {
public:
  G57_MaliGeomVarShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G57_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliGeomVarShadThreadPerPrim : public MaliMetricBase {
public:
  G57_MaliGeomVarShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliGPUPix : public MaliMetricBase {
public:
  G57_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragOverdraw : public MaliMetricBase {
public:
  G57_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G57_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G57_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragThroughputCy : public MaliMetricBase {
public:
  G57_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliNonFragActiveCy : public MaliMetricBase {
public:
  G57_MaliNonFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragActiveCy : public MaliMetricBase {
public:
  G57_MaliFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G57_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliCoreActiveCy : public MaliMetricBase {
public:
  G57_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliNonFragUtil : public MaliMetricBase {
public:
  G57_MaliNonFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragUtil : public MaliMetricBase {
public:
  G57_MaliFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G57_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliCoreUtil : public MaliMetricBase {
public:
  G57_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragRastPrim : public MaliMetricBase {
public:
  G57_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragRastQd : public MaliMetricBase {
public:
  G57_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragRastPartQd : public MaliMetricBase {
public:
  G57_MaliFragRastPartQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragShadedQd : public MaliMetricBase {
public:
  G57_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G57_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G57_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G57_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragFPKKillQd : public MaliMetricBase {
public:
  G57_MaliFragFPKKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G57_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G57_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragEZSKillRate : public MaliMetricBase {
public:
  G57_MaliFragEZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragEZSTestRate : public MaliMetricBase {
public:
  G57_MaliFragEZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragEZSUpdateRate : public MaliMetricBase {
public:
  G57_MaliFragEZSUpdateRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragOpaqueQdRate : public MaliMetricBase {
public:
  G57_MaliFragOpaqueQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragFPKKillRate : public MaliMetricBase {
public:
  G57_MaliFragFPKKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G57_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G57_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragTransparentQd : public MaliMetricBase {
public:
  G57_MaliFragTransparentQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragOpaqueQd : public MaliMetricBase {
public:
  G57_MaliFragOpaqueQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragRastPartQdRate : public MaliMetricBase {
public:
  G57_MaliFragRastPartQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragTileKillRate : public MaliMetricBase {
public:
  G57_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliALUUtil : public MaliMetricBase {
public:
  G57_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliLSUtil : public MaliMetricBase {
public:
  G57_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliVarUtil : public MaliMetricBase {
public:
  G57_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliTexUtil : public MaliMetricBase {
public:
  G57_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliNonFragWarp : public MaliMetricBase {
public:
  G57_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragWarp : public MaliMetricBase {
public:
  G57_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliCoreFullWarp : public MaliMetricBase {
public:
  G57_MaliCoreFullWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliCoreAllRegsWarp : public MaliMetricBase {
public:
  G57_MaliCoreAllRegsWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliNonFragThread : public MaliMetricBase {
public:
  G57_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliFragThread : public MaliMetricBase {
public:
  G57_MaliFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliCoreFullWarpRate : public MaliMetricBase {
public:
  G57_MaliCoreFullWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliCoreAllRegsWarpRate : public MaliMetricBase {
public:
  G57_MaliCoreAllRegsWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G57_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliEngSWBlendRate : public MaliMetricBase {
public:
  G57_MaliEngSWBlendRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliALUIssueCy : public MaliMetricBase {
public:
  G57_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliEngArithInstr : public MaliMetricBase {
public:
  G57_MaliEngArithInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G57_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliLSIssueCy : public MaliMetricBase {
public:
  G57_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliLSRdCy : public MaliMetricBase {
public:
  G57_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliLSWrCy : public MaliMetricBase {
public:
  G57_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliLSAtomic : public MaliMetricBase {
public:
  G57_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliVarIssueCy : public MaliMetricBase {
public:
  G57_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliVar16IssueCy : public MaliMetricBase {
public:
  G57_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliVar32IssueCy : public MaliMetricBase {
public:
  G57_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliTexSample : public MaliMetricBase {
public:
  G57_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliTexQuads : public MaliMetricBase {
public:
  G57_MaliTexQuads();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliTexIssueCy : public MaliMetricBase {
public:
  G57_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G57_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliTexFullBiFiltCy : public MaliMetricBase {
public:
  G57_MaliTexFullBiFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliTexFullTriFiltCy : public MaliMetricBase {
public:
  G57_MaliTexFullTriFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliTexDescStallCy : public MaliMetricBase {
public:
  G57_MaliTexDescStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliTexDataFetchStallCy : public MaliMetricBase {
public:
  G57_MaliTexDataFetchStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliTexFiltStallCy : public MaliMetricBase {
public:
  G57_MaliTexFiltStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliTexFiltFullRate : public MaliMetricBase {
public:
  G57_MaliTexFiltFullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliTexCPI : public MaliMetricBase {
public:
  G57_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliTexInBusUtil : public MaliMetricBase {
public:
  G57_MaliTexInBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliTexOutBusUtil : public MaliMetricBase {
public:
  G57_MaliTexOutBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G57_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G57_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G57_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G57_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G57_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G57_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G57_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G57_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G57_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G57_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G57_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G57_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G57_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G57_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliGeomPosShadTask : public MaliMetricBase {
public:
  G57_MaliGeomPosShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliGeomVarShadTask : public MaliMetricBase {
public:
  G57_MaliGeomVarShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliTilerPosCacheHitRate : public MaliMetricBase {
public:
  G57_MaliTilerPosCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliTilerVarCacheHitRate : public MaliMetricBase {
public:
  G57_MaliTilerVarCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G57_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G57_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G57_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G57_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G57Metrics : public GxxBase {
public:
  G57Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G57_METRICS_H
