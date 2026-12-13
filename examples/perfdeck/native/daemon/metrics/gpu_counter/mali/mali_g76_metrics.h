#ifndef HAPPY_ANDROID_DAEMON_MALI_G76_METRICS_H
#define HAPPY_ANDROID_DAEMON_MALI_G76_METRICS_H

#include "mali_metric_base.h"

/** Mali G76 metrics generated from HTML reference. */


class G76_MaliGPUActiveCy : public MaliMetricBase {
public:
  G76_MaliGPUActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliNonFragQueueActiveCy : public MaliMetricBase {
public:
  G76_MaliNonFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragQueueActiveCy : public MaliMetricBase {
public:
  G76_MaliFragQueueActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliNonFragQueueUtil : public MaliMetricBase {
public:
  G76_MaliNonFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragQueueUtil : public MaliMetricBase {
public:
  G76_MaliFragQueueUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliExtBusRdBy : public MaliMetricBase {
public:
  G76_MaliExtBusRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliExtBusWrBy : public MaliMetricBase {
public:
  G76_MaliExtBusWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliExtBusRdBPS : public MaliMetricBase {
public:
  G76_MaliExtBusRdBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliExtBusWrBPS : public MaliMetricBase {
public:
  G76_MaliExtBusWrBPS();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliExtBusRdStallRate : public MaliMetricBase {
public:
  G76_MaliExtBusRdStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliExtBusWrStallRate : public MaliMetricBase {
public:
  G76_MaliExtBusWrStallRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliExtBusRdLat0 : public MaliMetricBase {
public:
  G76_MaliExtBusRdLat0();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliExtBusRdLat128 : public MaliMetricBase {
public:
  G76_MaliExtBusRdLat128();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliExtBusRdLat192 : public MaliMetricBase {
public:
  G76_MaliExtBusRdLat192();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliExtBusRdLat256 : public MaliMetricBase {
public:
  G76_MaliExtBusRdLat256();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliExtBusRdLat320 : public MaliMetricBase {
public:
  G76_MaliExtBusRdLat320();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliExtBusRdLat384 : public MaliMetricBase {
public:
  G76_MaliExtBusRdLat384();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliGeomTotalPrim : public MaliMetricBase {
public:
  G76_MaliGeomTotalPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliGeomVisiblePrim : public MaliMetricBase {
public:
  G76_MaliGeomVisiblePrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliGeomTotalCullPrim : public MaliMetricBase {
public:
  G76_MaliGeomTotalCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliGeomFaceXYPlaneCullPrim : public MaliMetricBase {
public:
  G76_MaliGeomFaceXYPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliGeomZPlaneCullPrim : public MaliMetricBase {
public:
  G76_MaliGeomZPlaneCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliGeomSampleCullPrim : public MaliMetricBase {
public:
  G76_MaliGeomSampleCullPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliGeomVisibleRate : public MaliMetricBase {
public:
  G76_MaliGeomVisibleRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliGeomFaceXYPlaneCullRate : public MaliMetricBase {
public:
  G76_MaliGeomFaceXYPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliGeomZPlaneCullRate : public MaliMetricBase {
public:
  G76_MaliGeomZPlaneCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliGeomSampleCullRate : public MaliMetricBase {
public:
  G76_MaliGeomSampleCullRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliGeomPosShadThread : public MaliMetricBase {
public:
  G76_MaliGeomPosShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliGeomVarShadThread : public MaliMetricBase {
public:
  G76_MaliGeomVarShadThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliGeomPosShadThreadPerPrim : public MaliMetricBase {
public:
  G76_MaliGeomPosShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliGeomVarShadThreadPerPrim : public MaliMetricBase {
public:
  G76_MaliGeomVarShadThreadPerPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliGPUPix : public MaliMetricBase {
public:
  G76_MaliGPUPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragOverdraw : public MaliMetricBase {
public:
  G76_MaliFragOverdraw();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliGPUCyPerPix : public MaliMetricBase {
public:
  G76_MaliGPUCyPerPix();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliNonFragThroughputCy : public MaliMetricBase {
public:
  G76_MaliNonFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragThroughputCy : public MaliMetricBase {
public:
  G76_MaliFragThroughputCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliNonFragActiveCy : public MaliMetricBase {
public:
  G76_MaliNonFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragActiveCy : public MaliMetricBase {
public:
  G76_MaliFragActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragFPKActiveCy : public MaliMetricBase {
public:
  G76_MaliFragFPKActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliCoreActiveCy : public MaliMetricBase {
public:
  G76_MaliCoreActiveCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliNonFragUtil : public MaliMetricBase {
public:
  G76_MaliNonFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragUtil : public MaliMetricBase {
public:
  G76_MaliFragUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragFPKBUtil : public MaliMetricBase {
public:
  G76_MaliFragFPKBUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliCoreUtil : public MaliMetricBase {
public:
  G76_MaliCoreUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragRastPrim : public MaliMetricBase {
public:
  G76_MaliFragRastPrim();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragRastQd : public MaliMetricBase {
public:
  G76_MaliFragRastQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragShadedQd : public MaliMetricBase {
public:
  G76_MaliFragShadedQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragEZSTestQd : public MaliMetricBase {
public:
  G76_MaliFragEZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragEZSKillQd : public MaliMetricBase {
public:
  G76_MaliFragEZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragEZSUpdateQd : public MaliMetricBase {
public:
  G76_MaliFragEZSUpdateQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragFPKKillQd : public MaliMetricBase {
public:
  G76_MaliFragFPKKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragLZSKillQd : public MaliMetricBase {
public:
  G76_MaliFragLZSKillQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragLZSTestQd : public MaliMetricBase {
public:
  G76_MaliFragLZSTestQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragEZSKillRate : public MaliMetricBase {
public:
  G76_MaliFragEZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragEZSTestRate : public MaliMetricBase {
public:
  G76_MaliFragEZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragEZSUpdateRate : public MaliMetricBase {
public:
  G76_MaliFragEZSUpdateRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragOpaqueQdRate : public MaliMetricBase {
public:
  G76_MaliFragOpaqueQdRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragFPKKillRate : public MaliMetricBase {
public:
  G76_MaliFragFPKKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragLZSKillRate : public MaliMetricBase {
public:
  G76_MaliFragLZSKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragLZSTestRate : public MaliMetricBase {
public:
  G76_MaliFragLZSTestRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragTransparentQd : public MaliMetricBase {
public:
  G76_MaliFragTransparentQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragOpaqueQd : public MaliMetricBase {
public:
  G76_MaliFragOpaqueQd();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragPartWarpRate : public MaliMetricBase {
public:
  G76_MaliFragPartWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragTileKillRate : public MaliMetricBase {
public:
  G76_MaliFragTileKillRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliALUUtil : public MaliMetricBase {
public:
  G76_MaliALUUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliLSUtil : public MaliMetricBase {
public:
  G76_MaliLSUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliVarUtil : public MaliMetricBase {
public:
  G76_MaliVarUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliTexUtil : public MaliMetricBase {
public:
  G76_MaliTexUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliNonFragWarp : public MaliMetricBase {
public:
  G76_MaliNonFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragWarp : public MaliMetricBase {
public:
  G76_MaliFragWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliCoreFullWarp : public MaliMetricBase {
public:
  G76_MaliCoreFullWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragPartWarp : public MaliMetricBase {
public:
  G76_MaliFragPartWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliCoreAllRegsWarp : public MaliMetricBase {
public:
  G76_MaliCoreAllRegsWarp();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliNonFragThread : public MaliMetricBase {
public:
  G76_MaliNonFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliFragThread : public MaliMetricBase {
public:
  G76_MaliFragThread();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliCoreFullWarpRate : public MaliMetricBase {
public:
  G76_MaliCoreFullWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliCoreAllRegsWarpRate : public MaliMetricBase {
public:
  G76_MaliCoreAllRegsWarpRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliEngDivergedInstrRate : public MaliMetricBase {
public:
  G76_MaliEngDivergedInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliALUIssueCy : public MaliMetricBase {
public:
  G76_MaliALUIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliEngInstr : public MaliMetricBase {
public:
  G76_MaliEngInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliEngDivergedInstr : public MaliMetricBase {
public:
  G76_MaliEngDivergedInstr();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliLSIssueCy : public MaliMetricBase {
public:
  G76_MaliLSIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliLSRdCy : public MaliMetricBase {
public:
  G76_MaliLSRdCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliLSWrCy : public MaliMetricBase {
public:
  G76_MaliLSWrCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliLSAtomic : public MaliMetricBase {
public:
  G76_MaliLSAtomic();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliVarIssueCy : public MaliMetricBase {
public:
  G76_MaliVarIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliVar16IssueCy : public MaliMetricBase {
public:
  G76_MaliVar16IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliVar32IssueCy : public MaliMetricBase {
public:
  G76_MaliVar32IssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliTexSample : public MaliMetricBase {
public:
  G76_MaliTexSample();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliTexQuads : public MaliMetricBase {
public:
  G76_MaliTexQuads();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliTexQuadPass : public MaliMetricBase {
public:
  G76_MaliTexQuadPass();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliTexQuadPassDescMiss : public MaliMetricBase {
public:
  G76_MaliTexQuadPassDescMiss();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliTexQuadPassMip : public MaliMetricBase {
public:
  G76_MaliTexQuadPassMip();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliTexQuadPassTri : public MaliMetricBase {
public:
  G76_MaliTexQuadPassTri();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliTexIssueCy : public MaliMetricBase {
public:
  G76_MaliTexIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliTexFiltIssueCy : public MaliMetricBase {
public:
  G76_MaliTexFiltIssueCy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliTexCacheCompressFetchRate : public MaliMetricBase {
public:
  G76_MaliTexCacheCompressFetchRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliTexMipInstrRate : public MaliMetricBase {
public:
  G76_MaliTexMipInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliTexTriInstrRate : public MaliMetricBase {
public:
  G76_MaliTexTriInstrRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliTexCPI : public MaliMetricBase {
public:
  G76_MaliTexCPI();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliTexCacheUtil : public MaliMetricBase {
public:
  G76_MaliTexCacheUtil();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliTexCacheLookup : public MaliMetricBase {
public:
  G76_MaliTexCacheLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliTexCacheFetch : public MaliMetricBase {
public:
  G76_MaliTexCacheFetch();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliTexCacheCompressFetch : public MaliMetricBase {
public:
  G76_MaliTexCacheCompressFetch();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliSCBusFFEL2RdBy : public MaliMetricBase {
public:
  G76_MaliSCBusFFEL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliSCBusLSL2RdBy : public MaliMetricBase {
public:
  G76_MaliSCBusLSL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliSCBusTexL2RdBy : public MaliMetricBase {
public:
  G76_MaliSCBusTexL2RdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliSCBusFFEExtRdBy : public MaliMetricBase {
public:
  G76_MaliSCBusFFEExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliSCBusLSExtRdBy : public MaliMetricBase {
public:
  G76_MaliSCBusLSExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliSCBusTexExtRdBy : public MaliMetricBase {
public:
  G76_MaliSCBusTexExtRdBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliSCBusLSWrBy : public MaliMetricBase {
public:
  G76_MaliSCBusLSWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliSCBusTileWrBy : public MaliMetricBase {
public:
  G76_MaliSCBusTileWrBy();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliSCBusLSL2RdByPerRd : public MaliMetricBase {
public:
  G76_MaliSCBusLSL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliSCBusLSWrByPerWr : public MaliMetricBase {
public:
  G76_MaliSCBusLSWrByPerWr();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliSCBusLSExtRdByPerRd : public MaliMetricBase {
public:
  G76_MaliSCBusLSExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliSCBusTexL2RdByPerRd : public MaliMetricBase {
public:
  G76_MaliSCBusTexL2RdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliSCBusTexExtRdByPerRd : public MaliMetricBase {
public:
  G76_MaliSCBusTexExtRdByPerRd();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliSCBusTileWrBPerPx : public MaliMetricBase {
public:
  G76_MaliSCBusTileWrBPerPx();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliGeomPosShadTask : public MaliMetricBase {
public:
  G76_MaliGeomPosShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliGeomVarShadTask : public MaliMetricBase {
public:
  G76_MaliGeomVarShadTask();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliTilerPosCacheHitRate : public MaliMetricBase {
public:
  G76_MaliTilerPosCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliTilerVarCacheHitRate : public MaliMetricBase {
public:
  G76_MaliTilerVarCacheHitRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliL2CacheRdLookup : public MaliMetricBase {
public:
  G76_MaliL2CacheRdLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliL2CacheWrLookup : public MaliMetricBase {
public:
  G76_MaliL2CacheWrLookup();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliL2CacheRdMissRate : public MaliMetricBase {
public:
  G76_MaliL2CacheRdMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76_MaliL2CacheWrMissRate : public MaliMetricBase {
public:
  G76_MaliL2CacheWrMissRate();
  bool get_computed_value(double &value, double timespan) override;
};

class G76Metrics : public GxxBase {
public:
  G76Metrics();
};

#endif // HAPPY_ANDROID_DAEMON_MALI_G76_METRICS_H
