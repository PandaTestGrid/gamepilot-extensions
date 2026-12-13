#ifndef HAPPY_ANDROID_DAEMON_MALI_G710_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G710_METRICS_H

#include "mali_metric_base.h"

/** Mali G710 metrics generated from HTML reference. */


class G710_MaliGPUActiveCy : public MaliMetricBase {
public:
  G710_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliGPUAnyQueueActiveCy : public MaliMetricBase {
public:
  G710_MaliGPUAnyQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliCompQueueActiveCy : public MaliMetricBase {
public:
  G710_MaliCompQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliVertQueueActiveCy : public MaliMetricBase {
public:
  G710_MaliVertQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragQueueActiveCy : public MaliMetricBase {
public:
  G710_MaliFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliCompQueueUtil : public MaliMetricBase {
public:
  G710_MaliCompQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliVertQueueUtil : public MaliMetricBase {
public:
  G710_MaliVertQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragQueueUtil : public MaliMetricBase {
public:
  G710_MaliFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliExtBusRdBy : public MaliMetricBase {
public:
  G710_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliExtBusWrBy : public MaliMetricBase {
public:
  G710_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G710_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G710_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G710_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G710_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G710_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G710_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G710_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G710_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G710_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G710_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G710_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G710_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G710_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliGeomFaceXYPlaneCullPrim : public MaliMetricBase {
public:
  G710_MaliGeomFaceXYPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliGeomZPlaneCullPrim : public MaliMetricBase {
public:
  G710_MaliGeomZPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G710_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G710_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliGeomFaceXYPlaneCullRate : public MaliMetricBase {
public:
  G710_MaliGeomFaceXYPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliGeomZPlaneCullRate : public MaliMetricBase {
public:
  G710_MaliGeomZPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G710_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G710_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliGeomVarShadThread : public MaliMetricBase {
public:
  G710_MaliGeomVarShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G710_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliGeomVarShadThreadPerPrim : public MaliMetricBase {
public:
  G710_MaliGeomVarShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliGPUPix : public MaliMetricBase {
public:
  G710_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragOverdraw : public MaliMetricBase {
public:
  G710_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G710_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G710_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragThroughputCy : public MaliMetricBase {
public:
  G710_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliAnyActiveCy : public MaliMetricBase {
public:
  G710_MaliAnyActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliNonFragActiveCy : public MaliMetricBase {
public:
  G710_MaliNonFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragActiveCy : public MaliMetricBase {
public:
  G710_MaliFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G710_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliCoreActiveCy : public MaliMetricBase {
public:
  G710_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliNonFragUtil : public MaliMetricBase {
public:
  G710_MaliNonFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragUtil : public MaliMetricBase {
public:
  G710_MaliFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G710_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliCoreUtil : public MaliMetricBase {
public:
  G710_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliAnyUtil : public MaliMetricBase {
public:
  G710_MaliAnyUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragRastPrim : public MaliMetricBase {
public:
  G710_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragRastQd : public MaliMetricBase {
public:
  G710_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragRastPartQd : public MaliMetricBase {
public:
  G710_MaliFragRastPartQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragShadedQd : public MaliMetricBase {
public:
  G710_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G710_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G710_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G710_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragFPKKillQd : public MaliMetricBase {
public:
  G710_MaliFragFPKKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G710_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G710_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragEZSKillRate : public MaliMetricBase {
public:
  G710_MaliFragEZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragEZSTestRate : public MaliMetricBase {
public:
  G710_MaliFragEZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragEZSUpdateRate : public MaliMetricBase {
public:
  G710_MaliFragEZSUpdateRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragOpaqueQdRate : public MaliMetricBase {
public:
  G710_MaliFragOpaqueQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragFPKKillRate : public MaliMetricBase {
public:
  G710_MaliFragFPKKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G710_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G710_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragTransparentQd : public MaliMetricBase {
public:
  G710_MaliFragTransparentQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragOpaqueQd : public MaliMetricBase {
public:
  G710_MaliFragOpaqueQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragRastPartQdRate : public MaliMetricBase {
public:
  G710_MaliFragRastPartQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragTileKillRate : public MaliMetricBase {
public:
  G710_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliALUUtil : public MaliMetricBase {
public:
  G710_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliLSUtil : public MaliMetricBase {
public:
  G710_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliVarUtil : public MaliMetricBase {
public:
  G710_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliTexUtil : public MaliMetricBase {
public:
  G710_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliNonFragWarp : public MaliMetricBase {
public:
  G710_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragWarp : public MaliMetricBase {
public:
  G710_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliCoreFullWarp : public MaliMetricBase {
public:
  G710_MaliCoreFullWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliCoreAllRegsWarp : public MaliMetricBase {
public:
  G710_MaliCoreAllRegsWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliNonFragThread : public MaliMetricBase {
public:
  G710_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliFragThread : public MaliMetricBase {
public:
  G710_MaliFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliCoreFullWarpRate : public MaliMetricBase {
public:
  G710_MaliCoreFullWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliCoreAllRegsWarpRate : public MaliMetricBase {
public:
  G710_MaliCoreAllRegsWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G710_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliEngSWBlendRate : public MaliMetricBase {
public:
  G710_MaliEngSWBlendRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliALUIssueCy : public MaliMetricBase {
public:
  G710_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliEngArithInstr : public MaliMetricBase {
public:
  G710_MaliEngArithInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G710_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliLSIssueCy : public MaliMetricBase {
public:
  G710_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliLSRdCy : public MaliMetricBase {
public:
  G710_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliLSWrCy : public MaliMetricBase {
public:
  G710_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliLSAtomic : public MaliMetricBase {
public:
  G710_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliVarIssueCy : public MaliMetricBase {
public:
  G710_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliVar16IssueCy : public MaliMetricBase {
public:
  G710_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliVar32IssueCy : public MaliMetricBase {
public:
  G710_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliTexSample : public MaliMetricBase {
public:
  G710_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliTexQuads : public MaliMetricBase {
public:
  G710_MaliTexQuads();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliTexIssueCy : public MaliMetricBase {
public:
  G710_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G710_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliTexFullBiFiltCy : public MaliMetricBase {
public:
  G710_MaliTexFullBiFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliTexFullTriFiltCy : public MaliMetricBase {
public:
  G710_MaliTexFullTriFiltCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliTexDescStallCy : public MaliMetricBase {
public:
  G710_MaliTexDescStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliTexDataFetchStallCy : public MaliMetricBase {
public:
  G710_MaliTexDataFetchStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliTexFiltStallCy : public MaliMetricBase {
public:
  G710_MaliTexFiltStallCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliTexFiltFullRate : public MaliMetricBase {
public:
  G710_MaliTexFiltFullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliTexCPI : public MaliMetricBase {
public:
  G710_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliTexInBusUtil : public MaliMetricBase {
public:
  G710_MaliTexInBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliTexOutBusUtil : public MaliMetricBase {
public:
  G710_MaliTexOutBusUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G710_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G710_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G710_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G710_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G710_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G710_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G710_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G710_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G710_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G710_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G710_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G710_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G710_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G710_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliGeomPosShadTask : public MaliMetricBase {
public:
  G710_MaliGeomPosShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliGeomVarShadTask : public MaliMetricBase {
public:
  G710_MaliGeomVarShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliTilerPosCacheHitRate : public MaliMetricBase {
public:
  G710_MaliTilerPosCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliTilerVarCacheHitRate : public MaliMetricBase {
public:
  G710_MaliTilerVarCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G710_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G710_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G710_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G710_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G710Metrics : public GxxBase {
public:
  G710Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G710_METRICS_H
